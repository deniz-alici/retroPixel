#include "frame_player.h"
#include "display_driver.h"

FramePlayer framePlayer;

void FramePlayer::play(const Animation& anim) {
  _anim = &anim;
  _gifAnim = nullptr;
  _frameIndex = 0;
  _playing = true;
  _lastFrameAt = millis();
  _drawFrame();
}

void FramePlayer::playGif(const GifAnimation& anim) {
  _gifAnim = &anim;
  _anim = nullptr;
  _frameIndex = 0;
  _playing = true;
  _lastFrameAt = millis();
  _drawFrame();
}

void FramePlayer::stop() {
  _playing = false;
  _anim = nullptr;
  _gifAnim = nullptr;
}

bool FramePlayer::isPlaying() const {
  return _playing;
}

void FramePlayer::update() {
  if (!_playing || (_anim == nullptr && _gifAnim == nullptr)) return;

  unsigned long now = millis();
  uint16_t duration = _anim ? _anim->frameDurationMs : _gifAnim->frameMs;
  
  if (now - _lastFrameAt < duration) return;

  _lastFrameAt = now;
  _frameIndex++;

  uint16_t frameCount = _anim ? _anim->frameCount : _gifAnim->frameCount;
  bool loop = _anim ? _anim->loop : true; // GIFs loop by default

  if (_frameIndex >= frameCount) {
    if (loop) {
      _frameIndex = 0;
    } else {
      _frameIndex = frameCount - 1;
      _playing = false;
    }
  }
  _drawFrame();
}

void FramePlayer::_drawFrame() {
  if (_anim != nullptr) {
    display.clear(); // Ekrani temizle (onceki frame'in izi kalmamasi icin - gerci tam ekran degilse sorun olabilir ama simdilik kalp icin boyle)
    display.drawSpriteCentered(_anim->frames[_frameIndex], _anim->scale);
  } else if (_gifAnim != nullptr) {
    const uint8_t* frameData = (const uint8_t*)pgm_read_ptr(&_gifAnim->frames[_frameIndex]);
    display.drawGifFrameCentered(frameData, _gifAnim->palette, _gifAnim->w, _gifAnim->h);
  }
}
