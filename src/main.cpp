#include <Arduino.h>
#include <WiFi.h>
#include <FirebaseESP32.h>
#include <time.h>
#include "secrets.h"

// WiFi credentials (Wokwi simulated network)
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

// Firebase credentials (loaded from secrets.h)

FirebaseData firebaseData;
FirebaseAuth auth;
FirebaseConfig config;

// Dummy sensor variables
float totalVolume = 0.0;
unsigned long lastMillis = 0;

void setup() {
  Serial.begin(115200);

  // Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());

  // Sync time via NTP
  configTime(0, 0, "pool.ntp.org");

  // Configure Firebase
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  if (millis() - lastMillis > 5000) { // Send data every 5 seconds
    lastMillis = millis();

    // Generate dummy flow data
    float flowRate = random(10, 50) / 10.0; // Random flow between 1.0 and 5.0 L/min
    totalVolume += (flowRate / 60.0) * 5.0; // Add volume for 5 seconds

    Serial.print("Flow Rate: ");
    Serial.print(flowRate);
    Serial.print(" L/min | Total Volume: ");
    Serial.print(totalVolume);
    Serial.println(" L");

    // Push to Firebase
    String path = "/sensors/waterflow";
    FirebaseJson json;
    
    // Get current time
    time_t now = time(nullptr);
    struct tm timeinfo;
    gmtime_r(&now, &timeinfo);
    char timeString[30];
    strftime(timeString, sizeof(timeString), "%Y-%m-%dT%H:%M:%SZ", &timeinfo);

    json.add("flow_rate", flowRate);
    json.add("total_volume", totalVolume);
    json.add("timestamp", timeString);

    if (Firebase.pushJSON(firebaseData, path, json)) {
      Serial.println("Data pushed successfully");
    } else {
      Serial.println("Failed to push data");
      Serial.println(firebaseData.errorReason());
    }
  }
}