#pragma once
#include <Arduino.h>
#include <RTClib.h>

// Cấu trúc chứa dữ liệu thời gian thực và nhiệt độ cảm biến RTC
struct RTC_DateTime {
  uint16_t year;
  uint8_t month;
  uint8_t day;
  uint8_t hour;
  uint8_t minute;
  uint8_t second;
  float temperature; // Cảm biến nhiệt độ bù sai số tích hợp trong DS3231
  bool valid;        // Trạng thái đọc thành công (true nếu RTC sẵn sàng)
};

// Khởi tạo RTC DS3231 trên bus I2C0 (Wire)
bool initDS3231();

// Kiểm tra trạng thái sẵn sàng của DS3231
bool isDS3231Ready();

// Đọc thời gian thực hiện tại
RTC_DateTime readDS3231();

// Cài đặt thời gian cho DS3231 (Dùng khi chỉnh giờ qua màn hình hoặc giao thức)
void setDS3231Time(uint16_t year, uint8_t month, uint8_t day, uint8_t hour,
                   uint8_t minute, uint8_t second);

// Lấy chuỗi định dạng hiển thị: "HH:MM:SS  DD/MM/YYYY"
String getFormattedDateTimeStr();
