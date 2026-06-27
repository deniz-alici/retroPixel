#include "display_driver.h"
#include "config.h"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// PALETTE_RGB: PALETTE dizisini doldurmak icin kullanilan RGB tablosu.
// tools/png_to_sprite.py icindeki listeyle BIREBIR AYNI SIRADA tutulmali,
// yoksa kendi cizdigin PNG'lerin renkleri ekranda kaymis cikar.
static const uint8_t PALETTE_RGB[PALETTE_SIZE][3] = {
  {  0,   0,   0},  // 0 - kullanilmiyor (her zaman seffaf kabul edilir)
  {139,   0,   0},  // 1 - koyu kirmizi
  {220,  20,  60},  // 2 - kirmizi (kalp govdesi)
  {255, 182, 193},  // 3 - acik pembe (kalp "atis" parlamasi)
  {255, 255, 255},  // 4 - beyaz
  { 30,  30,  30},  // 5 - koyu gri/siyah (goz bebegi)
  {100, 200, 255},  // 6 - acik mavi (robot goz halkasi)
  {255, 215,   0},  // 7 - sari/altin (surpriz ifadesi)
};

// NOT: Bu kurucu ESP32'de VARSAYILAN donanimsal SPI (VSPI: SCK18/MISO19/MOSI23)
// pinlerini kullanir. Ekranini farkli SPI pinleriyle kabloladiysan begin()
// icinde tft.begin() oncesi SPI.begin(SCK, MISO, MOSI, CS) cagirman gerekir.
Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
DisplayDriver display;

void DisplayDriver::begin() {
  tft.begin();
  tft.setRotation(SCREEN_ROTATION);
  _fillPalette();
  clear();

  if (TFT_LED >= 0) {
    pinMode(TFT_LED, OUTPUT);
    setBrightness(100);
  }
}

void DisplayDriver::_fillPalette() {
  for (uint8_t i = 0; i < PALETTE_SIZE; i++) {
    PALETTE[i] = tft.color565(PALETTE_RGB[i][0], PALETTE_RGB[i][1], PALETTE_RGB[i][2]);
  }
}

void DisplayDriver::clear(uint16_t color) {
  tft.fillScreen(color);
}

void DisplayDriver::drawSprite(const Sprite& spr, int16_t originX, int16_t originY, uint8_t scale) {
  for (uint8_t y = 0; y < spr.h; y++) {
    for (uint8_t x = 0; x < spr.w; x++) {
      uint8_t idx = pgm_read_byte(&spr.pixels[y * spr.w + x]);
      if (idx == 0) continue; // 0 = seffaf piksel, hic cizme
      tft.fillRect(originX + x * scale, originY + y * scale, scale, scale, PALETTE[idx]);
    }
  }
}

void DisplayDriver::drawSpriteCentered(const Sprite& spr, uint8_t scale) {
  int16_t totalW = spr.w * scale;
  int16_t totalH = spr.h * scale;
  int16_t x = (SCREEN_WIDTH - totalW) / 2;
  int16_t y = (SCREEN_HEIGHT - totalH) / 2;
  drawSprite(spr, x, y, scale);
}

void DisplayDriver::drawGifFrameCentered(const uint8_t* frameData, const uint16_t* palette, uint16_t w, uint16_t h) {
  int16_t startX = (SCREEN_WIDTH - w) / 2;
  int16_t startY = (SCREEN_HEIGHT - h) / 2;
  
  tft.startWrite();
  for (uint16_t y = 0; y < h; y++) {
    for (uint16_t x = 0; x < w; x++) {
      uint8_t idx = pgm_read_byte(&frameData[y * w + x]);
      uint16_t color = pgm_read_word(&palette[idx]);
      tft.writePixel(startX + x, startY + y, color);
    }
  }
  tft.endWrite();
}

void DisplayDriver::setBrightness(uint8_t percent) {
  if (TFT_LED < 0) return;
  if (percent > 100) percent = 100;
  uint8_t duty = map(percent, 0, 100, 0, 255);
  // NOT: ESP32 Arduino core 3.x'te analogWrite davranisi degisti.
  // Eski core (2.x) ile bu dogrudan calisir; core 3.x kullaniyorsan
  // ledcAttach/ledcWrite API'sine gecmen gerekebilir. Isik sensoru
  // fazinda (Faz 2) bu fonksiyonu zaten revize edecegiz.
  analogWrite(TFT_LED, duty);
}
