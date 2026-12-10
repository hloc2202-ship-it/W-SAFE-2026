#include "storage.h"
#include "display_config.h"
#include "ui/ui_events.h"
#include <Arduino.h>
#include <FS.h>
#include <Preferences.h>
#include <SD.h>
#include <SPI.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define MAX_HISTORY_DAYS 90
#define HOURS_PER_DAY 24
#define SD_HOTPLUG_CHECK_MS 5000UL

#ifndef SD_CS_PIN
#define SD_CS_PIN 5
#endif

// Mutex bảo vệ đường truyền SPI chung giữa TFT (ST7796) và Thẻ nhớ (SD Card)
extern SemaphoreHandle_t xSPIMutex;

static bool lockSPI(TickType_t timeout = pdMS_TO_TICKS(500)) {
  if (xSPIMutex != NULL) {
    if (xSemaphoreTake(xSPIMutex, timeout) == pdTRUE) {
      digitalWrite(TFT_CS_PIN, HIGH);
      digitalWrite(LORA_CS_PIN, HIGH);
      digitalWrite(SD_CS_PIN, HIGH);
      return true;
    }
    return false;
  }
  digitalWrite(TFT_CS_PIN, HIGH);
  digitalWrite(LORA_CS_PIN, HIGH);
  digitalWrite(SD_CS_PIN, HIGH);
  return true;
}

static void unlockSPI(void) {
  digitalWrite(SD_CS_PIN, HIGH);
  digitalWrite(LORA_CS_PIN, HIGH);
  digitalWrite(TFT_CS_PIN, HIGH);
  if (xSPIMutex != NULL) {
    xSemaphoreGive(xSPIMutex);
  }
}

// Trạng thái thẻ nhớ SD và bộ đệm log 24 giờ của ngày hôm nay
static bool s_sd_ready = false;
static HourlyLogRecord_t s_today_log[HOURS_PER_DAY];
static char s_today_date_str[16] = "";

// Cấu trúc lưu trữ danh sách ngày có file log thực tế trong thẻ nhớ
struct DateItem {
  char filename[32]; // VD: "2026-09-14.csv"
  char display[32];  // VD: "14/09/2026 (Hôm nay)" hoặc "14/09/2026"
};

static DateItem s_date_list[MAX_HISTORY_DAYS];
static int s_date_count = 0;
static char s_dropdown_options[3072] = "";

static void clearTodayLog(void) {
  for (int h = 0; h < HOURS_PER_DAY; h++) {
    s_today_log[h] = {};
    s_today_log[h].hour = (uint8_t)h;
  }
}

bool isSDCardReady(void) { return s_sd_ready; }

const char *getHistoryDropdownOptions(void) { return s_dropdown_options; }

// Chuyển đổi định dạng "DD/MM/YYYY" sang "YYYY-MM-DD.csv"
static void convertDateToFilename(const char *dateStr, char *outFilename,
                                  size_t outSize) {
  int d = 0, m = 0, y = 0;
  if (sscanf(dateStr, "%d/%d/%d", &d, &m, &y) == 3) {
    snprintf(outFilename, outSize, "%04d-%02d-%02d.csv", y, m, d);
  } else {
    snprintf(outFilename, outSize, "%s.csv", dateStr);
  }
}

// Đọc toàn bộ 24 bản ghi của một ngày từ file CSV trên thẻ SD
static bool readDailyLogFromSD(const char *filename,
                               HourlyLogRecord_t records[HOURS_PER_DAY]) {
  for (int h = 0; h < HOURS_PER_DAY; h++) {
    records[h].hour = (uint8_t)h;
    records[h].tempIn = 0.0f;
    records[h].humIn = 0.0f;
    records[h].tempOut = 0.0f;
    records[h].humOut = 0.0f;
    records[h].smokeState = 0;
    records[h].fanState = 0;
    records[h].buzzerState = 0;
    records[h].valid = 0;
  }

  if (!s_sd_ready)
    return false;

  if (!lockSPI())
    return false;

  char path[64];
  snprintf(path, sizeof(path), "/logs/%s", filename);

  if (!SD.exists(path)) {
    unlockSPI();
    return false;
  }

  File f = SD.open(path, FILE_READ);
  if (!f) {
    unlockSPI();
    return false;
  }

  // Đọc từng dòng CSV
  while (f.available()) {
    String line = f.readStringUntil('\n');
    line.trim();
    if (line.length() == 0 || line.startsWith("Hour") ||
        line.startsWith("hour")) {
      continue; // Bỏ qua tiêu đề
    }

    int h = 0, smoke = 0, fan = 0, buzzer = 0;
    float tIn = 0.0f, hIn = 0.0f, tOut = 0.0f, hOut = 0.0f;

    if (sscanf(line.c_str(), "%d,%f,%f,%f,%f,%d,%d,%d", &h, &tIn, &hIn, &tOut,
               &hOut, &smoke, &fan, &buzzer) >= 5) {
      if (h >= 0 && h < HOURS_PER_DAY) {
        records[h].hour = (uint8_t)h;
        records[h].tempIn = tIn;
        records[h].humIn = hIn;
        records[h].tempOut = tOut;
        records[h].humOut = hOut;
        records[h].smokeState = (uint8_t)smoke;
        records[h].fanState = (uint8_t)fan;
        records[h].buzzerState = (uint8_t)buzzer;
        records[h].valid = 1;
      }
    }
  }

  f.close();
  unlockSPI();
  return true;
}

// Ghi toàn bộ 24 bản ghi của một ngày vào file CSV trên thẻ SD
static bool writeDailyLogToSD(const char *filename,
                              const HourlyLogRecord_t records[HOURS_PER_DAY]) {
  if (!s_sd_ready)
    return false;

  if (!lockSPI())
    return false;

  char path[64];
  char tempPath[72];
  char backupPath[72];
  snprintf(path, sizeof(path), "/logs/%s", filename);
  snprintf(tempPath, sizeof(tempPath), "%s.tmp", path);
  snprintf(backupPath, sizeof(backupPath), "%s.bak", path);

  // Ghi ban moi vao file tam. Chi thay file chinh sau khi da ghi/flush xong.
  if (SD.exists(tempPath)) {
    SD.remove(tempPath);
  }
  File f = SD.open(tempPath, FILE_WRITE);
  if (!f) {
    unlockSPI();
    Serial.printf("[SD] Loi khong the tao file tam: %s\n", tempPath);
    return false;
  }

  f.println("Hour,TempIn,HumIn,TempOut,HumOut,Smoke,Fan,Buzzer");
  for (int h = 0; h < HOURS_PER_DAY; h++) {
    if (records[h].valid) {
      f.printf("%d,%.1f,%.1f,%.1f,%.1f,%d,%d,%d\n", records[h].hour,
               records[h].tempIn, records[h].humIn, records[h].tempOut,
               records[h].humOut, records[h].smokeState, records[h].fanState,
               records[h].buzzerState);
    }
  }

  f.flush();
  f.close();

  if (SD.exists(backupPath)) {
    SD.remove(backupPath);
  }
  bool hadOldFile = SD.exists(path);
  if (hadOldFile && !SD.rename(path, backupPath)) {
    SD.remove(tempPath);
    unlockSPI();
    Serial.printf("[SD] Loi khong the tao ban sao luu: %s\n", path);
    return false;
  }
  if (!SD.rename(tempPath, path)) {
    if (hadOldFile) {
      SD.rename(backupPath, path);
    }
    unlockSPI();
    Serial.printf("[SD] Loi khong the thay file chinh: %s\n", path);
    return false;
  }
  if (hadOldFile) {
    SD.remove(backupPath);
  }
  unlockSPI();
  return true;
}

// Làm mới danh sách ngày có thực tế từ thẻ nhớ SD
static bool isDailyLogName(const char *rawName, char *nameOut,
                           size_t nameOutSize) {
  const char *slash = strrchr(rawName, '/');
  const char *name = (slash != NULL) ? slash + 1 : rawName;
  int y = 0, m = 0, d = 0;
  char tail = '\0';
  if (sscanf(name, "%4d-%2d-%2d.csv%c", &y, &m, &d, &tail) != 3 ||
      y < 2024 || y > 2099 || m < 1 || m > 12 || d < 1 || d > 31) {
    return false;
  }
  strncpy(nameOut, name, nameOutSize - 1);
  nameOut[nameOutSize - 1] = '\0';
  return true;
}

static void pruneHistoryTo90Days(void) {
  if (!s_sd_ready)
    return;

  while (true) {
    if (!lockSPI())
      return;

    int count = 0;
    char oldest[32] = "";
    File root = SD.open("/logs");
    if (root && root.isDirectory()) {
      File file = root.openNextFile();
      while (file) {
        if (!file.isDirectory()) {
          char name[32];
          if (isDailyLogName(file.name(), name, sizeof(name))) {
            count++;
            if (oldest[0] == '\0' || strcmp(name, oldest) < 0) {
              strncpy(oldest, name, sizeof(oldest) - 1);
              oldest[sizeof(oldest) - 1] = '\0';
            }
          }
        }
        file.close();
        file = root.openNextFile();
      }
      root.close();
    }

    if (count <= MAX_HISTORY_DAYS || oldest[0] == '\0') {
      unlockSPI();
      return;
    }

    char path[64];
    snprintf(path, sizeof(path), "/logs/%s", oldest);
    bool removed = SD.remove(path);
    unlockSPI();
    if (!removed) {
      Serial.printf("[SD] Khong the xoa log cu: %s\n", path);
      return;
    }
    Serial.printf("[SD] Da xoa log cu vuot 90 ngay: %s\n", path);
  }
}

void refreshHistoryDropdownList(void) {
  s_date_count = 0;

  // 1. Ngày hôm nay luôn là vị trí số 0
  char todayFn[32];
  char todayDisp[32];
  snprintf(todayFn, sizeof(todayFn), "%04d-%02d-%02d.csv", sys_data.year,
           sys_data.month, sys_data.day);
  snprintf(todayDisp, sizeof(todayDisp), "%02d/%02d/%04d (Hom nay)",
           sys_data.day, sys_data.month, sys_data.year);

  strncpy(s_date_list[0].filename, todayFn, sizeof(s_date_list[0].filename));
  strncpy(s_date_list[0].display, todayDisp, sizeof(s_date_list[0].display));
  s_date_list[0].filename[sizeof(s_date_list[0].filename) - 1] = '\0';
  s_date_list[0].display[sizeof(s_date_list[0].display) - 1] = '\0';
  s_date_count = 1;

  // 2. Quét thư mục /logs trên thẻ nhớ SD để tìm các ngày lịch sử đã lưu
  if (s_sd_ready) {
    if (lockSPI()) {
      File root = SD.open("/logs");
      if (root && root.isDirectory()) {
        File file = root.openNextFile();
        while (file && s_date_count < MAX_HISTORY_DAYS) {
          if (!file.isDirectory()) {
            const char *rawName = file.name();
            // Lấy tên file gốc (bỏ prefix đường dẫn nếu có)
            const char *slash = strrchr(rawName, '/');
            const char *fn = (slash != NULL) ? (slash + 1) : rawName;

            // Kiểm tra định dạng YYYY-MM-DD.csv
            int y = 0, m = 0, d = 0;
            if (sscanf(fn, "%04d-%02d-%02d.csv", &y, &m, &d) == 3) {
              if (strcmp(fn, todayFn) != 0) { // Không trùng ngày hôm nay
                strncpy(s_date_list[s_date_count].filename, fn,
                        sizeof(s_date_list[s_date_count].filename) - 1);
                s_date_list[s_date_count]
                    .filename[sizeof(s_date_list[s_date_count].filename) - 1] = '\0';
                snprintf(s_date_list[s_date_count].display,
                         sizeof(s_date_list[s_date_count].display),
                         "%02d/%02d/%04d", d, m, y);
                s_date_count++;
              }
            }
          }
          file = root.openNextFile();
        }
        root.close();
      }
      unlockSPI();
    }

    // Sắp xếp các ngày lịch sử theo thứ tự mới nhất -> cũ nhất (ngoại trừ index 0 là hôm nay)
    if (s_date_count > 2) {
      for (int i = 1; i < s_date_count - 1; i++) {
        for (int j = i + 1; j < s_date_count; j++) {
          if (strcmp(s_date_list[i].filename, s_date_list[j].filename) < 0) {
            DateItem temp = s_date_list[i];
            s_date_list[i] = s_date_list[j];
            s_date_list[j] = temp;
          }
        }
      }
    }
  }

  // 3. Tạo chuỗi danh sách các tùy chọn cho Dropdown LVGL
  s_dropdown_options[0] = '\0';
  for (int i = 0; i < s_date_count; i++) {
    strlcat(s_dropdown_options, s_date_list[i].display,
            sizeof(s_dropdown_options));
    if (i < s_date_count - 1) {
      strlcat(s_dropdown_options, "\n", sizeof(s_dropdown_options));
    }
  }

  if (!s_sd_ready) {
    strlcat(s_dropdown_options, "\n[ THE NHO SD CHUA KET NOI ]",
            sizeof(s_dropdown_options));
  }
}

void initStorage(void) {
  // 1. Khởi tạo mảng log hôm nay trong RAM (tất cả các giờ ban đầu là chưa có dữ liệu)
  clearTodayLog();

  // 2. Khởi tạo bus SPI (SCLK 18, MISO 19, MOSI 23, CS 5) và giải phóng các chân CS
  pinMode(SD_CS_PIN, OUTPUT);
  digitalWrite(SD_CS_PIN, HIGH);
  pinMode(TFT_CS_PIN, OUTPUT);
  digitalWrite(TFT_CS_PIN, HIGH);
  pinMode(LORA_CS_PIN, OUTPUT);
  digitalWrite(LORA_CS_PIN, HIGH);

  pinMode(SD_MISO_PIN, INPUT_PULLUP);

  // TFT_eSPI already started the shared VSPI bus on 18/19/23. Calling
  // SPI.begin() again registers a duplicate APB callback on ESP32 Arduino.

  // 3. Khởi tạo thẻ nhớ SD qua giao tiếp SPI
  Serial.printf("[SD] Dang khoi tao the nho tren chan CS = GPIO %d (SCLK=%d, MISO=%d, MOSI=%d)...\n",
                SD_CS_PIN, SD_SCLK_PIN, SD_MISO_PIN, SD_MOSI_PIN);
  s_sd_ready = SD.begin(SD_CS_PIN, SPI, 20000000);
  if (!s_sd_ready) {
    Serial.println("[SD] Thu lai o toc do SPI 10MHz...");
    s_sd_ready = SD.begin(SD_CS_PIN, SPI, 10000000);
  }
  if (!s_sd_ready) {
    Serial.println("[SD] Thu lai o toc do SPI 4MHz...");
    s_sd_ready = SD.begin(SD_CS_PIN, SPI, 4000000);
  }

  if (s_sd_ready) {
    uint64_t cardSizeMB = SD.cardSize() / (1024 * 1024);
    Serial.printf("[SD] >>> THE NHO SD SAN SANG! Dung luong: %llu MB <<<\n",
                  cardSizeMB);

    if (lockSPI()) {
      if (!SD.exists("/logs")) {
        SD.mkdir("/logs");
        Serial.println("[SD] Da tao thu muc /logs");
      }
      File testF = SD.open("/logs/boot_test.txt", FILE_WRITE);
      if (testF) {
        testF.println("Smart Warehouse - SD Card Read/Write Test OK");
        testF.close();
        Serial.println("[SD] >>> KIEM TRA GHI FILE /logs/boot_test.txt: THANH CONG! <<<");
      } else {
        Serial.println("[SD] Canh bao: Khong the tao file ghi tren the nho!");
      }
      unlockSPI();
    }
  } else {
    Serial.println("[SD] Canh bao: Khong tim thay the nho SD! He thong van "
                   "hoat dong va luu nhat ky trong RAM.");
  }

  // 4. Quét danh sách ngày thực tế cho Dropdown
  pruneHistoryTo90Days();
  refreshHistoryDropdownList();
}

void serviceStorage(void) {
  static unsigned long lastCheck = 0;
  unsigned long now = millis();
  if (now - lastCheck < SD_HOTPLUG_CHECK_MS) {
    return;
  }
  lastCheck = now;

  bool wasReady = s_sd_ready;
  bool mountedNow = false;

  if (!lockSPI(pdMS_TO_TICKS(1000))) {
    return;
  }

  if (s_sd_ready) {
    File root = SD.open("/logs", FILE_READ);
    bool healthy = root && root.isDirectory();
    if (root) {
      root.close();
    }
    if (!healthy || SD.cardType() == CARD_NONE) {
      SD.end();
      s_sd_ready = false;
    }
  } else {
    SD.end();
    s_sd_ready = SD.begin(SD_CS_PIN, SPI, 20000000);
    if (!s_sd_ready) {
      SD.end();
      s_sd_ready = SD.begin(SD_CS_PIN, SPI, 10000000);
    }
    if (!s_sd_ready) {
      SD.end();
      s_sd_ready = SD.begin(SD_CS_PIN, SPI, 4000000);
    }

    if (s_sd_ready && SD.cardType() != CARD_NONE) {
      if (!SD.exists("/logs")) {
        SD.mkdir("/logs");
      }
      File root = SD.open("/logs", FILE_READ);
      mountedNow = root && root.isDirectory();
      if (root) {
        root.close();
      }
    }
    if (!mountedNow) {
      SD.end();
      s_sd_ready = false;
    }
  }

  unlockSPI();

  if (wasReady && !s_sd_ready) {
    Serial.println("[SD] >>> DA RUT THE - CHUYEN SANG LUU TAM TRONG RAM <<<");
    refreshHistoryDropdownList();
  } else if (!wasReady && s_sd_ready) {
    Serial.println("[SD] >>> DA NHAN LAI THE - TU DONG KHOI PHUC <<<");
    pruneHistoryTo90Days();
    refreshHistoryDropdownList();

    // Dong bo cac moc gio da giu trong RAM trong thoi gian mat the.
    if (s_today_date_str[0] != '\0') {
      char filename[32];
      convertDateToFilename(s_today_date_str, filename, sizeof(filename));
      if (writeDailyLogToSD(filename, s_today_log)) {
        Serial.println("[SD] Da dong bo log RAM vao the sau khi gan lai.");
      }
    }
  }
}

void saveHourlyLog(const HourlyLogRecord_t *rec, const char *dateStr) {
  if (rec == NULL || dateStr == NULL || rec->hour >= HOURS_PER_DAY)
    return;

  // A long-running controller must not carry yesterday's RAM records into the
  // next day's CSV file.
  bool dateChanged = s_today_date_str[0] == '\0' ||
                     strncmp(s_today_date_str, dateStr,
                             sizeof(s_today_date_str)) != 0;
  if (dateChanged && s_today_date_str[0] != '\0') {
    clearTodayLog();
  }

  strncpy(s_today_date_str, dateStr, sizeof(s_today_date_str) - 1);
  s_today_date_str[sizeof(s_today_date_str) - 1] = '\0';

  // Cập nhật bản ghi vào RAM
  s_today_log[rec->hour] = *rec;
  s_today_log[rec->hour].valid = 1;

  // Ghi vào file CSV trên thẻ nhớ SD nếu có thẻ
  if (s_sd_ready) {
    char fn[32];
    convertDateToFilename(dateStr, fn, sizeof(fn));

    // Đọc các bản ghi trước đó từ thẻ SD nếu có để đảm bảo không bị ghi đè mất giờ cũ
    HourlyLogRecord_t existingDay[HOURS_PER_DAY];
    if (readDailyLogFromSD(fn, existingDay)) {
      for (int h = 0; h < HOURS_PER_DAY; h++) {
        if (existingDay[h].valid && !s_today_log[h].valid) {
          s_today_log[h] = existingDay[h];
        }
      }
    }

    if (!writeDailyLogToSD(fn, s_today_log)) {
      return;
    }
    Serial.printf("[SD] Da ghi log gio %02d:00 ngay %s vao the nho: Trong: "
                  "%.1f°C %.0f%% | Ngoai: %.1f°C %.0f%%\n",
                  rec->hour, dateStr, rec->tempIn, rec->humIn, rec->tempOut,
                  rec->humOut);
    if (dateChanged) {
      pruneHistoryTo90Days();
      refreshHistoryDropdownList();
    }
  }
}

void populateHistoryTable(lv_obj_t *table, uint16_t dayIndex) {
  if (table == NULL)
    return;

  // Cấu hình kích thước bảng: 25 hàng, 6 cột
  lv_table_set_row_cnt(table, 25);
  lv_table_set_col_cnt(table, 6);

  // Độ rộng cột
  lv_table_set_col_width(table, 0, 50); // GIO
  lv_table_set_col_width(table, 1, 88); // TRONG KHO
  lv_table_set_col_width(table, 2, 88); // NGOAI KHO
  lv_table_set_col_width(table, 3, 68); // KHOI
  lv_table_set_col_width(table, 4, 45); // QUAT
  lv_table_set_col_width(table, 5, 45); // COI

  // 1. Tiêu đề cột (Hàng 0)
  lv_table_set_cell_value(table, 0, 0, "GIO");
  lv_table_set_cell_value(table, 0, 1, "TRONG KHO");
  lv_table_set_cell_value(table, 0, 2, "NGOAI KHO");
  lv_table_set_cell_value(table, 0, 3, "KHOI");
  lv_table_set_cell_value(table, 0, 4, "QUAT");
  lv_table_set_cell_value(table, 0, 5, "COI");

  // 2. Lấy dữ liệu thực tế của ngày được chọn
  HourlyLogRecord_t records[HOURS_PER_DAY];
  for (int h = 0; h < HOURS_PER_DAY; h++) {
    records[h].hour = (uint8_t)h;
    records[h].valid = 0;
  }

  if (dayIndex == 0) {
    // Ngày hôm nay: Lấy từ RAM và đồng bộ từ file SD nếu có
    for (int h = 0; h < HOURS_PER_DAY; h++) {
      records[h] = s_today_log[h];
    }
    if (s_sd_ready) {
      char todayFn[32];
      snprintf(todayFn, sizeof(todayFn), "%04d-%02d-%02d.csv", sys_data.year,
               sys_data.month, sys_data.day);
      HourlyLogRecord_t sdDay[HOURS_PER_DAY];
      if (readDailyLogFromSD(todayFn, sdDay)) {
        for (int h = 0; h < HOURS_PER_DAY; h++) {
          if (sdDay[h].valid) {
            records[h] = sdDay[h];
          }
        }
      }
    }
  } else if (dayIndex < (uint16_t)s_date_count) {
    // Ngày lịch sử trong thẻ SD
    readDailyLogFromSD(s_date_list[dayIndex].filename, records);
  }

  // 3. Điền 24 hàng dữ liệu thực tế (BỎ HOÀN TOÀN SỐ LIỆU ẢO)
  for (int h = 0; h < HOURS_PER_DAY; h++) {
    uint16_t row = h + 1;
    char buf[32];

    // Cột 0: Giờ
    snprintf(buf, sizeof(buf), "%02d:00", h);
    lv_table_set_cell_value(table, row, 0, buf);

    if (records[h].valid) {
      // Dữ liệu đo thực tế đã ghi nhận
      snprintf(buf, sizeof(buf), "%.1f°C %.0f%%", records[h].tempIn,
               records[h].humIn);
      lv_table_set_cell_value(table, row, 1, buf);

      snprintf(buf, sizeof(buf), "%.1f°C %.0f%%", records[h].tempOut,
               records[h].humOut);
      lv_table_set_cell_value(table, row, 2, buf);

      const char *smokeText = records[h].smokeState == 0
                                  ? "An Toan"
                                  : (records[h].smokeState == 1 ? "BAO KHOI"
                                                                 : "LOI CB");
      lv_table_set_cell_value(table, row, 3, smokeText);
      lv_table_set_cell_value(table, row, 4,
                              (records[h].fanState == 1) ? "BAT" : "TAT");
      lv_table_set_cell_value(table, row, 5,
                              (records[h].buzzerState == 1) ? "BAT" : "TAT");
    } else {
      // Giờ chưa có dữ liệu thực tế -> Hiển thị dấu gạch rõ ràng, không hiển thị ảo
      lv_table_set_cell_value(table, row, 1, "--.-°C --%");
      lv_table_set_cell_value(table, row, 2, "--.-°C --%");
      lv_table_set_cell_value(table, row, 3, "--");
      lv_table_set_cell_value(table, row, 4, "--");
      lv_table_set_cell_value(table, row, 5, "--");
    }
  }
}

// -----------------------------------------------------------------------------
// Thuật toán Magnus-Tetens tính Độ ẩm tuyệt đối A (g/m3) & Điểm sương Td (°C)
// -----------------------------------------------------------------------------
static float calcAbsHum(float t, float h) {
  float es = 6.112f * expf((17.67f * t) / (t + 243.5f));
  float e = (h / 100.0f) * es;
  return (216.7f * e) / (t + 273.15f);
}

static float calcDewPt(float t, float h) {
  float a = 17.27f;
  float b = 237.7f;
  float alpha = ((a * t) / (b + t)) + logf(h / 100.0f);
  return (b * alpha) / (a - alpha);
}

struct ForecastWindow {
  int start;
  int end;
  int confidence;
};

static ForecastWindow findBestWindow(const int score[HOURS_PER_DAY],
                                     const int samples[HOURS_PER_DAY],
                                     int firstHour, int lastHour) {
  ForecastWindow best = {-1, -1, 0};
  int runStart = -1;
  int runScore = 0;
  int runSamples = 0;

  for (int h = firstHour; h <= lastHour + 1; h++) {
    bool suitable = h <= lastHour && samples[h] >= 2 &&
                    score[h] * 2 >= samples[h];
    if (suitable) {
      if (runStart < 0)
        runStart = h;
      runScore += score[h];
      runSamples += samples[h];
      continue;
    }
    if (runStart >= 0) {
      int runEnd = h;
      int length = runEnd - runStart;
      int bestLength = best.start < 0 ? 0 : best.end - best.start;
      int confidence = runSamples > 0 ? (runScore * 100) / runSamples : 0;
      if (length > bestLength ||
          (length == bestLength && confidence > best.confidence)) {
        best = {runStart, runEnd, confidence};
      }
      runStart = -1;
      runScore = 0;
      runSamples = 0;
    }
  }
  return best;
}

// Phân tích dữ liệu THỰC TẾ 7 ngày gần nhất để dự báo khung giờ thông gió thích hợp
const char *get7DayVentilationForecast(void) {
  static char s_forecast_buf[64] = "";
  int ventScore[HOURS_PER_DAY] = {0};
  int validDaysWithData[HOURS_PER_DAY] = {0};
  int totalValidRecords = 0;

  // Quét tối đa 7 ngày gần nhất có trong danh sách
  int daysToScan = (s_date_count < 7) ? s_date_count : 7;

  for (int d = 0; d < daysToScan; d++) {
    HourlyLogRecord_t dayRec[HOURS_PER_DAY];
    bool loaded = false;

    if (d == 0) {
      for (int h = 0; h < HOURS_PER_DAY; h++) {
        dayRec[h] = s_today_log[h];
      }
      loaded = true;
    } else {
      loaded = readDailyLogFromSD(s_date_list[d].filename, dayRec);
    }

    if (loaded) {
      for (int h = 0; h < HOURS_PER_DAY; h++) {
        if (dayRec[h].valid) {
          totalValidRecords++;
          validDaysWithData[h]++;

          // Đánh giá 3 điều kiện thông gió tiêu chuẩn trên dữ liệu thực tế
          float Ain = calcAbsHum(dayRec[h].tempIn, dayRec[h].humIn);
          float Aout = calcAbsHum(dayRec[h].tempOut, dayRec[h].humOut);
          float TdOut = calcDewPt(dayRec[h].tempOut, dayRec[h].humOut);

          if (dayRec[h].tempOut >= 10.0f && dayRec[h].tempOut <= 32.0f &&
              Aout < Ain && TdOut < (dayRec[h].tempIn - 1.0f)) {
            ventScore[h]++;
          }
        }
      }
    }
  }

  // Nếu chưa có đủ dữ liệu thực tế (dưới 6 bản ghi thực)
  if (totalValidRecords < 6) {
    snprintf(s_forecast_buf, sizeof(s_forecast_buf),
             "Dang thu thap log SD...\n(Can chay them de du bao)");
    return s_forecast_buf;
  }

  // Tìm khung giờ sáng (04:00 - 11:00) và tối (18:00 - 23:00) có tỷ lệ đạt chuẩn >= 50%
  ForecastWindow morning =
      findBestWindow(ventScore, validDaysWithData, 4, 11);
  ForecastWindow evening =
      findBestWindow(ventScore, validDaysWithData, 18, 23);

  if (morning.start != -1 && evening.start != -1) {
    snprintf(s_forecast_buf, sizeof(s_forecast_buf),
             "Mai sang: %02d-%02dh (%d%%)\nToi: %02d-%02dh (%d%%)",
             morning.start, morning.end, morning.confidence, evening.start,
             evening.end, evening.confidence);
  } else if (morning.start != -1) {
    snprintf(s_forecast_buf, sizeof(s_forecast_buf),
             "Mai sang: %02d-%02dh (%d%%)\nToi: It thuan loi", morning.start,
             morning.end, morning.confidence);
  } else if (evening.start != -1) {
    snprintf(s_forecast_buf, sizeof(s_forecast_buf),
             "Mai sang: It thuan loi\nToi: %02d-%02dh (%d%%)", evening.start,
             evening.end, evening.confidence);
  } else {
    snprintf(s_forecast_buf, sizeof(s_forecast_buf),
             "Do am ngoai troi cao\nKhuyen nghi dung may hut am");
  }

  return s_forecast_buf;
}

// -----------------------------------------------------------------------------
// Quản lý cấu hình Flash NVS
// -----------------------------------------------------------------------------
static Preferences s_prefs;

void loadSettingsFromNVS(void) {
  s_prefs.begin("wh_settings", false);
  sys_data.tmax_limit = s_prefs.getFloat("tmax", 38.0f);
  sys_data.dtdt_limit = s_prefs.getFloat("dtdt", 5.0f);
  sys_data.smoke_sensitivity = s_prefs.getInt("smoke", 250);
  s_prefs.end();

  Serial.printf("[NVS] Đã nạp cài đặt từ Flash: Tmax=%.1f°C | dT/dt=%.1f°C/p | "
                "Khói=%d PPM\n",
                sys_data.tmax_limit, sys_data.dtdt_limit,
                sys_data.smoke_sensitivity);
}

void saveSettingsToNVS(void) {
  s_prefs.begin("wh_settings", false);
  s_prefs.putFloat("tmax", sys_data.tmax_limit);
  s_prefs.putFloat("dtdt", sys_data.dtdt_limit);
  s_prefs.putInt("smoke", sys_data.smoke_sensitivity);
  s_prefs.end();

  Serial.printf("[NVS] >>> ĐÃ LƯU THÀNH CÔNG VÀO FLASH NVS: Tmax=%.1f°C | "
                "dT/dt=%.1f°C/p | Khói=%d PPM <<<\n",
                sys_data.tmax_limit, sys_data.dtdt_limit,
                sys_data.smoke_sensitivity);
}
