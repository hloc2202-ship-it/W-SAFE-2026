#include "MyDS3231.h"
#include <Wire.h>

static RTC_DS3231 rtc;
static bool rtc_ready = false;

static DateTime buildDateTime() {
    // __DATE__/__TIME__ already use the build computer's local time.
    return DateTime(F(__DATE__), F(__TIME__));
}

static bool isPlausible(const DateTime &dt) {
    return dt.year() >= 2024 && dt.year() <= 2099 &&
           dt.month() >= 1 && dt.month() <= 12 &&
           dt.day() >= 1 && dt.day() <= 31 &&
           dt.hour() <= 23 && dt.minute() <= 59 && dt.second() <= 59;
}

bool initDS3231() {
    // DS3231 sử dụng chung bus I2C0 (Wire) chân 21, 22
    if (!rtc.begin(&Wire)) {
        Serial.println("[DS3231] Cảnh báo: Không phát hiện mô-đun RTC DS3231 trên bus I2C (0x68)!");
        rtc_ready = false;
        return false;
    }

    rtc_ready = true;

    // Kiểm tra xem RTC có bị mất nguồn (hết pin/chưa lắp pin) hay không
    DateTime now = rtc.now();
    DateTime built = buildDateTime();
    int32_t driftFromBuild = (int32_t)(now.unixtime() - built.unixtime());
    bool olderThanFirmware = isPlausible(now) && driftFromBuild < -120;
    bool legacyDoubleTimezone = isPlausible(now) &&
                                driftFromBuild > (6 * 3600 + 45 * 60) &&
                                driftFromBuild < (7 * 3600 + 15 * 60);
    if (rtc.lostPower() || !isPlausible(now) || olderThanFirmware ||
        legacyDoubleTimezone) {
        Serial.println("[DS3231] RTC bị mất nguồn! Tự động nạp mốc thời gian biên dịch (Múi giờ GMT+7)...");
        rtc.adjust(built);
    }


    now = rtc.now();
    Serial.printf("[DS3231] Sẵn sàng: %02d:%02d:%02d  %02d/%02d/%04d (Nhiệt độ chip RTC: %.1f°C)\n",
                  now.hour(), now.minute(), now.second(), now.day(), now.month(), now.year(), rtc.getTemperature());
    return true;
}

bool isDS3231Ready() {
    return rtc_ready;
}

RTC_DateTime readDS3231() {
    RTC_DateTime dt = {};
    if (!rtc_ready) {
        dt.valid = false;
        DateTime fallback = buildDateTime();
        dt.year = fallback.year();
        dt.month = fallback.month();
        dt.day = fallback.day();
        dt.hour = fallback.hour();
        dt.minute = fallback.minute();
        dt.second = fallback.second();
        dt.temperature = 0.0f;
        return dt;
    }

    DateTime now = rtc.now();
    if (!isPlausible(now)) {
        DateTime fallback = buildDateTime();
        dt.year = fallback.year();
        dt.month = fallback.month();
        dt.day = fallback.day();
        dt.hour = fallback.hour();
        dt.minute = fallback.minute();
        dt.second = fallback.second();
        dt.temperature = 0.0f;
        dt.valid = false;
        return dt;
    }
    dt.year = now.year();
    dt.month = now.month();
    dt.day = now.day();
    dt.hour = now.hour();
    dt.minute = now.minute();
    dt.second = now.second();
    dt.temperature = rtc.getTemperature();
    dt.valid = true;
    return dt;
}

void setDS3231Time(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second) {
    if (rtc_ready) {
        rtc.adjust(DateTime(year, month, day, hour, minute, second));
        Serial.printf("[DS3231] Đã lưu thời gian mới: %02d:%02d:%02d  %02d/%02d/%04d\n",
                      hour, minute, second, day, month, year);
    }
}

String getFormattedDateTimeStr() {
    RTC_DateTime dt = readDS3231();
    char buf[32];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d  %02d/%02d/%04d",
             dt.hour, dt.minute, dt.second, dt.day, dt.month, dt.year);
    return String(buf);
}
