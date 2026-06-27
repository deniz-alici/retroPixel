#include "robot_face.h"
#include "display_driver.h"
#include "sprites.h"
#include "config.h"

RobotFace robotFace;

void RobotFace::wake() {
  _expression = Expression::NEUTRAL;
  _drawCurrentExpression();
  _scheduleNextBlink();
}

void RobotFace::update() {
  // Sadece NEUTRAL (sakin/bekleme) ifadesindeyken otomatik goz kirpiyoruz;
  // HAPPY/SLEEPY/SURPRISED gibi belirgin ifadeler degisene kadar sabit kalir.
  if (_expression == Expression::NEUTRAL && millis() >= _nextBlinkAt) {
    forceBlink();
  }
}

void RobotFace::setExpression(Expression e) {
  _expression = e;
  _drawCurrentExpression();
  if (e == Expression::NEUTRAL) {
    _scheduleNextBlink();
  }
}

void RobotFace::forceBlink() {
  _drawTwoEyes(EYE_CLOSED);
  delay(BLINK_DURATION_MS); // bilerek kisa ve basit tutuldu; cok kisa oldugu icin WiFi/Telegram'i bloklamiyor
  _drawCurrentExpression();
  _scheduleNextBlink();
}

void RobotFace::_scheduleNextBlink() {
  uint16_t range = BLINK_MAX_INTERVAL_MS - BLINK_MIN_INTERVAL_MS;
  _nextBlinkAt = millis() + BLINK_MIN_INTERVAL_MS + random(range);
}

void RobotFace::_drawTwoEyes(const Sprite& spr) {
  display.clear();
  int16_t spriteScaledW = spr.w * EYE_SCALE;
  int16_t spriteScaledH = spr.h * EYE_SCALE;
  int16_t gap = 20; // iki goz arasi bosluk
  int16_t totalW = (spriteScaledW * 2) + gap;
  int16_t startX = (SCREEN_WIDTH - totalW) / 2;
  int16_t y = (SCREEN_HEIGHT - spriteScaledH) / 2;

  display.drawSprite(spr, startX, y, EYE_SCALE);
  display.drawSprite(spr, startX + spriteScaledW + gap, y, EYE_SCALE);
}

void RobotFace::_drawCurrentExpression() {
  switch (_expression) {
    case Expression::HAPPY:     _drawTwoEyes(EYE_HAPPY); break;
    case Expression::SLEEPY:    _drawTwoEyes(EYE_SLEEPY); break;
    case Expression::SURPRISED: _drawTwoEyes(EYE_SURPRISED); break;
    default:                    _drawTwoEyes(EYE_OPEN); break;
  }
}
