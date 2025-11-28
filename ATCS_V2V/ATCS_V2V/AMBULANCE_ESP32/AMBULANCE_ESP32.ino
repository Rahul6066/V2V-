#include <esp_now.h>
#include <WiFi.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define FLAME_PIN 34

typedef struct {
  int vehicleID;
  float distance;
  int flameStatus;
} VehicleData;

VehicleData vehicleData;

// 🔹 Replace with your Master’s MAC address
uint8_t masterAddress[] = {0xFC, 0xE8, 0xC0, 0xE1, 0xA4, 0x14}; // MASTER MAC - FC:E8:C0:E1:A4:14

void initSensors() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);
}

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms
  return (duration * 0.034 / 2);
}

int readFlame() {
  int val = digitalRead(FLAME_PIN);
  return val == LOW ? 1 : 0; // LOW = Flame detected
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  delay(100); // Give Wi-Fi time to initialize

  initSensors();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, masterAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  peerInfo.ifidx = WIFI_IF_STA;  // ✅ REQUIRED for ESP-IDF v5.x

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer ❌");
    return;
  } else {
    Serial.println("Peer added successfully ✅");
  }

  vehicleData.vehicleID = 4;
}

void loop() {
  vehicleData.distance = readDistance();
  vehicleData.flameStatus = readFlame();

  esp_err_t result = esp_now_send(masterAddress, (uint8_t *)&vehicleData, sizeof(vehicleData));

  if (result == ESP_OK) {
    Serial.println("Data sent successfully ✅");
  } else {
    Serial.print("Send Error ❌ : ");
    Serial.println(result);
  }

  delay(1000);
}
