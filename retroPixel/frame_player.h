#ifndef FRAME_PLAYER_H
#define FRAME_PLAYER_H

#include <Arduino.h>
#include "sprites.h"

// Herhangi bir Animation'i (kalp, ileride ekleyecegin baska bir
// pixel-art "gif") loop'lu veya tek seferlik oynatir.
struct GifAnimation {
  const uint8_t* const* frames;
  const uint16_t* palette;
  uint16_t w;
  uint16_t h;
  uint16_t frameCount;
  uint16_t frameMs;
};
class FramePlayer {
  public:
    void play(const Animation& anim);
    void playGif(const GifAnimation& anim);
    void stop();
    void update();          // ana loop'tan HER turn cagir
    bool isPlaying() const;

  private:
    const Animation* _anim = nullptr;
    const GifAnimation* _gifAnim = nullptr;
    uint8_t _frameIndex = 0;
    unsigned long _lastFrameAt = 0;
    bool _playing = false;
    void _drawFrame();
};

extern FramePlayer framePlayer;

#endif // FRAME_PLAYER_H
