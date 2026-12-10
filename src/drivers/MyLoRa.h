#pragma once
#include <Arduino.h>

// Trạng thái truyền thông LoRa
struct LoRa_Status {
    bool ready;               // Module LoRa khởi tạo thành công
    bool lastTxSuccess;       // Lần phát gần nhất thành công
    uint32_t packetCount;     // Tổng số gói đã phát
    unsigned long lastTxTime; // Thời điểm phát gần nhất (millis)
};

// Khởi tạo module LoRa (SX1278 433MHz)
bool initLoRa();

// Kiểm tra module LoRa đã sẵn sàng hay chưa
bool isLoRaReady();

// Gửi gói tin cảnh báo KHẨN CẤP khi có CHÁY / NHIỆT ĐỘ VƯỢT TMAX / TEST CÒI
bool sendLoRaFireAlarm(float tempIn, float humIn, bool hasSmoke, bool isOverheat, bool isSirenActive);

// Gui dung mot lenh ngan khi chay that xuat hien.
bool sendLoRaFireTrigger();

// Gửi gói tin nhịp tim / thông số môi trường định kỳ sang Phòng Bảo Vệ
bool sendLoRaHeartbeat(float tempIn, float humIn, float tempOut, float humOut, bool hasSmoke, int batteryPercent);

// Lấy trạng thái hiện tại của LoRa
LoRa_Status getLoRaStatus();
