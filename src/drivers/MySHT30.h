#pragma once
#include <Arduino.h>

// Cấu trúc dữ liệu chứa thông số đo từ 2 cảm biến
struct SHT30_Data {
    float tempIn;     // Nhiệt độ trong (°C)
    float humIn;      // Độ ẩm trong (%)
    float tempOut;    // Nhiệt độ ngoài (°C)
    float humOut;     // Độ ẩm ngoài (%)
    bool validIn;     // Trạng thái đọc cảm biến trong (true nếu đọc thành công)
    bool validOut;    // Trạng thái đọc cảm biến ngoài (true nếu đọc thành công)
};

// Khởi tạo 2 cảm biến SHT30
bool initSHT30();

// Đọc toàn bộ giá trị nhiệt độ & độ ẩm
SHT30_Data readSHT30();