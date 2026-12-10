#pragma once
#include <Arduino.h>
#include "drivers/MySHT30.h"

// Trạng thái chu trình thông gió
enum VentStatus {
    VENT_FORBIDDEN = 0,   // CẤM THÔNG GIÓ
    VENT_ALLOWED = 1      // ĐƯỢC PHÉP THÔNG GIÓ
};

// Dữ liệu ngoại cảnh thời tiết
struct WeatherCondition {
    bool isRaining = false;      // Có mưa hay không
    bool isFoggy = false;        // Có sương mù hay không
    float windSpeed_mps = 2.0f;  // Vận tốc gió (m/s) - Cấp 4 là >= 5.5 m/s
};

// Cấu trúc dữ liệu kết quả phân tích & ra quyết định
struct VentAnalysis {
    float absHumIn;          // Độ ẩm tuyệt đối trong kho Ain (g/m3)
    float absHumOut;         // Độ ẩm tuyệt đối ngoài kho Aout (g/m3)
    float dewPointIn;        // Điểm sương trong kho Td_in (°C)
    float dewPointOut;       // Điểm sương ngoài kho Td_out (°C)
    
    VentStatus status;       // Trạng thái: VENT_FORBIDDEN hoặc VENT_ALLOWED
    String reason;           // Lý do đưa ra quyết định chi tiết
    String actionGuideline;  // Hướng dẫn thứ tự thao tác cửa kho (đón gió / khuất gió)
    String timeAdvice;       // Khuyến nghị khung giờ thích hợp
};

// Hàm đánh giá logic thông gió toàn diện theo quy chuẩn khí tượng & kho tàng
VentAnalysis evaluateVentilationFull(const SHT30_Data &data, 
                                     const WeatherCondition &weather, 
                                     uint8_t currentHour, 
                                     bool isCurrentlyVentilating);

// Hàm tương thích phiên bản gọn (sử dụng thông số mặc định)
VentAnalysis evaluateVentilation(const SHT30_Data &data);
