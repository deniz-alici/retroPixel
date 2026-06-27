/*
 * sprites.cpp
 * --------------------------------------------------------
 * NOT: Asagidaki kalp ve goz cizimleri YER TUTUCU (placeholder) —
 * pipeline'i (sprite -> frame_player -> ekran) calistigini
 * kanitlamak icin elle yazildi. Kendi tasarimini Aseprite/Piskel
 * ile cizip tools/png_to_sprite.py ile buraya benzer bir .h
 * dosyasi olarak otomatik uretebilirsin.
 * --------------------------------------------------------
 */

#include "sprites.h"
#include "config.h"

// display_driver.cpp icindeki PALETTE_RGB tablosuyla BIREBIR AYNI
// SIRADA tutulmali (index'ler eslesmeli). Aynisi tools/png_to_sprite.py
// icinde de var — ucu ayni tutman lazim, yoksa renkler kayar.
uint16_t PALETTE[PALETTE_SIZE]; // display.begin() icinde dolduruluyor

// ============================================================
// KALP (HEARTBEAT) — 14x12, 1 = govde (asagida renge donusturuluyor)
// ============================================================
static const uint8_t HEART_FRAME_0_DATA[HEART_W * HEART_H] PROGMEM = {
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,2,2,0,0,2,2,0,0,0,0,
  0,0,0,2,2,2,2,2,2,2,2,0,0,0,
  0,0,0,2,2,2,2,2,2,2,2,0,0,0,
  0,0,0,2,2,2,2,2,2,2,2,0,0,0,
  0,0,0,0,2,2,2,2,2,2,0,0,0,0,
  0,0,0,0,0,2,2,2,2,0,0,0,0,0,
  0,0,0,0,0,0,2,2,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

// Ayni sekil, "atis" anında parlayan acik pembe (index 3) ile — nabiz/glow efekti
static const uint8_t HEART_FRAME_1_DATA[HEART_W * HEART_H] PROGMEM = {
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,3,3,0,0,3,3,0,0,0,0,
  0,0,0,3,3,3,3,3,3,3,3,0,0,0,
  0,0,0,3,3,3,3,3,3,3,3,0,0,0,
  0,0,0,3,3,3,3,3,3,3,3,0,0,0,
  0,0,0,0,3,3,3,3,3,3,0,0,0,0,
  0,0,0,0,0,3,3,3,3,0,0,0,0,0,
  0,0,0,0,0,0,3,3,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,
};

static const Sprite HEART_FRAMES[2] = {
  { HEART_W, HEART_H, HEART_FRAME_0_DATA },
  { HEART_W, HEART_H, HEART_FRAME_1_DATA },
};

// 450ms frame suresi = ~1.1Hz nabiz, gercekci bir "kalp atisi" hissi verir
const Animation ANIM_HEARTBEAT = { HEART_FRAMES, 2, 450, true, HEART_SCALE };

// ============================================================
// GOZ (ROBOT FACE) — 8x8, tek buyuk goz, "sevimli robot" hissi
// ============================================================
static const uint8_t EYE_OPEN_DATA[EYE_W * EYE_H] PROGMEM = {
  0,0,6,6,6,6,0,0,
  0,6,6,6,6,6,6,0,
  6,6,5,5,5,5,6,6,
  6,6,5,5,5,5,6,6,
  6,6,5,5,5,5,6,6,
  6,6,5,5,5,5,6,6,
  0,6,6,6,6,6,6,0,
  0,0,6,6,6,6,0,0,
};

static const uint8_t EYE_CLOSED_DATA[EYE_W * EYE_H] PROGMEM = {
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,6,6,6,6,6,6,0,
  0,6,6,6,6,6,6,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
};

static const uint8_t EYE_HAPPY_DATA[EYE_W * EYE_H] PROGMEM = {
  0,0,0,0,0,0,0,0,
  6,6,0,0,0,0,6,6,
  0,6,6,0,0,6,6,0,
  0,0,6,6,6,6,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
};

static const uint8_t EYE_SURPRISED_DATA[EYE_W * EYE_H] PROGMEM = {
  0,7,7,7,7,7,7,0,
  7,7,7,7,7,7,7,7,
  7,7,7,5,5,7,7,7,
  7,7,7,5,5,7,7,7,
  7,7,7,5,5,7,7,7,
  7,7,7,5,5,7,7,7,
  7,7,7,7,7,7,7,7,
  0,7,7,7,7,7,7,0,
};

static const uint8_t EYE_SLEEPY_DATA[EYE_W * EYE_H] PROGMEM = {
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,
  6,6,6,6,6,6,6,6,
  0,6,5,5,5,5,6,0,
  0,0,6,6,6,6,0,0,
  0,0,0,0,0,0,0,0,
};

const Sprite EYE_OPEN      = { EYE_W, EYE_H, EYE_OPEN_DATA };
const Sprite EYE_CLOSED    = { EYE_W, EYE_H, EYE_CLOSED_DATA };
const Sprite EYE_HAPPY     = { EYE_W, EYE_H, EYE_HAPPY_DATA };
const Sprite EYE_SURPRISED = { EYE_W, EYE_H, EYE_SURPRISED_DATA };
const Sprite EYE_SLEEPY    = { EYE_W, EYE_H, EYE_SLEEPY_DATA };
