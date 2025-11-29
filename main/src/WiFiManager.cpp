/**
 * @file WiFiManager.cpp
 * @brief Реализация управления WiFi
 */

#include "WiFiManager.h"
#include "Config.h"
#include "Logger.h"

bool connectWiFi() {
  logMsg("WIFI", String("Connecting to WiFi: ") + WIFI_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  uint8_t tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(250);
    Serial.print(".");
    tries++;
  }
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    logMsg("WIFI", String("Connected, IP: ") + WiFi.localIP().toString());
    return true;
  } else {
    logMsg("WIFI", "WiFi connect FAILED");
    return false;
  }
}

bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}

