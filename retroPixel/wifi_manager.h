#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

// Sinif adi bilerek "WiFiManager" DEGIL "PixelWifiManager" — cok bilinen
// ayni isimli (tzapu) bagimsiz bir kutuphaneyle ileride cakismamasi icin.
class PixelWifiManager {
  public:
    void begin();
    void update();          // baglanti dustuyse otomatik yeniden dener
    bool isConnected() const;
  private:
    unsigned long _lastRetryAt = 0;
};

extern PixelWifiManager pixelWifi;

#endif // WIFI_MANAGER_H
