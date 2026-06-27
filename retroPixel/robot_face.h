#ifndef ROBOT_FACE_H
#define ROBOT_FACE_H

#include <Arduino.h>
#include "sprites.h"

enum class Expression { NEUTRAL, HAPPY, SLEEPY, SURPRISED };

// Tek goz, sevimli robot yuzu. NEUTRAL ifadedeyken otomatik araliklarla
// goz kirpar; setExpression() ile HAPPY/SLEEPY/SURPRISED gibi sabit bir
// ifadeye gecebilirsin (ileride gyro/touch sensorleri de buradan tetikleyecek).
class RobotFace {
  public:
    void wake();                       // ekrani ac, NEUTRAL ifadeyle basla
    void update();                     // ana loop'tan HER turn cagir (otomatik goz kirpma icin)
    void setExpression(Expression e);  // sabit bir ifadeye gec
    void forceBlink();                 // hemen bir kere goz kirpsin (kisa, bloklayici ~150ms)

  private:
    Expression _expression = Expression::NEUTRAL;
    unsigned long _nextBlinkAt = 0;

    void _scheduleNextBlink();
    void _drawCurrentExpression();
    void _drawTwoEyes(const Sprite& spr);
};

extern RobotFace robotFace;

#endif // ROBOT_FACE_H
