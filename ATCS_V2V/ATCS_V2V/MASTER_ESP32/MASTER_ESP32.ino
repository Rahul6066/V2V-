// #include <esp_now.h>
// #include <WiFi.h>
// #include <Wire.h>
// #include <LiquidCrystal_I2C.h>

// LiquidCrystal_I2C lcd(0x27, 16, 2);

// typedef struct {
//   int vehicleID;
//   float distance;
//   int flameStatus;
// } VehicleData;

// VehicleData vehicleData;
// VehicleData vehicleStatus[5]; // index 1–4 for 4 vehicles

// // ✅ Updated callback signature
// void onDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
//   memcpy(&vehicleData, incomingData, sizeof(vehicleData));

//   int id = vehicleData.vehicleID;
//   if (id >= 1 && id <= 4) {
//     vehicleStatus[id] = vehicleData;
//     Serial.printf("Received from Vehicle %d | Distance: %.2f | Flame: %d\n",
//                   id, vehicleData.distance, vehicleData.flameStatus);
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   WiFi.mode(WIFI_STA);
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("ESP-NOW Init Failed");
//     return;
//   }
//   esp_now_register_recv_cb(onDataRecv);

//   lcd.init();
//   lcd.backlight();
//   lcd.setCursor(0, 0);
//   lcd.print("MASTER READY");
// }

// void loop() {
//   static int currentVehicle = 1;

//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("Vehicle: ");
//   lcd.print(currentVehicle);

//   lcd.setCursor(0, 1);
//   lcd.print("Dist:");
//   lcd.print(vehicleStatus[currentVehicle].distance, 0);
//   lcd.print("cm ");

//   if (currentVehicle == 4) {
//     lcd.print(vehicleStatus[4].flameStatus == 1 ? "🔥" : "OK");
//   } else {
//     lcd.print("OK");
//   }

//   delay(2000); // show each vehicle for 2 sec
//   currentVehicle++;
//   if (currentVehicle > 4) currentVehicle = 1;
// }

// --------------------------------------------------------------------------------------------------------------------------

// #include <esp_now.h>
// #include <WiFi.h>
// #include <Wire.h>
// #include <LiquidCrystal_I2C.h>

// LiquidCrystal_I2C lcd(0x27, 16, 2);

// // ====================== Structure for Incoming Data ======================
// typedef struct {
//   int vehicleID;       // 1,2,3 = normal vehicles, 4 = ambulance
//   float distance;      // ultrasonic distance in cm
//   int flameStatus;     // flame sensor status (1 = detected, 0 = no flame)
// } VehicleData;

// VehicleData incomingData;

// // ====================== Function Prototypes ======================
// void onDataRecv(const esp_now_recv_info *info, const uint8_t *data, int len);

// // ====================== Setup ======================
// void setup() {
//   Serial.begin(115200);

//   WiFi.mode(WIFI_STA);
//   Serial.println("==== ESP32 MASTER ====");
//   Serial.print("Master MAC: ");
//   Serial.println(WiFi.macAddress());

//   // Initialize ESP-NOW
//   if (esp_now_init() != ESP_OK) {
//     Serial.println("❌ ESP-NOW Init Failed!");
//     return;
//   }

//   // Register receive callback
//   esp_now_register_recv_cb(onDataRecv);

//   // LCD Initialization
//   lcd.init();
//   lcd.backlight();
//   lcd.clear();
//   lcd.setCursor(0, 0);
//   lcd.print("MASTER READY");
//   delay(2000);
//   lcd.clear();
// }

// // ====================== Callback on Receive ======================
// void onDataRecv(const esp_now_recv_info *info, const uint8_t *data, int len) {
//   memcpy(&incomingData, data, sizeof(incomingData));

//   Serial.println("----------------------------");
//   Serial.print("Vehicle ID: ");
//   Serial.println(incomingData.vehicleID);
//   Serial.print("Distance: ");
//   Serial.println(incomingData.distance);
//   Serial.print("Flame: ");
//   Serial.println(incomingData.flameStatus);
//   Serial.println("----------------------------");

//   lcd.clear();

//   // ✅ Ambulance has top priority
//   if (incomingData.vehicleID == 4) {
//     lcd.setCursor(0, 0);
//     lcd.print("Ambulance Detected");
//     lcd.setCursor(0, 1);
//     lcd.print("Giving Preference");
//     delay(2000);

//     // Optionally show sensor data
//     lcd.clear();
//     lcd.setCursor(0, 0);
//     lcd.print("Dist:");
//     lcd.print(incomingData.distance);
//     lcd.print("cm");
//     lcd.setCursor(0, 1);
//     lcd.print("Flame:");
//     lcd.print(incomingData.flameStatus == 1 ? "YES" : "NO");
//   } 
//   else {
//     lcd.setCursor(0, 0);
//     lcd.print("Vehicle ");
//     lcd.print(incomingData.vehicleID);
//     lcd.setCursor(0, 1);
//     lcd.print("Dist:");
//     lcd.print(incomingData.distance);
//     lcd.print("cm");
//   }
// }

// // ====================== Loop ======================
// void loop() {
//   // Master only receives data
// }

// --------------------------------------------------------------------------------------------------------------------------

#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ====================== Structure for Incoming Data ======================
typedef struct {
  int vehicleID;       // 1,2,3 = normal vehicles, 4 = ambulance
  float distance;      // ultrasonic distance in cm
  int flameStatus;     // flame sensor status (1 = detected, 0 = no flame)
} VehicleData;

VehicleData incomingData;

// ====================== Function Prototypes ======================
void onDataRecv(const esp_now_recv_info *info, const uint8_t *data, int len);
void updateTrafficLights();
void setTrafficLights(bool red, bool yellow, bool green);

// ====================== Traffic Light Pins ======================
#define RED_PIN 25
#define YELLOW_PIN 26
#define GREEN_PIN 27

// ====================== Variables ======================
bool ambulanceDetected = false;
int activeVehicleCount = 0;
unsigned long lastTrafficUpdate = 0;

// ====================== Setup ======================
void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  Serial.println("==== ESP32 MASTER ====");
  Serial.print("Master MAC: ");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ ESP-NOW Init Failed!");
    return;
  }

  // Register receive callback
  esp_now_register_recv_cb(onDataRecv);

  // LCD Initialization
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("MASTER READY");
  delay(2000);
  lcd.clear();

  // Traffic Light Setup
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);

  // Default to RED
  setTrafficLights(true, false, false);
}

// ====================== Callback on Receive ======================
void onDataRecv(const esp_now_recv_info *info, const uint8_t *data, int len) {
  memcpy(&incomingData, data, sizeof(incomingData));

  Serial.println("----------------------------");
  Serial.print("Vehicle ID: ");
  Serial.println(incomingData.vehicleID);
  Serial.print("Distance: ");
  Serial.println(incomingData.distance);
  Serial.print("Flame: ");
  Serial.println(incomingData.flameStatus);
  Serial.println("----------------------------");

  lcd.clear();

  // ✅ Ambulance Detection
  if (incomingData.vehicleID == 4) {
    ambulanceDetected = true;
    lcd.setCursor(0, 0);
    lcd.print("Ambulance Detected");
    lcd.setCursor(0, 1);
    lcd.print("Priority: GREEN");
  } 
  else {
    // For other vehicles, count active ones (distance < threshold)
    if (incomingData.distance < 100) activeVehicleCount++;
    lcd.setCursor(0, 0);
    lcd.print("Vehicle ");
    lcd.print(incomingData.vehicleID);
    lcd.setCursor(0, 1); 
    lcd.print("Dist:");
    lcd.print(incomingData.distance);
    lcd.print("cm");
  }

  // Update traffic light each time new data received
  updateTrafficLights();
}

// ====================== Update Traffic Light Logic ======================
void updateTrafficLights() {
  if (ambulanceDetected) {
    Serial.println("🚑 Ambulance detected → Always GREEN");
    setTrafficLights(false, false, true);
    return;
  }

  if (activeVehicleCount == 0) {
    Serial.println("🚗 No vehicle detected → Stay RED");
    setTrafficLights(true, false, false);
    return;
  }

  int redDelay = 0;

  if (activeVehicleCount == 1) {
    Serial.println("🚙 1 vehicle active → Remain RED");
    setTrafficLights(true, false, false);
    return;
  }
  else if (activeVehicleCount == 2) {
    redDelay = 10000;  // 10 seconds
    Serial.println("🚕🚗 2 vehicles active → RED 10s → YELLOW → GREEN");
  }
  else if (activeVehicleCount >= 3) {
    redDelay = 5000;   // 5 seconds
    Serial.println("🚘🚖🚙 3+ vehicles active → RED 5s → YELLOW → GREEN");
  }

  // ====== Sequence Control ======
  setTrafficLights(true, false, false);   // Red
  delay(redDelay);

  setTrafficLights(false, true, false);   // Yellow
  delay(2000);

  setTrafficLights(false, false, true);   // Green
  delay(2000);

  // Reset count after cycle
  activeVehicleCount = 0;
}

// ====================== Helper Function ======================
void setTrafficLights(bool red, bool yellow, bool green) {
  digitalWrite(RED_PIN, red);
  digitalWrite(YELLOW_PIN, yellow);
  digitalWrite(GREEN_PIN, green);

  Serial.print("Traffic Light → R:");
  Serial.print(red);
  Serial.print(" Y:");
  Serial.print(yellow);
  Serial.print(" G:");
  Serial.println(green);
}

// ====================== Loop ======================
void loop() {
  // Master only receives data
}
