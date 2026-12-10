#include "TAMC_GT911.h"
#include "display_config.h"
#include "drivers/MyDS3231.h"
#include "drivers/MyLoRa.h"
#include "drivers/MyMQ135.h"
#include "drivers/MySHT30.h"
#include "services/storage.h"
#include "services/ventilation.h"
#include "ui/ui.h"

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <Wire.h>
#include <lvgl.h>
#include <string.h>

// ==============================================================================
// KHỞI TẠO ĐỐI TƯỢNG PHẦN CỨNG MÀN HÌNH & CẢM ỨNG
// ==============================================================================
TFT_eSPI tft = TFT_eSPI();
TAMC_GT911 ts = TAMC_GT911(TOUCH_SDA_PIN, TOUCH_SCL_PIN, TOUCH_INT_PIN,
                           TOUCH_RST_PIN, TOUCH_WIDTH_RES, TOUCH_HEIGHT_RES);

// Double Buffering LVGL (2 buffer song song 480 x 30 dòng cấp phát động từ Heap)
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1 = NULL;
static lv_color_t *buf2 = NULL;

// Mutex bảo vệ luồng I2C, SPI (TFT/SD) và LVGL giữa 2 Cores của ESP32
SemaphoreHandle_t xI2CMutex = NULL;
SemaphoreHandle_t xLVGLMutex = NULL;
SemaphoreHandle_t xSPIMutex = NULL;
static unsigned long s_loraTestUntil = 0;

/* -----------------------------------------------------------------------------
 * Callback xuất hình ảnh LVGL sang TFT_eSPI (Bảo vệ độc quyền bus SPI)
 * ---------------------------------------------------------------------------*/
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area,
                   lv_color_t *color_p) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

  if (xSPIMutex != NULL) {
    xSemaphoreTake(xSPIMutex, portMAX_DELAY);
  }

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)&color_p->full, w * h, true);
  tft.endWrite();
  digitalWrite(TFT_CS_PIN, HIGH);

  if (xSPIMutex != NULL) {
    xSemaphoreGive(xSPIMutex);
  }

  lv_disp_flush_ready(disp);
}


/* -----------------------------------------------------------------------------
 * Callback đọc toạ độ cảm ứng GT911 cho LVGL (Non-blocking Fast I2C)
 * ---------------------------------------------------------------------------*/
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
  bool touched = false;
  int16_t px = 0, py = 0;

  if (xI2CMutex != NULL &&
      xSemaphoreTake(xI2CMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
    ts.read();
    if (ts.isTouched && ts.touches > 0) {
      touched = true;
      // Ánh xạ toạ độ chuẩn cho màn hình 480x320 Landscape ST7796 + GT911
      px = ts.points[0].y;
      py = 320 - ts.points[0].x;
    }
    xSemaphoreGive(xI2CMutex);
  }

  if (touched) {
    data->state = LV_INDEV_STATE_PR;
    data->point.x = px;
    data->point.y = py;
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
}

// ==============================================================================
// CORE 1: TASK GIAO DIỆN & CẢM ỨNG (LVGL 60 FPS - ZERO LAG)
// ==============================================================================
void Task_UI(void *pvParameters) {
  Serial.printf("[Task_UI] Khởi chạy trên CORE %d (Target: 60 FPS - High Priority 3)\n",
                xPortGetCoreID());

  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(5); // Nhịp định thời cố định 200Hz

  while (1) {
    if (xLVGLMutex != NULL &&
        xSemaphoreTake(xLVGLMutex, pdMS_TO_TICKS(15)) == pdTRUE) {
      lv_timer_handler();
      xSemaphoreGive(xLVGLMutex);
    }

    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

static bool isLeapYear(int year) {
  return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static bool isValidDateTime(int y, int m, int d, int h, int min, int s) {
  static const uint8_t daysInMonth[] = {31, 28, 31, 30, 31, 30,
                                        31, 31, 30, 31, 30, 31};
  if (y < 2020 || y > 2099 || m < 1 || m > 12 || h < 0 || h > 23 ||
      min < 0 || min > 59 || s < 0 || s > 59) {
    return false;
  }
  int maxDay = daysInMonth[m - 1] + ((m == 2 && isLeapYear(y)) ? 1 : 0);
  return d >= 1 && d <= maxDay;
}

static void processSerialCommand(const char *cmd) {
  if (strcmp(cmd, "F") == 0 || strcmp(cmd, "LORA_TEST") == 0) {
    s_loraTestUntil = millis() + 10000UL;
    Serial.println("[LORA_TEST] Gia lap FIRE trong 10 giay");
    return;
  }

  const char *timePart = NULL;
  if (strncmp(cmd, "SET_TIME:", 9) == 0) {
    timePart = cmd + 9;
  } else if (strncmp(cmd, "TIME:", 5) == 0) {
    timePart = cmd + 5;
  } else {
    return;
  }

  int y = 0, m = 0, d = 0, h = 0, min = 0, s = 0;
  bool parsed =
      sscanf(timePart, "%d-%d-%d %d:%d:%d", &y, &m, &d, &h, &min, &s) == 6 ||
      sscanf(timePart, "%d/%d/%d %d:%d:%d", &d, &m, &y, &h, &min, &s) == 6 ||
      sscanf(timePart, "%d,%d,%d,%d,%d,%d", &y, &m, &d, &h, &min, &s) == 6;

  if (!parsed || !isValidDateTime(y, m, d, h, min, s)) {
    Serial.println("[RTC_SYNC] Lenh thoi gian khong hop le!");
    return;
  }

  bool locked = xI2CMutex == NULL ||
                xSemaphoreTake(xI2CMutex, pdMS_TO_TICKS(100)) == pdTRUE;
  if (!locked) {
    Serial.println("[RTC_SYNC] Bus I2C dang ban, hay thu lai!");
    return;
  }

  setDS3231Time((uint16_t)y, (uint8_t)m, (uint8_t)d, (uint8_t)h,
                (uint8_t)min, (uint8_t)s);
  if (xI2CMutex != NULL) {
    xSemaphoreGive(xI2CMutex);
  }

  sys_data.year = y;
  sys_data.month = m;
  sys_data.day = d;
  sys_data.hour = h;
  sys_data.minute = min;
  sys_data.second = s;
  Serial.printf("[RTC_SYNC] OK: %02d:%02d:%02d  %02d/%02d/%04d\n",
                h, min, s, d, m, y);
}

// Bộ nhận theo từng byte, không dùng readStringUntil() để tránh chặn task an toàn.
static void handleSerialCommands() {
  static char command[80];
  static size_t length = 0;
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r') {
      continue;
    }
    if (c == '\n') {
      command[length] = '\0';
      processSerialCommand(command);
      length = 0;
    } else if (length < sizeof(command) - 1) {
      command[length++] = c;
    } else {
      length = 0;
      Serial.println("[SERIAL] Lenh qua dai, da huy!");
    }
  }
}

// ==============================================================================
// CORE 0: TASK HỆ THỐNG / LOGIC THÔNG GIÓ, SHT30, DS3231 & MQ-135
// ==============================================================================
void Task_System(void *pvParameters) {
  Serial.printf("[Task_System] Khởi chạy trên CORE %d\n", xPortGetCoreID());

  unsigned long lastClockUpdate = 0;
  unsigned long lastSensorUpdate = 0;
  unsigned long lastForecastUpdate = 0;
  unsigned long lastRtcRetry = 0;
  unsigned long smokeAlarmHoldUntil = 0;
  bool smokeInterruptLatched = false;
  static bool s_rtc_ok = false;
  static bool sampledSmokeDetected = false;
  static bool mqSensorValid = false;
  static bool sensorDataReady = false;
  static bool indoorSensorValid = false;
  static bool fanOutputActive = false;
  static bool pendingHourlyLog = false;
  static int lastLoggedKey = -1;
  static int pendingLogHour = 0;
  static int pendingLogDay = 0;
  static int pendingLogMonth = 0;
  static int pendingLogYear = 0;
  static float dtdtReferenceTemp = 0.0f;
  static unsigned long dtdtReferenceTime = 0;
  static bool fireSignalSent = false;
  static unsigned long lastFireSignalTime = 0;
  constexpr unsigned long FIRE_REPEAT_INTERVAL_MS = 2000UL;

  while (1) {
    unsigned long now = millis();

    // 0. Xử lý lệnh đồng bộ thời gian từ Serial Monitor
    handleSerialCommands();

    // Xoa co ngat tho, nhung chi chap nhan DO sau khi da LOW on dinh. Xung nhieu
    // ngan khong duoc phep bien thanh bao chay gia.
    consumeMQ135Interrupt();
    bool smokeDigitalConfirmed = isSmokeTriggered();
    if (mqSensorValid && smokeDigitalConfirmed) {
      smokeAlarmHoldUntil = now + 5000UL;
      smokeInterruptLatched = true;
    }
    if (smokeInterruptLatched &&
        (int32_t)(now - smokeAlarmHoldUntil) >= 0) {
      smokeInterruptLatched = false;
    }
    bool smokeInterruptActive = smokeInterruptLatched;

    // 1. Cập nhật đồng hồ thời gian thực từ DS3231 mỗi giây
    if (now - lastClockUpdate >= 1000) {
      lastClockUpdate = now;

      RTC_DateTime rtcTime;
      bool currentReadOk = false;

      if (xI2CMutex != NULL) {
        xSemaphoreTake(xI2CMutex, portMAX_DELAY);
      }
      rtcTime = readDS3231();
      currentReadOk = rtcTime.valid;
      if (xI2CMutex != NULL) {
        xSemaphoreGive(xI2CMutex);
      }

      s_rtc_ok = currentReadOk;

      if (!s_rtc_ok && now - lastRtcRetry >= 30000UL) {
        lastRtcRetry = now;
        bool locked = xI2CMutex == NULL ||
                      xSemaphoreTake(xI2CMutex, pdMS_TO_TICKS(200)) == pdTRUE;
        if (locked) {
          if (initDS3231()) {
            rtcTime = readDS3231();
            s_rtc_ok = rtcTime.valid;
          }
          if (xI2CMutex != NULL)
            xSemaphoreGive(xI2CMutex);
        }
      }

      if (s_rtc_ok) {
        sys_data.hour = rtcTime.hour;
        sys_data.minute = rtcTime.minute;
        sys_data.second = rtcTime.second;
        sys_data.day = rtcTime.day;
        sys_data.month = rtcTime.month;
        sys_data.year = rtcTime.year;
      } else {
        // Tự đếm mềm nếu RTC mất kết nối tạm thời
        DateTime soft(sys_data.year, sys_data.month, sys_data.day,
                      sys_data.hour, sys_data.minute, sys_data.second);
        soft = soft + TimeSpan(1);
        sys_data.year = soft.year();
        sys_data.month = soft.month();
        sys_data.day = soft.day();
        sys_data.hour = soft.hour();
        sys_data.minute = soft.minute();
        sys_data.second = soft.second();
      }

      // Chỉ đánh dấu cần ghi. Bản ghi thực sự được tạo sau khi đã có mẫu cảm
      // biến và đã tính trạng thái đầu ra quạt/còi của vòng lặp này.
      int currentLogKey = (sys_data.year * 1000000) +
                          (sys_data.month * 10000) +
                          (sys_data.day * 100) + sys_data.hour;
      if (lastLoggedKey != currentLogKey) {
        pendingHourlyLog = true;
        pendingLogHour = sys_data.hour;
        pendingLogDay = sys_data.day;
        pendingLogMonth = sys_data.month;
        pendingLogYear = sys_data.year;
      }

      char clockBuf[32];
      snprintf(clockBuf, sizeof(clockBuf), "%02d:%02d:%02d  %02d/%02d/%04d",
               sys_data.hour, sys_data.minute, sys_data.second, sys_data.day,
               sys_data.month, sys_data.year);

      if (xLVGLMutex != NULL &&
          xSemaphoreTake(xLVGLMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
        if (ui_lbl_clock_date != NULL) {
          lv_label_set_text(ui_lbl_clock_date, clockBuf);
        }
        xSemaphoreGive(xLVGLMutex);
      }
    }

    // 2. Đọc cảm biến SHT30 & MQ-135 (Mỗi 2 giây)
    if (now - lastSensorUpdate >= 2000) {
      lastSensorUpdate = now;

      // 2.1 Đọc SHT30 an toàn với I2C Mutex
      SHT30_Data env;
      if (xI2CMutex != NULL) {
        xSemaphoreTake(xI2CMutex, portMAX_DELAY);
      }
      env = readSHT30();
      if (xI2CMutex != NULL) {
        xSemaphoreGive(xI2CMutex);
      }

      // 2.2 Đọc Cảm biến Khói MQ-135
      MQ135_Data smokeData = readMQ135(sys_data.smoke_sensitivity);
      mqSensorValid = smokeData.valid;
      sampledSmokeDetected = smokeData.smokeDetected;
      sys_data.smoke_detected = sampledSmokeDetected || smokeInterruptActive;

      indoorSensorValid = env.validIn;
      // MQ-135 hong/duoc thao ra khong duoc lam mat log nhiet do-do am.
      sensorDataReady = env.validIn && env.validOut;

      // Tính tốc độ tăng nhiệt trên cửa sổ tối thiểu 30 giây để không khuếch
      // đại nhiễu của cảm biến thành báo động giả.
      if (env.validIn) {
        if (dtdtReferenceTime == 0) {
          dtdtReferenceTemp = env.tempIn;
          dtdtReferenceTime = now;
          sys_data.dtdt_val = 0.0f;
        } else if (now - dtdtReferenceTime >= 30000UL) {
          float elapsedMinutes = (now - dtdtReferenceTime) / 60000.0f;
          sys_data.dtdt_val = (env.tempIn - dtdtReferenceTemp) / elapsedMinutes;
          dtdtReferenceTemp = env.tempIn;
          dtdtReferenceTime = now;
        }
      } else {
        dtdtReferenceTime = 0;
        sys_data.dtdt_val = 0.0f;
      }

      // 2.3 Đánh giá thuật toán thông gió (Magnus-Tetens)
      WeatherCondition weather;
      weather.isFoggy = env.validOut &&
                        env.humOut >= OUTDOOR_FOG_RH_THRESHOLD;
      VentAnalysis vent = evaluateVentilationFull(
          env, weather, (uint8_t)sys_data.hour, fanOutputActive);

      sys_data.temp_indoor = env.tempIn;
      sys_data.hum_indoor = env.humIn;
      sys_data.temp_outdoor = env.tempOut;
      sys_data.hum_outdoor = env.humOut;
      sys_data.vent_needed = (vent.status == VENT_ALLOWED);

      const char *forecastUpdate = NULL;
      if (lastForecastUpdate == 0 || now - lastForecastUpdate >= 300000UL) {
        forecastUpdate = get7DayVentilationForecast();
        lastForecastUpdate = now;
      }

      // In log giám sát ra Serial Monitor
      Serial.printf("[SYSTEM] %02d:%02d:%02d | Trong: %.1f°C %.0f%% | Ngoai: "
                    "%.1f°C %.0f%% | Khoi: %s (PPM: %.0f, ADC: %d, DO: %d) | Thong gio: %s\n",
                    sys_data.hour, sys_data.minute, sys_data.second, env.tempIn,
                    env.humIn, env.tempOut, env.humOut,
                    sys_data.smoke_detected ? "BAO DONG" : "AN TOAN",
                    smokeData.ppm, smokeData.rawADC,
                    smokeData.digitalAlarm ? 1 : 0,
                    sys_data.vent_needed ? "DUOC PHEP" : "CAM");

      // 2.4 Cập nhật giao diện người dùng an toàn với LVGL Mutex
      if (xLVGLMutex != NULL &&
          xSemaphoreTake(xLVGLMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
        // Cập nhật giá trị Trong kho (Kèm Điểm sương Td)
        if (ui_lbl_indoor_val != NULL) {
          char inBuf[32];
          if (env.validIn) {
            snprintf(inBuf, sizeof(inBuf), "%.1f°C | %.0f%% | Td:%.1f°", env.tempIn,
                     env.humIn, vent.dewPointIn);
          } else {
            snprintf(inBuf, sizeof(inBuf), "--.- °C | --%% | Td: --");
          }
          lv_label_set_text(ui_lbl_indoor_val, inBuf);
        }

        // Cập nhật giá trị Ngoài kho (Kèm Điểm sương Td)
        if (ui_lbl_outdoor_val != NULL) {
          char outBuf[32];
          if (env.validOut) {
            snprintf(outBuf, sizeof(outBuf), "%.1f°C | %.0f%% | Td:%.1f°", env.tempOut,
                     env.humOut, vent.dewPointOut);
          } else {
            snprintf(outBuf, sizeof(outBuf), "--.- °C | --%% | Td: --");
          }
          lv_label_set_text(ui_lbl_outdoor_val, outBuf);
        }

        // Cập nhật trạng thái Huy hiệu thông gió
        if (ui_badge_vent_decision != NULL && ui_lbl_vent_decision != NULL) {
          if (!env.validIn || !env.validOut) {
            lv_label_set_text(ui_lbl_vent_decision, "[ LOI CAM BIEN ]");
            lv_obj_set_style_bg_color(ui_badge_vent_decision,
                                      lv_color_hex(0xDC2626),
                                      LV_PART_MAIN); // Đỏ
            lv_obj_set_style_text_color(ui_lbl_vent_decision,
                                        lv_color_hex(0xFFFFFF), LV_PART_MAIN);
          } else if (sys_data.vent_needed) {
            lv_label_set_text(ui_lbl_vent_decision, "[ CAN THONG GIO ]");
            lv_obj_set_style_bg_color(ui_badge_vent_decision,
                                      lv_color_hex(0x16A34A),
                                      LV_PART_MAIN); // Xanh lá
            lv_obj_set_style_text_color(ui_lbl_vent_decision,
                                        lv_color_hex(0xFFFFFF), LV_PART_MAIN);
          } else {
            lv_label_set_text(ui_lbl_vent_decision, "[ KHONG THONG GIO ]");
            lv_obj_set_style_bg_color(ui_badge_vent_decision,
                                      lv_color_hex(0x475569),
                                      LV_PART_MAIN); // Xám Slate
            lv_obj_set_style_text_color(ui_lbl_vent_decision,
                                        lv_color_hex(0xE2E8F0), LV_PART_MAIN);
          }
        }

        // Cập nhật trạng thái tổng thể hệ thống (Header Bar)
        bool sht_in_ok = env.validIn;
        bool sht_out_ok = env.validOut;
        bool mq_ok = smokeData.valid;
        bool sd_ok = isSDCardReady();
        bool all_sensors_ok = sht_in_ok && sht_out_ok && s_rtc_ok && mq_ok && sd_ok;

        if (ui_lbl_main_status != NULL && ui_dot_main_status != NULL) {
          if (all_sensors_ok) {
            lv_label_set_text(ui_lbl_main_status, "ON DINH");
            lv_obj_set_style_text_color(ui_lbl_main_status,
                                        lv_color_hex(0x34D399), LV_PART_MAIN); // Xanh ngọc
            lv_obj_set_style_bg_color(ui_dot_main_status,
                                      lv_color_hex(0x10B981), LV_PART_MAIN); // Xanh lá
          } else {
            if (!sd_ok) {
              lv_label_set_text(ui_lbl_main_status, "LOI THE SD");
            } else if (!sht_in_ok && !sht_out_ok) {
              lv_label_set_text(ui_lbl_main_status, "LOI SHT30");
            } else if (!sht_in_ok) {
              lv_label_set_text(ui_lbl_main_status, "LOI SHT-IN");
            } else if (!sht_out_ok) {
              lv_label_set_text(ui_lbl_main_status, "LOI SHT-OUT");
            } else if (!mq_ok) {
              lv_label_set_text(ui_lbl_main_status, "LOI MQ-135");
            } else if (!s_rtc_ok) {
              lv_label_set_text(ui_lbl_main_status, "LOI DS3231");
            } else {
              lv_label_set_text(ui_lbl_main_status, "LOI SENSOR");
            }
            lv_obj_set_style_text_color(ui_lbl_main_status,
                                        lv_color_hex(0xEF4444), LV_PART_MAIN); // Đỏ
            lv_obj_set_style_bg_color(ui_dot_main_status,
                                      lv_color_hex(0xEF4444), LV_PART_MAIN); // Đỏ
          }
        }

        // Cập nhật thông số Pin / Năng lượng mặt trời
        if (ui_lbl_solar_batt != NULL) {
          char solBuf[32];
          if (sys_data.battery_percent >= 0) {
            snprintf(solBuf, sizeof(solBuf), "PIN: %d%% #",
                     sys_data.battery_percent);
          } else {
            snprintf(solBuf, sizeof(solBuf), "PIN: --%%");
          }
          lv_label_set_text(ui_lbl_solar_batt, solBuf);
        }

        // Cập nhật trạng thái Cảm biến Khói MQ-135
        if (ui_lbl_smoke_status != NULL && ui_dot_smoke != NULL) {
          if (!mq_ok) {
            lv_label_set_text(ui_lbl_smoke_status, "LOI CAM BIEN");
            lv_obj_set_style_text_color(ui_lbl_smoke_status,
                                        lv_color_hex(0xF59E0B), LV_PART_MAIN); // Màu cam
            lv_obj_set_style_bg_color(ui_dot_smoke, lv_color_hex(0xF59E0B),
                                      LV_PART_MAIN);
          } else if (sys_data.smoke_detected) {
            lv_label_set_text(ui_lbl_smoke_status, "PHAT HIEN KHOI");
            lv_obj_set_style_text_color(ui_lbl_smoke_status,
                                        lv_color_hex(0xEF4444), LV_PART_MAIN); // Đỏ
            lv_obj_set_style_bg_color(ui_dot_smoke, lv_color_hex(0xEF4444),
                                      LV_PART_MAIN);
          } else {
            lv_label_set_text(ui_lbl_smoke_status, "AN TOAN");
            lv_obj_set_style_text_color(ui_lbl_smoke_status,
                                        lv_color_hex(0x10B981), LV_PART_MAIN); // Xanh lá
            lv_obj_set_style_bg_color(ui_dot_smoke, lv_color_hex(0x10B981),
                                      LV_PART_MAIN);
          }
        }

        // Cập nhật Ngưỡng Tmax
        if (ui_lbl_tmax_val != NULL) {
          char tmaxBuf[16];
          snprintf(tmaxBuf, sizeof(tmaxBuf), "Tk: %.1f", sys_data.tmax_limit + FIRE_TK_OFFSET_C);
          lv_label_set_text(ui_lbl_tmax_val, tmaxBuf);
        }

        // Cập nhật trạng thái Còi hú
        bool is_overheat_val =
            (env.validIn &&
             env.tempIn >= sys_data.tmax_limit + FIRE_TK_OFFSET_C);
        bool is_rapid_rise_val =
            env.validIn && sys_data.dtdt_val >= sys_data.dtdt_limit;
        bool is_fire_danger_val = sys_data.smoke_detected || is_overheat_val ||
                                  is_rapid_rise_val;
        bool is_alarm_now = is_fire_danger_val || sys_data.siren_active;
        if (ui_lbl_guard_status != NULL) {
          if (is_alarm_now) {
            lv_label_set_text(ui_lbl_guard_status, "DANG HU");
            lv_obj_set_style_text_color(ui_lbl_guard_status,
                                        lv_color_hex(0xEF4444), LV_PART_MAIN);
          } else {
            lv_label_set_text(ui_lbl_guard_status, "SAN SANG");
            lv_obj_set_style_text_color(ui_lbl_guard_status,
                                        lv_color_hex(0x10B981), LV_PART_MAIN);
          }
        }

        // Cập nhật trạng thái LoRa
        if (ui_lbl_lora_status != NULL) {
          if (isLoRaReady()) {
            lv_label_set_text(ui_lbl_lora_status, "SAN SANG");
            lv_obj_set_style_text_color(ui_lbl_lora_status,
                                        lv_color_hex(0x10B981), LV_PART_MAIN);
          } else {
            lv_label_set_text(ui_lbl_lora_status, "MAT KET NOI");
            lv_obj_set_style_text_color(ui_lbl_lora_status,
                                        lv_color_hex(0xEF4444), LV_PART_MAIN);
          }
        }

        // Hien canh bao chay that ngay duoi dong LoRa. TEST COI khong hien
        // thong bao nay de tranh nham voi mot su kien chay thuc te.
        if (ui_lbl_fire_alert != NULL) {
          if (is_fire_danger_val) {
            lv_obj_clear_flag(ui_lbl_fire_alert, LV_OBJ_FLAG_HIDDEN);
          } else {
            lv_obj_add_flag(ui_lbl_fire_alert, LV_OBJ_FLAG_HIDDEN);
          }
        }

        // Cập nhật trạng thái Thẻ nhớ SD trên Màn hình 2 (ui_ScreenHistory)
        if (ui_lbl_hist_sd != NULL && ui_badge_hist_sd != NULL) {
          if (sd_ok) {
            lv_label_set_text(ui_lbl_hist_sd, "SD: SAN SANG");
            lv_obj_set_style_bg_color(ui_badge_hist_sd,
                                      lv_color_hex(0x16A34A), LV_PART_MAIN); // Xanh lá
            lv_obj_set_style_text_color(ui_lbl_hist_sd,
                                        lv_color_hex(0xFFFFFF), LV_PART_MAIN);
          } else {
            lv_label_set_text(ui_lbl_hist_sd, "SD: LOI THE!");
            lv_obj_set_style_bg_color(ui_badge_hist_sd,
                                      lv_color_hex(0xDC2626), LV_PART_MAIN); // Đỏ
            lv_obj_set_style_text_color(ui_lbl_hist_sd,
                                        lv_color_hex(0xFFFFFF), LV_PART_MAIN);
          }
        }

        if (ui_lbl_hist_sd_detail != NULL) {
          if (sd_ok) {
            lv_label_set_text(ui_lbl_hist_sd_detail, "The SD: 16 GB\n(Ghi log: TOT)");
            lv_obj_set_style_text_color(ui_lbl_hist_sd_detail,
                                        lv_color_hex(0x34D399), LV_PART_MAIN); // Xanh ngọc
          } else {
            lv_label_set_text(ui_lbl_hist_sd_detail, "The SD: LOI THE!\n(Chua nhan the)");
            lv_obj_set_style_text_color(ui_lbl_hist_sd_detail,
                                        lv_color_hex(0xEF4444), LV_PART_MAIN); // Đỏ
          }
        }

        // Cập nhật Dự báo thời cơ thông gió 7 ngày
        if (ui_lbl_forecast_val != NULL && forecastUpdate != NULL) {
          lv_label_set_text(ui_lbl_forecast_val, forecastUpdate);
        }

        xSemaphoreGive(xLVGLMutex);
      }
    }

    // 3. Xử lý logic Còi hú báo động tức thì (Phản hồi nhanh < 100ms)
    sys_data.smoke_detected = sampledSmokeDetected || smokeInterruptActive;
    bool is_overheat = indoorSensorValid &&
                       sys_data.temp_indoor >=
                           sys_data.tmax_limit + FIRE_TK_OFFSET_C;
    bool is_rapid_rise = indoorSensorValid &&
                         sys_data.dtdt_val >= sys_data.dtdt_limit;
    bool is_fire_danger = sys_data.smoke_detected || is_overheat ||
                          is_rapid_rise;
    bool is_alarm_active = is_fire_danger || sys_data.siren_active;
    digitalWrite(BUZZER_PIN, is_alarm_active ? HIGH : LOW);

    static bool last_buzzer_state = false;
    if (is_alarm_active != last_buzzer_state) {
      last_buzzer_state = is_alarm_active;
      Serial.printf("[BUZZER] >>> TRẠNG THÁI CÒI: %s (GPIO 13 = %s | Lý do: %s) <<<\n",
                    is_alarm_active ? "BẬT HÚ" : "TẮT",
                    is_alarm_active ? "HIGH" : "LOW",
                    sys_data.siren_active ? "TEST CÒI" :
                    (sys_data.smoke_detected ? "CÓ KHÓI" :
                    (is_rapid_rise ? "TĂNG NHIỆT NHANH" : "QUÁ NHIỆT")));
    }

    // 4. Xử lý điều khiển 2 Rơ-le Quạt thông gió 12V (1 Hút + 1 Thổi) tức thì (Phản hồi < 100ms)
    // ƯU TIÊN 1: Khi nhấn nút "TEST QUẠT" trên màn hình -> BẬT CƯỠNG BỨC 2 QUẠT NGAY LẬP TỨC
    // ƯU TIÊN 2: Khi chạy Tự động -> BẬT khi Cần thông gió (vent_needed) VÀ KHÔNG có khói
    // TEST COI chi thu ngo ra coi/LoRa, khong duoc lam relay quat nhay.
    // Chi su kien chay that moi kich hoat lien dong dung quat.
    bool is_fan_active = (sys_data.fan_test_active || sys_data.vent_needed) &&
                         !is_fire_danger;
    fanOutputActive = is_fan_active;
    digitalWrite(RELAY_FAN_EXHAUST_PIN, is_fan_active ? RELAY_FAN_ACTIVE : !RELAY_FAN_ACTIVE);
    digitalWrite(RELAY_FAN_INTAKE_PIN, is_fan_active ? RELAY_FAN_ACTIVE : !RELAY_FAN_ACTIVE);

    static bool last_fan_state = false;
    if (is_fan_active != last_fan_state) {
      last_fan_state = is_fan_active;
      Serial.printf("[RELAY] >>> 2 RƠ-LE QUẠT 12V: %s (Hút GPIO 14 = %s, Thổi GPIO 16 = %s | Chế độ: %s) <<<\n",
                    is_fan_active ? "ĐÓNG TIẾP ĐIỂM (BẬT)" : "NGẮT TIẾP ĐIỂM (TẮT)",
                    (is_fan_active ? RELAY_FAN_ACTIVE : !RELAY_FAN_ACTIVE) == HIGH ? "HIGH" : "LOW",
                    (is_fan_active ? RELAY_FAN_ACTIVE : !RELAY_FAN_ACTIVE) == HIGH ? "HIGH" : "LOW",
                    sys_data.fan_test_active ? "TEST THỦ CÔNG" : "TỰ ĐỘNG THÔNG GIÓ");
    }

    if (pendingHourlyLog && sensorDataReady) {
      HourlyLogRecord_t rec = {};
      rec.hour = (uint8_t)pendingLogHour;
      rec.tempIn = sys_data.temp_indoor;
      rec.humIn = sys_data.hum_indoor;
      rec.tempOut = sys_data.temp_outdoor;
      rec.humOut = sys_data.hum_outdoor;
      rec.smokeState = !mqSensorValid ? 2 : (sys_data.smoke_detected ? 1 : 0);
      rec.fanState = is_fan_active ? 1 : 0;
      rec.buzzerState = is_alarm_active ? 1 : 0;
      rec.valid = 1;

      char dateBuf[16];
      snprintf(dateBuf, sizeof(dateBuf), "%02d/%02d/%04d", pendingLogDay,
               pendingLogMonth, pendingLogYear);
      saveHourlyLog(&rec, dateBuf);
      lastLoggedKey = (pendingLogYear * 1000000) +
                      (pendingLogMonth * 10000) +
                      (pendingLogDay * 100) + pendingLogHour;
      pendingHourlyLog = false;
    }

    // Chay that hoac lenh chan doan Serial moi phat LoRa. TEST COI tren giao
    // dien va trang thai binh thuong khong phat.
    bool loraTestActive = (int32_t)(s_loraTestUntil - now) > 0;
    bool shouldSendFire = is_fire_danger || loraTestActive;
    if (!shouldSendFire) {
      fireSignalSent = false;
      lastFireSignalTime = 0;
    } else if (isLoRaReady() &&
               (!fireSignalSent ||
                (unsigned long)(now - lastFireSignalTime) >= FIRE_REPEAT_INTERVAL_MS)) {
      if (sendLoRaFireTrigger()) {
        fireSignalSent = true;
        lastFireSignalTime = now;
      }
    }

    serviceStorage();

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

// ==============================================================================
// SETUP: KHỞI TẠO PHẦN CỨNG & KHỞI ĐỘNG 2 CORES
// ==============================================================================
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=======================================================");
  Serial.println("   HE THONG GIAM SAT KHO & TIEN BAO CHAY - DUAL CORE   ");
  Serial.println("   ST7796 (SPI) + GT911 (I2C) + SHT30 + DS3231 + MQ135 ");
  Serial.println("   SD CARD (SPI CS 5) + LORA SX1278 (SPI CS 17)       ");
  Serial.println("=======================================================");

  // 0. Tạo các Mutex bảo vệ tài nguyên đa luồng giữa 2 Cores
  xSPIMutex = xSemaphoreCreateMutex();
  xI2CMutex = xSemaphoreCreateMutex();
  xLVGLMutex = xSemaphoreCreateMutex();
  if (xSPIMutex == NULL || xI2CMutex == NULL || xLVGLMutex == NULL) {
    Serial.println("[FATAL] Khong du RAM de tao mutex!");
    delay(1000);
    ESP.restart();
  }

  // 1. Khởi tạo Còi hú báo động (GPIO 13) & 2 Rơ-le Quạt 12V (GPIO 14 & 16)
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(RELAY_FAN_EXHAUST_PIN, OUTPUT);
  digitalWrite(RELAY_FAN_EXHAUST_PIN, !RELAY_FAN_ACTIVE);
  pinMode(RELAY_FAN_INTAKE_PIN, OUTPUT);
  digitalWrite(RELAY_FAN_INTAKE_PIN, !RELAY_FAN_ACTIVE);
  Serial.println("[RELAY] 2 Ro-le Quat 12V da khoi tao: Quat Hut (GPIO 14) & Quat Thoi (GPIO 16)");

  // 2. Nạp cấu hình trước khi tạo giao diện.
  loadSettingsFromNVS();

  // 3. Kích hoạt đèn nền màn hình (GPIO 27) & Khởi tạo màn hình ST7796
  pinMode(TFT_BL_PIN, OUTPUT);
  digitalWrite(TFT_BL_PIN, HIGH);

  tft.init();
  tft.setRotation(1); // Chế độ ngang 480x320 (Landscape)
  tft.fillScreen(TFT_BLACK);
  Serial.println("[TFT] ST7796 SPI da khoi tao (480x320, Rotation 1)");

  // 4. Khởi tạo bus I2C & Cảm ứng GT911 ở tốc độ 400kHz (Fast I2C)
  Wire.begin(TOUCH_SDA_PIN, TOUCH_SCL_PIN, 400000);
  Wire.setClock(400000);

  ts.begin();
  ts.setRotation(ROTATION_INVERTED);
  Serial.println("[TOUCH] GT911 I2C Fast Mode (400kHz) da khoi tao");

  // 5. Khởi tạo RTC DS3231 (Bus I2C0: GPIO 21/22)
  initDS3231();
  RTC_DateTime dt = readDS3231();
  sys_data.hour = dt.hour;
  sys_data.minute = dt.minute;
  sys_data.second = dt.second;
  sys_data.day = dt.day;
  sys_data.month = dt.month;
  sys_data.year = dt.year;

  // 6. Khởi tạo lưu trữ sau RTC để danh sách log dùng đúng ngày hiện tại.
  initStorage();
  initLoRa();

  // 7. Khởi tạo Cảm biến khói MQ-135 (AO: GPIO 34, DO: GPIO 35)
  initMQ135(MQ135_AO_PIN, MQ135_DO_PIN);

  // 8. Khởi tạo 2 cảm biến SHT30 (Trong kho: GPIO 21/22, Ngoài kho: GPIO 25/26)
  initSHT30();

  // 9. Khởi tạo LVGL 8.3 & Bộ đệm đôi lớn (Double Buffering 480x30 dòng)
  lv_init();
  buf1 = (lv_color_t *)heap_caps_malloc(TFT_WIDTH_RES * 30 * sizeof(lv_color_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  buf2 = (lv_color_t *)heap_caps_malloc(TFT_WIDTH_RES * 30 * sizeof(lv_color_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (buf1 == NULL || buf2 == NULL) {
    if (buf1 != NULL) {
      heap_caps_free(buf1);
    }
    if (buf2 != NULL) {
      heap_caps_free(buf2);
    }
    buf1 = (lv_color_t *)malloc(TFT_WIDTH_RES * 15 * sizeof(lv_color_t));
    buf2 = NULL;
    if (buf1 == NULL) {
      Serial.println("[FATAL] Khong du RAM cho bo dem LVGL. Khoi dong lai!");
      delay(1000);
      ESP.restart();
    }
    lv_disp_draw_buf_init(&draw_buf, buf1, NULL, TFT_WIDTH_RES * 15);
  } else {
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, TFT_WIDTH_RES * 30);
  }

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = TFT_WIDTH_RES;
  disp_drv.ver_res = TFT_HEIGHT_RES;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  static lv_indev_drv_t indev_drv;
  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_drv_register(&indev_drv);

  // 10. Khởi tạo giao diện người dùng
  ui_init();
  Serial.println("[UI] Giao dien SquareLine da nap thanh cong!");

  // 11. Tạo 2 Task FreeRTOS chạy độc lập trên 2 Cores (UI: Priority 3 trên Core 1, System: Priority 2 trên Core 0)
  BaseType_t uiTaskOk =
      xTaskCreatePinnedToCore(Task_UI, "Task_UI", 8192, NULL, 3, NULL, 1);
  BaseType_t systemTaskOk = xTaskCreatePinnedToCore(
      Task_System, "Task_System", 8192, NULL, 2, NULL, 0);
  if (uiTaskOk != pdPASS || systemTaskOk != pdPASS) {
    Serial.println("[FATAL] Khong tao duoc FreeRTOS task!");
    digitalWrite(BUZZER_PIN, HIGH);
  }

  Serial.println("[SYSTEM] He thong FreeRTOS Industrial Dual-Core san sang hoat dong!");
}

void loop() { vTaskDelay(portMAX_DELAY); }
