#include "ventilation.h"
#include "display_config.h"
#include <math.h>

// 1. Áp suất bão hòa Es & Độ ẩm tuyệt đối A (g/m3) theo Magnus-Tetens
static float calculateAbsoluteHumidity(float temp, float hum) {
    float es = 6.112f * expf((17.67f * temp) / (temp + 243.5f));
    float e = (hum / 100.0f) * es;
    return (216.7f * e) / (temp + 273.15f);
}

// 2. Nhiệt độ điểm sương Td (°C)
static float calculateDewPoint(float temp, float hum) {
    float a = 17.27f;
    float b = 237.7f;
    float alpha = ((a * temp) / (b + temp)) + logf(hum / 100.0f);
    return (b * alpha) / (a - alpha);
}

VentAnalysis evaluateVentilationFull(const SHT30_Data &data, 
                                     const WeatherCondition &weather, 
                                     uint8_t currentHour, 
                                     bool isCurrentlyVentilating) {
    VentAnalysis res;
    res.absHumIn = NAN;
    res.absHumOut = NAN;
    res.dewPointIn = NAN;
    res.dewPointOut = NAN;
    res.status = VENT_FORBIDDEN;
    res.actionGuideline = "Đóng kín toàn bộ hệ thống cửa kho.";
    res.timeAdvice = "Theo dõi các cảm biến liên tục.";

    // 0. Kiểm tra tính hợp lệ của cảm biến SHT30
    if (!data.validIn || !data.validOut) {
        res.reason = "LỖI CẢM BIẾN: Không nhận được dữ liệu SHT30 trong hoặc ngoài kho.";
        return res;
    }

    // 1. Tính toán các thông số dẫn xuất theo công thức Magnus-Tetens
    res.absHumIn = calculateAbsoluteHumidity(data.tempIn, data.humIn);
    res.absHumOut = calculateAbsoluteHumidity(data.tempOut, data.humOut);
    res.dewPointIn = calculateDewPoint(data.tempIn, data.humIn);
    res.dewPointOut = calculateDewPoint(data.tempOut, data.humOut);

    bool inMorningShift = currentHour >= VENT_MORNING_START_HOUR &&
                          currentHour < VENT_MORNING_END_HOUR;
    bool inEveningShift = currentHour >= VENT_EVENING_START_HOUR &&
                          currentHour < VENT_EVENING_END_HOUR;
    if (!inMorningShift && !inEveningShift) {
        res.reason = "NGOAI CA THONG GIO: Cho khung gio sang hoac toi theo lich van hanh.";
        res.timeAdvice = "Khung gio: 04:00-12:00 va 18:00-24:00.";
        return res;
    }

    // -------------------------------------------------------------
    // QUY TẮC DỪNG: Khi đang thông gió mà độ ẩm trong kho đã cân bằng ngoài kho
    // -------------------------------------------------------------
    if (isCurrentlyVentilating) {
        if (res.absHumIn <= (res.absHumOut + 0.15f)) {
            res.status = VENT_FORBIDDEN;
            res.reason = "ĐÃ ĐẠT ĐIỂM CÂN BẰNG ẨM (Ain <= Aout). Dừng thông gió để chống hút ẩm ngược!";
            res.actionGuideline = "ĐÓNG CỬA: Đóng các cửa xa hướng gió trước -> Sau đó đóng cửa đón gió.";
            return res;
        }
    }

    // -------------------------------------------------------------
    // ĐIỀU KIỆN 1: THỜI TIẾT (Không mưa, không sương mù, gió < Cấp 4)
    // -------------------------------------------------------------
    if (weather.isRaining) {
        res.reason = "CẤM: Ngoài trời có mưa, nguy cơ đưa nước và hơi ẩm vào kho.";
        return res;
    }
    if (weather.isFoggy) {
        res.reason = "CẤM: Ngoài trời có sương mù (độ ẩm bão hòa).";
        return res;
    }
    if (weather.windSpeed_mps >= 5.5f) { // Gió từ cấp 4 trở lên (5.5 - 7.9 m/s)
        res.reason = "CẤM: Gió ngoài trời cấp 4 trở lên (>= 5.5 m/s), gây bụi và quá tải quạt.";
        return res;
    }

    // -------------------------------------------------------------
    // ĐIỀU KIỆN ĐẶC BIỆT: NGÀY NẮNG NÓNG (Tout >= 35°C hoặc ban ngày Tout > 32°C)
    // -------------------------------------------------------------
    if (data.tempOut >= 35.0f || (data.tempOut > 32.0f && currentHour >= 8 && currentHour <= 17)) {
        res.reason = "CẤM: Nắng nóng ban ngày (Tout >= 32°C). Không đưa nhiệt độ cao vào làm nóng kho.";
        res.timeAdvice = "Khung giờ thích hợp: Sáng sớm (05:00 - 07:30) hoặc Buổi tối (20:00 - 23:00).";
        return res;
    }

    // -------------------------------------------------------------
    // ĐIỀU KIỆN 2: NHIỆT ĐỘ AN TOÀN NGOÀI KHO (10°C <= Tout <= 32°C)
    // -------------------------------------------------------------
    if (data.tempOut < 10.0f || data.tempOut > 32.0f) {
        res.reason = "CẤM: Nhiệt độ ngoài kho ngoài ngưỡng an toàn quy chuẩn (10.0 - 32.0°C).";
        return res;
    }

    // -------------------------------------------------------------
    // ĐIỀU KIỆN 3: ĐỘ ẨM TUYỆT ĐỐI (Aout < Ain)
    // -------------------------------------------------------------
    if (res.absHumOut >= res.absHumIn) {
        res.reason = "CẤM: Không khí ngoài trời ẩm hơn trong kho (Aout >= Ain).";
        return res;
    }

    // Hysteresis: only start when the outside air has a useful drying margin.
    // Once running, the stop rule above keeps the fan on down to a much smaller
    // margin, preventing relay chatter around Ain == Aout.
    if (!isCurrentlyVentilating &&
        (res.absHumIn - res.absHumOut) < 0.30f) {
        res.reason = "CHỜ: Chênh lệch độ ẩm tuyệt đối còn quá nhỏ để khởi động quạt.";
        return res;
    }

    // -------------------------------------------------------------
    // ĐIỀU KIỆN 4: CHỐNG ĐỌNG SƯƠNG (ĐIỂM CỐT LÕI)
    // -------------------------------------------------------------
    if (data.tempOut > data.tempIn) {
        // Ngoài nóng hơn trong: Điểm sương ngoài phải < Nhiệt độ trong
        if (res.dewPointOut >= data.tempIn) {
            res.reason = "CẤM: Nguy cơ đọng sương bề mặt hàng hóa (Td_out >= Tin).";
            return res;
        }
    } else if (data.tempOut < data.tempIn) {
        // Ngoài lạnh hơn trong: Điểm sương trong phải < Nhiệt độ ngoài
        if (res.dewPointIn >= data.tempOut) {
            res.reason = "CẤM: Nguy cơ đọng sương sàn/tường kho (Td_in >= Tout).";
            return res;
        }
    }

    // -------------------------------------------------------------
    // THỎA MÃN ĐỒNG THỜI TOÀN BỘ ĐIỀU KIỆN -> ĐƯỢC PHÉP THÔNG GIÓ
    // -------------------------------------------------------------
    res.status = VENT_ALLOWED;
    res.reason = "ĐỦ ĐIỀU KIỆN: Không khí ngoài khô, nhiệt độ an toàn, không có nguy cơ đọng sương.";
    res.actionGuideline = "THỨ TỰ MỞ CỬA: Mở các cửa phía đón hướng gió trước -> Mở tiếp các cửa xa hướng gió.";
    res.timeAdvice = "Đang trong điều kiện thông gió tối ưu.";
    return res;
}

VentAnalysis evaluateVentilation(const SHT30_Data &data) {
    WeatherCondition defaultWeather;
    return evaluateVentilationFull(data, defaultWeather, 12, false);
}
