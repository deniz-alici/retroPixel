#ifndef DISPLAY_DRIVER_H
#define DISPLAY_DRIVER_H

#include <Arduino.h>
#include "sprites.h"

class DisplayDriver {
  public:
    void begin();
    void clear(uint16_t color = 0x0000);
    void drawSprite(const Sprite& spr, int16_t originX, int16_t originY, uint8_t scale);
    void drawSpriteCentered(const Sprite& spr, uint8_t scale);
    void drawGifFrameCentered(const uint8_t* frameData, const uint16_t* palette, uint16_t w, uint16_t h);
    void setBrightness(uint8_t percent); // 0-100, TFT_LED tanimliysa calisir (isik sensoru fazi icin hazir)

  private:
    void _fillPalette();
};

extern DisplayDriver display;

#endif // DISPLAY_DRIVER_H
