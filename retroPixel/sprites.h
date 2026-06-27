/*
 * sprites.h
 * --------------------------------------------------------
 * Pixel-art veri katmani: renk paleti + Sprite/Animation
 * yapilari + kalp animasyonu ve goz ifadeleri.
 *
 * Yeni bir sprite/animasyon eklemek istersen sprites.cpp'ye
 * veri ekleyip burada extern ile disari ac, ya da
 * tools/png_to_sprite.py ile uretip ayri bir .h olarak ekle.
 * --------------------------------------------------------
 */

#ifndef SPRITES_H
#define SPRITES_H

#include <Arduino.h>

#define PALETTE_SIZE 8
// display_driver.cpp -> begin() icinde gercek RGB565 degerleriyle doldurulur.
// 0. index HER ZAMAN "seffaf" kabul edilir ve hic cizilmez.
extern uint16_t PALETTE[PALETTE_SIZE];

// ---------------------- SPRITE & ANIMATION ----------------------
struct Sprite {
  uint8_t w;
  uint8_t h;
  const uint8_t* pixels; // PROGMEM dizi, uzunluk = w*h, deger = PALETTE index'i (0 = seffaf)
};

struct Animation {
  const Sprite* frames;
  uint8_t frameCount;
  uint16_t frameDurationMs;
  bool loop;
  uint8_t scale; // ekranda kac kat buyutulerek cizilecek
};

// --------------------------- KALP (HEARTBEAT) ---------------------------
#define HEART_W 14
#define HEART_H 12
extern const Animation ANIM_HEARTBEAT;

// --------------------------- GOZ (ROBOT FACE) ---------------------------
#define EYE_W 8
#define EYE_H 8
extern const Sprite EYE_OPEN;
extern const Sprite EYE_CLOSED;
extern const Sprite EYE_HAPPY;
extern const Sprite EYE_SURPRISED;
extern const Sprite EYE_SLEEPY;

#endif // SPRITES_H
