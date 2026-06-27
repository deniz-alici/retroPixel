#ifndef TELEGRAM_BOT_H
#define TELEGRAM_BOT_H

#include <Arduino.h>

// Bu fonksiyonu PixelHeart.ino icinde tanimliyoruz. Telegram'dan
// (veya ileride baska bir kanaldan) gelen HER komut buraya dusecek.
void handleRemoteCommand(const String& command, const String& fromChatId);

class TelegramBotManager {
  public:
    void begin();
    void update();                                  // ana loop'tan periyodik cagir (TELEGRAM_POLL_MS araliginda)
    void sendMessage(const String& chatId, const String& text);
  private:
    void checkMessages();
};

extern TelegramBotManager telegramBot;

#endif // TELEGRAM_BOT_H
