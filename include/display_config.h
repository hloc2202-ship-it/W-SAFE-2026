#ifndef DISPLAY_CONFIG_H
#define DISPLAY_CONFIG_H

// ==============================================================================
// CẤU HÌNH PHẦN CỨNG MÀN HÌNH VÀ CẢM ỨNG (Trích xuất từ dự án Kho Thông Minh)
// Vi điều khiển: ESP32 Dev Board (38 pins / 30 pins)
// ==============================================================================

// ------------------------------------------------------------------------------
// 1. CẤU HÌNH MÀN HÌNH TFT (Driver: ST7796 / ST7796S qua SPI)
// ------------------------------------------------------------------------------
// Chiều rộng: 480 px (Landscape)
// Chiều cao: 320 px
// Tần số SPI: 80 MHz
// Thứ tự màu: TFT_BGR
// Đảo màu (Inversion): ON
#define TFT_WIDTH_RES     480
#define TFT_HEIGHT_RES    320

#define TFT_MOSI_PIN      23   // SPI MOSI / SDI (Dữ liệu truyền từ ESP32 sang TFT)
#define TFT_SCLK_PIN      18   // SPI SCK / SCLK (Xung clock SPI)
#define TFT_MISO_PIN      19   // SPI MISO / SDO (Không bắt buộc nếu chỉ ghi)
#define TFT_CS_PIN        15   // TFT Chip Select
#define TFT_DC_PIN         2   // TFT Data/Command (RS)
#define TFT_RST_PIN        4   // TFT Reset
#define TFT_BL_PIN        27   // TFT Backlight (Đèn nền màn hình - Kích HIGH)

// ------------------------------------------------------------------------------
// 2. CẤU HÌNH CẢM ỨNG ĐIỆN DUNG (Driver: GT911 qua I2C0 - Wire)
// ------------------------------------------------------------------------------
// Thư viện sử dụng: TAMC_GT911
// Tốc độ I2C: 400kHz (Fast Mode)
// Rotation: ROTATION_INVERTED
#define TOUCH_SDA_PIN     21   // I2C Data (SDA)
#define TOUCH_SCL_PIN     22   // I2C Clock (SCL)
#define TOUCH_INT_PIN     32   // Cảm ứng Interrupt
#define TOUCH_RST_PIN     33   // Cảm ứng Reset
#define TOUCH_WIDTH_RES   480
#define TOUCH_HEIGHT_RES  320

// ------------------------------------------------------------------------------
// 3. CẤU HÌNH CẢM BIẾN SHT30 (Trong kho & Ngoài kho)
// ------------------------------------------------------------------------------
// SHT30 Trong kho: Dùng chung bus I2C0 (Wire) chân 21, 22 - Địa chỉ mặc định 0x44
#define SHT30_IN_SDA_PIN   21
#define SHT30_IN_SCL_PIN   22
#define SHT30_IN_ADDR      0x44

// SHT30 Ngoài kho: Dùng bus I2C1 (Wire1) riêng biệt chân 25, 26 - Địa chỉ mặc định 0x44
#define SHT30_OUT_SDA_PIN  25
#define SHT30_OUT_SCL_PIN  26
#define SHT30_OUT_ADDR     0x44

// ------------------------------------------------------------------------------
// 4. CẤU HÌNH CẢM BIẾN THỜI GIAN THỰC DS3231 (RTC qua I2C0 - Wire)
// ------------------------------------------------------------------------------
// DS3231 dùng chung bus I2C0 (Wire) chân 21, 22 với GT911 và SHT30 Trong kho
#define DS3231_I2C_ADDR    0x68

// ------------------------------------------------------------------------------
// 5. CẤU HÌNH CẢM BIẾN KHÓI / KHÍ ĐỘC MQ-135
// ------------------------------------------------------------------------------
#define MQ135_AO_PIN       34   // Chân Analog Out (ADC1_CH6 - Input only)
#define MQ135_DO_PIN       35   // Chân Digital Out (Input only)

// ------------------------------------------------------------------------------
// 6. CẤU HÌNH CÒI BÁO ĐỘNG (BUZZER 5V)
// ------------------------------------------------------------------------------
#define BUZZER_PIN         13   // Chân điều khiển Còi hú báo động khói / nhiệt độ cao

// ------------------------------------------------------------------------------
// 7. CẤU HÌNH 2 RƠ-LE ĐIỀU KHIỂN QUẠT THÔNG GIÓ 12V (1 HÚT + 1 THỔI)
// ------------------------------------------------------------------------------
#define RELAY_FAN_EXHAUST_PIN  14   // Rơ-le Quạt Hút (Hút khí ẩm/nóng từ trong kho xả ra ngoài)
#define RELAY_FAN_INTAKE_PIN   16   // Rơ-le Quạt Thổi (Thổi khí khô/mát từ ngoài vào trong kho)
#define RELAY_FAN_PIN          RELAY_FAN_EXHAUST_PIN // Giữ tương thích
#define RELAY_FAN_ACTIVE       HIGH // Mức tích cực đóng tiếp điểm (HIGH: kích High, LOW: kích Low)

// ------------------------------------------------------------------------------
// 8. CẤU HÌNH THẺ NHỚ SD CARD (SPI qua SD.h)
// ------------------------------------------------------------------------------
// Thẻ nhớ SD sử dụng chung bus SPI (MOSI: 23, SCLK: 18, MISO: 19) với màn hình ST7796
#define SD_CS_PIN          5    // Chân chọn chip SD (CS / SS) - Mặc định GPIO 5 trên ESP32
#define SD_MOSI_PIN        23   // SPI MOSI
#define SD_SCLK_PIN        18   // SPI SCK
#define SD_MISO_PIN        19   // SPI MISO

// ------------------------------------------------------------------------------
// 9. CẤU HÌNH MÔ-ĐUN LORA SX1278 (433MHz - Kết nối Phòng Bảo Vệ)
// ------------------------------------------------------------------------------
// LoRa SX1278 sử dụng chung bus SPI (MOSI: 23, SCLK: 18, MISO: 19)
#define LORA_CS_PIN        17   // Chân Chip Select (NSS / CS) của LoRa - GPIO 17
#define LORA_RST_PIN       -1   // Chân Reset nối 3.3V (-1: không can thiệp chân GPIO 0)
#define LORA_DIO0_PIN      -1   // Chân ngắt DIO0 (-1: Chế độ phát không cần dùng DIO0, để tránh xung đột chân 33 của cảm ứng)
#define LORA_FREQUENCY     433.92E6 // Tan so trung tam cua bang 433.05-434.79 MHz
#define LORA_SYNC_WORD     0xF3  // Mã đồng bộ riêng cho hệ thống Kho Thông Minh
#define LORA_TX_POWER_DBM  14   // Khoang 25 mW conducted; kiem tra ERP voi anten thuc te

// Khong co cam bien suong rieng: RH ngoai troi rat cao duoc xem la nguy co
// suong/bao hoa va se khoa thong gio.
#define OUTDOOR_FOG_RH_THRESHOLD 95.0f



// Khung gio cho phep thong gio tu dong theo ca van hanh.
#define VENT_MORNING_START_HOUR  4
#define VENT_MORNING_END_HOUR   12
#define VENT_EVENING_START_HOUR 18
#define VENT_EVENING_END_HOUR   24

// Theo yeu cau: nguong bao nhiet co dinh Tk = Tmax + 20 do C.
#define FIRE_TK_OFFSET_C        20.0f

#endif // DISPLAY_CONFIG_H
