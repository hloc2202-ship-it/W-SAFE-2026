#include <Arduino.h>
#include <LoRa.h>
#include <SPI.h>

// Arduino Nano: SPI co dinh MOSI=11, MISO=12, SCK=13.
static const uint8_t LORA_CS_PIN = 10;
static const uint8_t LORA_RST_PIN = 9;
static const uint8_t LORA_DIO0_PIN = 2;
static const uint8_t BUZZER_PIN = 4;
static const uint8_t LED_ALARM_PIN = 5;
static const uint8_t ACK_BUTTON_PIN = 3;

static const long LORA_FREQUENCY = 433920000L;
static const uint8_t LORA_SYNC_WORD = 0xF3;
static bool alarmLatched = false;
static uint32_t receivedPacketCount = 0;
static unsigned long lastReceiverHeartbeat = 0;

static void setAlarm(bool active) {
  alarmLatched = active;
  digitalWrite(BUZZER_PIN, active ? HIGH : LOW);
  digitalWrite(LED_ALARM_PIN, active ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_ALARM_PIN, OUTPUT);
  pinMode(ACK_BUTTON_PIN, INPUT_PULLUP);
  setAlarm(false);

  LoRa.setPins(LORA_CS_PIN, LORA_RST_PIN, LORA_DIO0_PIN);
  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println(F("[LORA_RX] Khong khoi tao duoc SX1278"));
    while (true) {
      digitalWrite(LED_ALARM_PIN, !digitalRead(LED_ALARM_PIN));
      delay(250);
    }
  }

  LoRa.setSyncWord(LORA_SYNC_WORD);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setSpreadingFactor(10);
  LoRa.setCodingRate4(8);
  LoRa.enableCrc();
  LoRa.receive();
  Serial.println(F("[LORA_RX] San sang: 433.92MHz, SF10, BW125kHz, CR4/8, CRC, RX lien tuc"));
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize > 0) {
    char packet[12];
    size_t length = 0;
    while (LoRa.available() && length < sizeof(packet) - 1) {
      packet[length++] = (char)LoRa.read();
    }
    while (LoRa.available()) {
      LoRa.read();
    }
    packet[length] = '\0';

    receivedPacketCount++;
    Serial.print(F("[LORA_RX] Goi #"));
    Serial.print(receivedPacketCount);
    Serial.print(F(": \""));
    Serial.print(packet);
    Serial.print(F("\", RSSI="));
    Serial.print(LoRa.packetRssi());
    Serial.print(F(" dBm, SNR="));
    Serial.print(LoRa.packetSnr(), 1);
    Serial.println(F(" dB"));

    if (strcmp(packet, "FIRE") == 0) {
      setAlarm(true);
      Serial.println(F("[LORA_RX] NHAN FIRE -> BAT COI"));
    } else {
      Serial.println(F("[LORA_RX] Bo qua goi khong dung lenh FIRE"));
    }

    // parsePacket() dua radio ve standby khi co goi; vao lai RX lien tuc ngay.
    LoRa.receive();
  }

  // Nhan nut noi GPIO3 xuong GND de xac nhan va tat coi.
  static bool previousButton = HIGH;
  bool button = digitalRead(ACK_BUTTON_PIN);
  if (previousButton == HIGH && button == LOW && alarmLatched) {
    setAlarm(false);
    Serial.println(F("[LORA_RX] Da xac nhan, tat coi"));
  }
  previousButton = button;

  // Heartbeat vua chung minh Nano khong treo, vua phuc hoi RX neu module bi
  // nhieu lam roi khoi che do nhan. Khong anh huong den trang thai coi da chot.
  unsigned long now = millis();
  if ((unsigned long)(now - lastReceiverHeartbeat) >= 5000UL) {
    lastReceiverHeartbeat = now;
    LoRa.receive();
    Serial.print(F("[LORA_RX] Dang cho FIRE, tong goi="));
    Serial.println(receivedPacketCount);
  }
  delay(10);
}
