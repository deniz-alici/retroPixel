#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <Arduino.h>

// Su an icin SADECE "varlik testi": cihaz "PixelHeart-ESP32" adiyla
// BLE yayini yapiyor, telefonundan (orn. nRF Connect) taranabilir.
// Faz 2/3'te gercek bir servis/characteristic eklenip komut alacak.
class BleManager {
  public:
    void begin();
    void update();
};

extern BleManager bleManager;

#endif // BLE_MANAGER_H
