#include "wifi_manager.h"
#include "config.h"
#include <WiFi.h>

PixelWifiManager pixelWifi;

void PixelWifiManager::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("WiFi'ye baglaniliyor");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi baglandi, IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi su an baglanamadi, arka planda denemeye devam edilecek.");
  }
}

void PixelWifiManager::update() {
  if (WiFi.status() == WL_CONNECTED) return;
  if (millis() - _lastRetryAt < WIFI_RETRY_MS) return;

  _lastRetryAt = millis();
  Serial.println("WiFi yeniden deneniyor...");
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

bool PixelWifiManager::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}
