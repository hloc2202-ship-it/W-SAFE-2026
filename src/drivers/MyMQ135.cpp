#include "MyMQ135.h"
#include <math.h>

static uint8_t s_mq_ao_pin = 34;
static uint8_t s_mq_do_pin = 35;
static volatile bool s_mq_interrupt = false;

static void IRAM_ATTR onMQ135Alarm() {
    s_mq_interrupt = true;
}

// Các thông số hiệu chuẩn cảm biến khí bán dẫn MQ-135
#define MQ135_RLOAD           10.0f    // Điện trở tải trên mạch module (10k Ohm)
#define MQ135_R0_CLEAN_AIR    76.63f   // Điện trở cảm biến trong môi trường không khí sạch chuẩn
#define MQ135_PARAM_A         116.6f   // Hệ số A đường cong nhạy khói/CO2
#define MQ135_PARAM_B        -2.76f    // Hệ số mũ B đường cong nhạy khói/CO2
#define MQ135_ADC_MIN_VALID    50
#define MQ135_ADC_MAX_VALID  4085
#define MQ135_DO_DEBOUNCE_MS  500UL

void initMQ135(uint8_t aoPin, uint8_t doPin) {
    s_mq_ao_pin = aoPin;
    s_mq_do_pin = doPin;

    pinMode(s_mq_do_pin, INPUT);
    pinMode(s_mq_ao_pin, INPUT);
    attachInterrupt(digitalPinToInterrupt(s_mq_do_pin), onMQ135Alarm, FALLING);

    // Cấu hình ADC của ESP32: Độ phân giải 12-bit (0-4095), suy hao 11dB (đo trọn vẹn 0 - 3.3V)
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);

    Serial.printf("[MQ-135] Đã cấu hình phần cứng: AO (ADC1) = GPIO %d, DO = GPIO %d\n",
                  s_mq_ao_pin, s_mq_do_pin);
}

bool consumeMQ135Interrupt() {
    noInterrupts();
    bool triggered = s_mq_interrupt;
    s_mq_interrupt = false;
    interrupts();
    return triggered;
}

MQ135_Data readMQ135(int sensitivityThresholdPPM) {
    MQ135_Data data;

    // 1. Bộ lọc trung bình trượt 16 mẫu liên tiếp chống nhiễu xung điện áp ADC
    uint32_t adcSum = 0;
    const int NUM_SAMPLES = 16;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        adcSum += analogRead(s_mq_ao_pin);
        delayMicroseconds(150);
    }
    data.rawADC = adcSum / NUM_SAMPLES;

    // 2. Quy đổi điện áp thực tế (0 - 3.3V)
    data.voltage = ((float)data.rawADC / 4095.0f) * 3.3f;

    // 3. Tính toán điện áp cảm biến & nồng độ PPM
    float vSensor = data.voltage * 1.5f;
    if (vSensor < 0.02f) {
        // Môi trường không khí rất sạch, điện áp gần 0V
        data.ppm = 0.0f;
    } else {
        if (vSensor > 4.95f) vSensor = 4.95f;
        float rs = ((5.0f - vSensor) / vSensor) * MQ135_RLOAD;
        float ratio = rs / MQ135_R0_CLEAN_AIR;
        if (ratio < 0.01f) ratio = 0.01f;

        data.ppm = MQ135_PARAM_A * powf(ratio, MQ135_PARAM_B);
        if (isnan(data.ppm) || data.ppm < 0.0f) data.ppm = 0.0f;
        if (data.ppm > 2000.0f) data.ppm = 2000.0f;
    }

    // 5. Kiểm tra tính hợp lệ kết nối của cảm biến (Chỉ báo lỗi khi chập ngắn mạch > 4090)
    // ADC sat 0 (dut day/mat nguon) va gan full-scale (cham/qua ap) deu la
    // loi ket noi; khong duoc bien loi cam bien thanh bao chay gia.
    data.valid = (data.rawADC >= MQ135_ADC_MIN_VALID &&
                  data.rawADC <= MQ135_ADC_MAX_VALID);

    // 6. Đọc ngõ ra số DO (Kích hoạt khi chân DO kéo LOW)
    data.digitalAlarm = isSmokeTriggered();

    // 7. Quyết định trạng thái khói:
    // Kích hoạt khi nồng độ PPM đo được >= Ngưỡng cài đặt trên màn hình (Mặc định: 250 PPM)
    // The module's comparator output is an independent safety channel.  Do not
    // discard it when the approximate PPM conversion is below the UI threshold.
    data.smokeDetected = data.valid &&
                         (data.digitalAlarm ||
                          data.ppm >= (float)sensitivityThresholdPPM);

    return data;
}

int getMQ135RawADC() {
    return analogRead(s_mq_ao_pin);
}

bool isSmokeTriggered() {
    static unsigned long lowSince = 0;
    if (digitalRead(s_mq_do_pin) != LOW) {
        lowSince = 0;
        return false;
    }

    unsigned long now = millis();
    if (lowSince == 0) {
        lowSince = now;
        return false;
    }
    return now - lowSince >= MQ135_DO_DEBOUNCE_MS;
}
