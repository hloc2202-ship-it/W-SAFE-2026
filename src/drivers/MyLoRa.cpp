#include "MyLoRa.h"
#include "display_config.h"
#include <LoRa.h>
#include <SPI.h>

extern SemaphoreHandle_t xSPIMutex;

static LoRa_Status s_lora_status = {false, false, 0, 0};

static bool lockLoRaSPI(TickType_t timeout = pdMS_TO_TICKS(300)) {
    if (xSPIMutex != NULL) {
        if (xSemaphoreTake(xSPIMutex, timeout) == pdTRUE) {
            digitalWrite(TFT_CS_PIN, HIGH);
            digitalWrite(SD_CS_PIN, HIGH);
            return true;
        }
        return false;
    }
    digitalWrite(TFT_CS_PIN, HIGH);
    digitalWrite(SD_CS_PIN, HIGH);
    return true;
}

static void unlockLoRaSPI() {
    digitalWrite(LORA_CS_PIN, HIGH);
    digitalWrite(TFT_CS_PIN, HIGH);
    digitalWrite(SD_CS_PIN, HIGH);
    if (xSPIMutex != NULL) {
        xSemaphoreGive(xSPIMutex);
    }
}

bool initLoRa() {
    Serial.printf("[LORA] Khởi tạo LoRa SX1278 (CS=%d, RST=%d, DIO0=%d, Freq=433MHz)...\n",
                  LORA_CS_PIN, LORA_RST_PIN, LORA_DIO0_PIN);

    pinMode(LORA_CS_PIN, OUTPUT);
    digitalWrite(LORA_CS_PIN, HIGH);

    if (!lockLoRaSPI(pdMS_TO_TICKS(1000))) {
        Serial.println("[LORA] Lỗi: Không thể khóa bus SPI để khởi tạo LoRa!");
        s_lora_status.ready = false;
        return false;
    }

    LoRa.setPins(LORA_CS_PIN, LORA_RST_PIN, LORA_DIO0_PIN);
    LoRa.setSPI(SPI);

    if (!LoRa.begin(LORA_FREQUENCY)) {
        Serial.println("[LORA] Lỗi: Không tìm thấy chip SX1278 trên bus SPI! (Kiểm tra chân CS=GPIO 17, nguồn 3.3V)");
        s_lora_status.ready = false;
        unlockLoRaSPI();
        return false;
    }

    LoRa.setSyncWord(LORA_SYNC_WORD);
    LoRa.setTxPower(LORA_TX_POWER_DBM);
    // Library 0.8.0 calculates the LDO flag inside setSpreadingFactor(). Its
    // cached bandwidth starts at zero on this ESP32 core, so bandwidth must be
    // configured first or the library divides by zero during boot.
    LoRa.setSignalBandwidth(125E3);
    LoRa.setSpreadingFactor(10); // SF10 cho độ nhạy cao và khoảng cách xa
    LoRa.setCodingRate4(8);
    LoRa.enableCrc();

    s_lora_status.ready = true;
    s_lora_status.lastTxSuccess = false;
    s_lora_status.packetCount = 0;

    unlockLoRaSPI();
    Serial.println("[LORA] >>> MODULE LORA SX1278 433MHz ĐÃ KHỞI TẠO THÀNH CÔNG! <<<");
    return true;
}

bool isLoRaReady() {
    return s_lora_status.ready;
}

LoRa_Status getLoRaStatus() {
    return s_lora_status;
}

bool sendLoRaFireTrigger() {
    if (!s_lora_status.ready) return false;
    if (!lockLoRaSPI(pdMS_TO_TICKS(300))) return false;

    // Mot so module SX1278 khong tu thoat MODE_TX sau lan phat bat dong bo.
    // Sau 2 giay goi truoc chac chan da het airtime, dua radio ve standby de
    // lan canh bao ke tiep khong bi beginPacket() tu choi vo han.
    LoRa.idle();
    if (LoRa.beginPacket() == 0) {
        Serial.println("[LORA_TX] Radio dang ban, chua gui lai FIRE");
        unlockLoRaSPI();
        return false;
    }
    LoRa.print("FIRE");
    // Phat khong dong bo de Task_System khong bi ket trong luc radio dang TX.
    // SX1278 tu phat het FIFO sau khi bus SPI duoc tra cho man hinh/SD.
    int res = LoRa.endPacket(true);
    unlockLoRaSPI();

    s_lora_status.lastTxSuccess = (res == 1);
    if (res == 1) {
        s_lora_status.packetCount++;
        s_lora_status.lastTxTime = millis();
        Serial.println("[LORA_TX] Da gui lenh FIRE sang phong bao ve");
        return true;
    }
    Serial.println("[LORA_TX] Gui lenh FIRE that bai");
    return false;
}

bool sendLoRaFireAlarm(float tempIn, float humIn, bool hasSmoke, bool isOverheat, bool isSirenActive) {
    if (!s_lora_status.ready) return false;

    if (!lockLoRaSPI(pdMS_TO_TICKS(100))) return false;

    // Gói tin khẩn cấp: ALARM:temp,hum,smoke,overheat,siren
    char packet[64];
    snprintf(packet, sizeof(packet), "ALARM:%.1f,%.0f,%d,%d,%d",
             tempIn, humIn, hasSmoke ? 1 : 0, isOverheat ? 1 : 0, isSirenActive ? 1 : 0);

    if (LoRa.beginPacket() == 0) {
        unlockLoRaSPI();
        return false;
    }
    LoRa.print(packet);
    // Chế độ Bất đồng bộ (Async = true): Nạp FIFO qua SPI trong < 0.2ms rồi giải phóng ngay bus SPI cho Màn hình
    int res = LoRa.endPacket(true);

    unlockLoRaSPI();

    if (res == 1) {
        s_lora_status.lastTxSuccess = true;
        s_lora_status.packetCount++;
        s_lora_status.lastTxTime = millis();
        Serial.printf("[LORA_TX] [CẢNH BÁO KHẨN CẤP - ASYNC] Đã phát gói: %s\n", packet);
        return true;
    } else {
        s_lora_status.lastTxSuccess = false;
        return false;
    }
}

bool sendLoRaHeartbeat(float tempIn, float humIn, float tempOut, float humOut, bool hasSmoke, int batteryPercent) {
    if (!s_lora_status.ready) return false;

    if (!lockLoRaSPI(pdMS_TO_TICKS(100))) return false;

    // Gói tin định kỳ: DATA:tempIn,humIn,tempOut,humOut,smoke,battery
    char packet[64];
    snprintf(packet, sizeof(packet), "DATA:%.1f,%.0f,%.1f,%.0f,%d,%d",
             tempIn, humIn, tempOut, humOut, hasSmoke ? 1 : 0, batteryPercent);

    if (LoRa.beginPacket() == 0) {
        unlockLoRaSPI();
        return false;
    }
    LoRa.print(packet);
    // Chế độ Bất đồng bộ (Async = true): Nạp FIFO qua SPI trong < 0.2ms rồi giải phóng ngay bus SPI cho Màn hình
    int res = LoRa.endPacket(true);

    unlockLoRaSPI();

    if (res == 1) {
        s_lora_status.lastTxSuccess = true;
        s_lora_status.packetCount++;
        s_lora_status.lastTxTime = millis();
        Serial.printf("[LORA_TX] [NHỊP TIM - ASYNC] Đã phát gói sang Phòng Bảo Vệ: %s\n", packet);
        return true;
    } else {
        s_lora_status.lastTxSuccess = false;
        return false;
    }
}
