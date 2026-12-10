#include "MySHT30.h"
#include "display_config.h"
#include <Wire.h>

#ifndef SHT30_IN_SDA_PIN
#define SHT30_IN_SDA_PIN 21
#endif
#ifndef SHT30_IN_SCL_PIN
#define SHT30_IN_SCL_PIN 22
#endif

#ifndef SHT30_OUT_SDA_PIN
#define SHT30_OUT_SDA_PIN 25
#endif
#ifndef SHT30_OUT_SCL_PIN
#define SHT30_OUT_SCL_PIN 26
#endif

static uint8_t addr_in = 0x44;
static uint8_t addr_out = 0x44;

static bool is_in_ready = false;
static bool is_out_ready = false;

// Hàm tính CRC-8 chuẩn của Sensirion SHT3x
static uint8_t sht30_crc8(const uint8_t *data, int len) {
  uint8_t crc = 0xFF;
  for (int j = 0; j < len; j++) {
    crc ^= data[j];
    for (int i = 0; i < 8; i++) {
      if (crc & 0x80) {
        crc = (crc << 1) ^ 0x31;
      } else {
        crc <<= 1;
      }
    }
  }
  return crc;
}

// Gửi lệnh Soft Reset (0x30A2) về trạng thái chuẩn
static void resetSHT30(TwoWire &wire, uint8_t addr) {
  wire.beginTransmission(addr);
  wire.write(0x30);
  wire.write(0xA2);
  wire.endTransmission();
}

// Đọc đơn shot chuẩn (0x2400) với độ chính xác cao nhất
static bool readSHT30_Bus(TwoWire &wire, uint8_t addr, float &temperature, float &humidity) {
  wire.beginTransmission(addr);
  wire.write(0x24);
  wire.write(0x00);
  if (wire.endTransmission() != 0) {
    return false;
  }

  // Chờ 15ms cho SHT30 hoàn thành chuyển đổi ADC nhiệt ẩm
  delay(15);

  if (wire.requestFrom(addr, (uint8_t)6) != 6) {
    return false;
  }

  uint8_t buf[6];
  for (int i = 0; i < 6; i++) {
    buf[i] = wire.read();
  }

  if (sht30_crc8(&buf[0], 2) != buf[2] || sht30_crc8(&buf[3], 2) != buf[5]) {
    return false;
  }

  uint16_t rawT = ((uint16_t)buf[0] << 8) | buf[1];
  uint16_t rawH = ((uint16_t)buf[3] << 8) | buf[4];

  float t = -45.0f + 175.0f * ((float)rawT / 65535.0f);
  float h = 100.0f * ((float)rawH / 65535.0f);

  if (t >= -40.0f && t <= 125.0f && h >= 0.0f && h <= 100.0f) {
    temperature = t;
    humidity = h;
    return true;
  }
  return false;
}

bool initSHT30() {
  // Khởi tạo bus I2C1 (GPIO 25 & 26) tốc độ 400kHz (Fast Mode)
  Wire1.setBufferSize(256);
  Wire1.begin(SHT30_OUT_SDA_PIN, SHT30_OUT_SCL_PIN, 400000);
  Wire1.setClock(400000);

  // Gửi lệnh Soft Reset cho cả 2 cảm biến
  resetSHT30(Wire, addr_in);
  resetSHT30(Wire1, addr_out);
  delay(20);

  float tIn = 0.0f, hIn = 0.0f;
  float tOut = 0.0f, hOut = 0.0f;
  is_in_ready = readSHT30_Bus(Wire, addr_in, tIn, hIn);
  is_out_ready = readSHT30_Bus(Wire1, addr_out, tOut, hOut);

  if (is_in_ready) {
    Serial.printf("[SHT30] Cảm biến TRONG KHO (Wire - GPIO 21/22 - 0x%02X - Fast I2C): Sẵn sàng (%.1f°C | %.0f%%)\n",
                  addr_in, tIn, hIn);
  } else {
    Serial.println("[SHT30] Cảnh báo: Chưa phát hiện cảm biến TRONG KHO (GPIO 21/22)");
  }

  if (is_out_ready) {
    Serial.printf("[SHT30] Cảm biến NGOÀI KHO (Wire1 - GPIO 25/26 - 0x%02X - Fast I2C): Sẵn sàng (%.1f°C | %.0f%%)\n",
                  addr_out, tOut, hOut);
  } else {
    Serial.println("[SHT30] Cảnh báo: Chưa phát hiện cảm biến NGOÀI KHO (GPIO 25/26)");
  }

  return (is_in_ready || is_out_ready);
}

SHT30_Data readSHT30() {
  SHT30_Data data;
  data.tempIn = 0.0f;
  data.humIn = 0.0f;
  data.validIn = false;

  data.tempOut = 0.0f;
  data.humOut = 0.0f;
  data.validOut = false;

  // 1. Đọc cảm biến trong kho (Wire - GPIO 21/22)
  float tIn, hIn;
  if (readSHT30_Bus(Wire, addr_in, tIn, hIn)) {
    data.tempIn = tIn;
    data.humIn = hIn;
    data.validIn = true;
    is_in_ready = true;
  } else {
    is_in_ready = false;
  }

  // 2. Đọc cảm biến ngoài kho (Wire1 - GPIO 25/26)
  float tOut, hOut;
  if (readSHT30_Bus(Wire1, addr_out, tOut, hOut)) {
    data.tempOut = tOut;
    data.humOut = hOut;
    data.validOut = true;
    is_out_ready = true;
  } else {
    is_out_ready = false;
  }

  return data;
}
