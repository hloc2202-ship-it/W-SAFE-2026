#pragma once
#include <Arduino.h>

// Cấu trúc dữ liệu đo từ cảm biến khói & chất lượng không khí MQ-135
struct MQ135_Data {
    int rawADC;            // Giá trị ADC 12-bit (0 - 4095)
    float voltage;         // Điện áp quy đổi tại chân ADC ESP32 (0 - 3.3V)
    float ppm;             // Nồng độ PPM ước tính (tỷ lệ với mật độ khói/khí)
    bool digitalAlarm;     // Trạng thái ngõ ra số DO (true nếu mức báo động kích hoạt)
    bool smokeDetected;    // Quyết định tổng thể (khi DO báo động HOẶC nồng độ > Ngưỡng cài đặt)
    bool valid;            // Trạng thái kết nối cảm biến (false nếu tuột dây / mất nguồn)
};

// Khởi tạo chân đọc Analog & Digital của MQ-135
void initMQ135(uint8_t aoPin = 34, uint8_t doPin = 35);

// Lay va xoa co ngat DO de task an toan phan ung ma khong cho chu ky ADC.
bool consumeMQ135Interrupt();

// Đọc và lọc tín hiệu từ cảm biến với bộ lọc trung bình trượt 16 mẫu chống nhiễu
MQ135_Data readMQ135(int sensitivityThresholdPPM = 250);

// Đọc nhanh giá trị ADC thô
int getMQ135RawADC();

// Kiểm tra nhanh có khói vượt ngưỡng hay không
bool isSmokeTriggered();
