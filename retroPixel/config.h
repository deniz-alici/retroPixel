/*
 * config.h
 * --------------------------------------------------------
 * PixelHeart projesinin TÜM pin, ölçek ve zamanlama ayarları
 * burada toplanır. Donanımını değiştirirsen (farklı GPIO,
 * farklı ekran boyu vb.) sadece bu dosyayı güncellemen yeter.
 * --------------------------------------------------------
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ============================ GENEL ============================
#define FIRMWARE_NAME      "PixelHeart"
#define FIRMWARE_VERSION   "0.2.0-modular"

// Alt sistemleri ac/kapa. Henuz baglamadigin / test etmek
// istemedigin bir seyi 0 yapabilirsin (radyo kapanir, pil tasarrufu).
#define ENABLE_WIFI         1
#define ENABLE_BLUETOOTH    0
#define ENABLE_TELEGRAM     1   // ENABLE_WIFI = 1 olmali, yoksa calismaz

// ======================= EKRAN (ILI9341) ========================
// NOT: Bunlar YAYGIN bir ESP32 + ILI9341 baglantisina gore varsayilan
// (donanim hizli SPI / VSPI: SCK=18, MISO=19, MOSI=23). Su an calisan
// kendi kablolamanin CS/DC/RST pinleri farkliysa asagidakileri guncelle.
#define TFT_CS    5
#define TFT_DC    2
#define TFT_RST   4
#define TFT_LED   -1   // arka isik ayri bir GPIO'dan kontrol ediliyorsa numarasini yaz, yoksa -1

#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   240
#define SCREEN_ROTATION 1   // 0-3 arasi dene; ekranin nasil monte edildigine gore degisir

// Pixel-art sprite'lar bu katsayiyla buyutulerek ciziliyor (chunky retro gorunum).
#define EYE_SCALE    16   // 8x8 goz sprite'i  -> 128x128 px ekranda
#define HEART_SCALE  10   // 14x12 kalp sprite'i -> 140x120 px ekranda

// ============================ ZAMANLAMA (ms) ======================
#define BLINK_MIN_INTERVAL_MS  2500
#define BLINK_MAX_INTERVAL_MS  6000
#define BLINK_DURATION_MS      150

#define WIFI_RETRY_MS          5000
#define TELEGRAM_POLL_MS       2000

// ===================== WIFI / TELEGRAM SIRLARI ====================
// secrets.h.example dosyasini "secrets.h" olarak kopyala ve doldur.
// secrets.h GIT'E GITMEZ (.gitignore icinde) — sifrelerin guvende.
#include "secrets.h"

#endif // CONFIG_H
