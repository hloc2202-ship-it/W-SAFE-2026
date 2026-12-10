#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

// Cấu trúc 1 bản ghi lịch sử mỗi giờ
typedef struct {
    uint8_t hour;          // Giờ trong ngày (0..23)
    float tempIn;          // Nhiệt độ trong kho (°C)
    float humIn;           // Độ ẩm trong kho (%)
    float tempOut;         // Nhiệt độ ngoài kho (°C)
    float humOut;          // Độ ẩm ngoài kho (%)
    uint8_t smokeState;    // 0: An Toan, 1: Bao Khoi, 2: Loi cam bien
    uint8_t fanState;      // 0: TAT, 1: BAT
    uint8_t buzzerState;   // 0: TAT, 1: BAT
    uint8_t valid;         // 0: Chưa có dữ liệu thực tế, 1: Bản ghi thực tế hợp lệ
} HourlyLogRecord_t;

// Khởi tạo dịch vụ lưu trữ và thẻ nhớ SD Card
void initStorage(void);

// Kiem tra rut/gan the va tu khoi tao lai ma khong can reset bo dieu khien.
void serviceStorage(void);

// Kiểm tra trạng thái sẵn sàng của thẻ nhớ SD
bool isSDCardReady(void);

// Làm mới danh sách ngày thực tế từ thẻ nhớ SD cho Dropdown
void refreshHistoryDropdownList(void);

// Lưu 1 bản ghi giờ vào RAM và thẻ nhớ SD
void saveHourlyLog(const HourlyLogRecord_t *rec, const char *dateStr);

// Điền dữ liệu vào bảng LVGL theo chỉ số ngày được chọn trên dropdown
void populateHistoryTable(lv_obj_t *table, uint16_t dayIndex);

// Chuỗi danh sách ngày thực tế từ thẻ SD cho Dropdown LVGL (dạng "14/09/2026 (Hôm nay)\n13/09/2026\n...")
const char* getHistoryDropdownOptions(void);

// Hàm tính toán dự báo thời cơ thông gió tối ưu dựa trên phân tích dữ liệu thực 7 ngày gần nhất
const char* get7DayVentilationForecast(void);

// Nạp và lưu các thông số cài đặt ngưỡng vào Flash NVS (Không bị mất khi khởi động lại)
void loadSettingsFromNVS(void);
void saveSettingsToNVS(void);

#ifdef __cplusplus
}
#endif


#endif // STORAGE_H
