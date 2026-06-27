#include "ble_manager.h"
#include "config.h"

#if ENABLE_BLUETOOTH
  #include <BLEDevice.h>
  #include <BLEServer.h>
  #include <BLEUtils.h>
#endif

BleManager bleManager;

void BleManager::begin() {
#if ENABLE_BLUETOOTH
  BLEDevice::init("PixelHeart-ESP32");
  BLEDevice::createServer(); // su an sadece radyoyu/cekirdegi hazirliyor
  BLEAdvertising* advertising = BLEDevice::getAdvertising();
  advertising->start();
  Serial.println("BLE yayini basladi: 'PixelHeart-ESP32' adiyla taranabilir (orn. nRF Connect uygulamasi).");
#else
  Serial.println("Bluetooth devre disi (config.h -> ENABLE_BLUETOOTH).");
#endif
}

void BleManager::update() {
  // Su an icin pasif: ileride bir characteristic uzerinden komut
  // okumak istersen (orn. telefon uygulamasindan dogrudan BLE ile)
  // burasi devreye girecek.
}
