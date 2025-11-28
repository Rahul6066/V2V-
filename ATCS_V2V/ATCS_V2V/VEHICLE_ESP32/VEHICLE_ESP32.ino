#include <esp_now.h>
#include <WiFi.h>

#define TRIG_PIN 5
#define ECHO_PIN 18

typedef struct {
  int vehicleID;
  float distance;
  int flameStatus;
} VehicleData;

VehicleData vehicleData;

uint8_t masterAddress[] = {0xFC, 0xE8, 0xC0, 0xE1, 0xA4, 0x14}; // MASTER MAC - FC:E8:C0:E1:A4:14

void initUltrasonic() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return (duration * 0.034 / 2);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  delay(100);

  initUltrasonic();

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed ❌");
    return;
  }

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, masterAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  peerInfo.ifidx = WIFI_IF_STA;  // ✅ Must be set!

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer ❌");
    return;
  } else {
    Serial.println("Peer added successfully ✅");
  }

  vehicleData.vehicleID = 1 ;   // 🔹 Change to 2 or 3 for other vehicles
  vehicleData.flameStatus = 0;
}

void loop() {
  vehicleData.distance = readDistance();

  esp_err_t result = esp_now_send(masterAddress, (uint8_t *)&vehicleData, sizeof(vehicleData));
  if (result == ESP_OK) {
    Serial.print("Vehicle ");
    Serial.print(vehicleData.vehicleID);
    Serial.println(" -> Sent OK ✅");
  } else {
    Serial.print("Send Error ❌ : ");
    Serial.println(result);
  }

  delay(1000);
}
