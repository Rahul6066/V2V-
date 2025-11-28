#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  
  // Ensure Wi-Fi mode is set to STA before getting MAC
  WiFi.mode(WIFI_MODE_STA);
  delay(1000);  // small delay to allow hardware init
  
  Serial.println("==== ESP32 MAC Address Info ====");
  Serial.print("STA MAC: ");
  Serial.println(WiFi.macAddress());

  Serial.print("AP MAC : ");
  Serial.println(WiFi.softAPmacAddress());
}

void loop() {}
