#include "telegram_bot.h"
#include "config.h"
#include "wifi_manager.h"

#if ENABLE_TELEGRAM
  #include <WiFiClientSecure.h>
  #include <UniversalTelegramBot.h>

  static WiFiClientSecure _secureClient;
  static UniversalTelegramBot _bot(TELEGRAM_BOT_TOKEN, _secureClient);
#endif

TelegramBotManager telegramBot;

void TelegramBotManager::begin() {
#if ENABLE_TELEGRAM
  // Basitlik icin sertifika dogrulamasini atliyoruz (hobi/test projeleri
  // icin yaygin bir yaklasim). Daha "dogru" bir kurulum istersen
  // TELEGRAM_CERTIFICATE_ROOT ekleyip _secureClient.setCACert(...) kullan.
  _secureClient.setInsecure();
  Serial.println("Telegram bot hazir (WiFi baglanir baglanmaz mesajlari dinleyecek).");
#endif
}

void TelegramBotManager::update() {
#if ENABLE_TELEGRAM
  if (!pixelWifi.isConnected()) return;
  checkMessages();
#endif
}

void TelegramBotManager::checkMessages() {
#if ENABLE_TELEGRAM
  int newCount = _bot.getUpdates(_bot.last_message_received + 1);
  for (int i = 0; i < newCount; i++) {
    String chatId = String(_bot.messages[i].chat_id);
    String text   = _bot.messages[i].text;
    handleRemoteCommand(text, chatId);
  }
#endif
}

void TelegramBotManager::sendMessage(const String& chatId, const String& text) {
#if ENABLE_TELEGRAM
  _bot.sendMessage(chatId, text, "");
#endif
}
