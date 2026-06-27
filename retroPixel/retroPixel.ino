/*
 * PixelHeart.ino
 * --------------------------------------------------------
 * Faz 1: Temel ekran + modüler yazılım iskeleti.
 *
 * AKTİF: ILI9341 ekran, kalp animasyonu, tek-göz robot yüzü,
 * WiFi, BLE (şimdilik sadece yayın testi), Telegram bot
 * (uzaktan komut testi).
 *
 * HENÜZ YOK (Faz 2): jiroskop, dokunma, sıcaklık/nem,
 * pil/güç yönetimi, ışık sensörü. Modüler yapı sayesinde
 * sonradan kolayca eklenecekler — nereye ekleneceği loop()
 * içinde yorumla işaretli. Detaylı liste: TODO.md
 * --------------------------------------------------------
 */

#include "config.h"
#include "display_driver.h"
#include "sprites.h"
#include "frame_player.h"
#include "robot_face.h"
#include "wifi_manager.h"
#include "ble_manager.h"
#include "telegram_bot.h"
#include "chill_guy.h"
#include "penguin.h"

enum class Scene { HEART, FACE };
Scene currentScene = Scene::HEART;
unsigned long _lastTelegramPoll = 0;

void showHeartScene() {
  currentScene = Scene::HEART;
  framePlayer.play(ANIM_HEARTBEAT);
}

void showFaceScene() {
  currentScene = Scene::FACE;
  robotFace.wake();
}

// Telegram'dan (veya ileride baska bir kanaldan, orn. BLE) gelen
// HER komut buraya dusuyor. Yeni bir komut eklemek istersen
// sadece buraya bir "else if" satiri eklemen yeterli.
void handleRemoteCommand(const String& command, const String& fromChatId) {
  Serial.printf("[Komut] %s (chat: %s)\n", command.c_str(), fromChatId.c_str());

  if (command == "/heart")       showHeartScene();
  else if (command == "/face")   showFaceScene();
  else if (command == "/chill")  { currentScene = Scene::HEART; display.clear(); framePlayer.playGif(ANIM_CHILL_GUY); }
  else if (command == "/penguin"){ currentScene = Scene::HEART; display.clear(); framePlayer.playGif(ANIM_PENGUIN); }
  else if (command == "/happy")  { showFaceScene(); robotFace.setExpression(Expression::HAPPY); }
  else if (command == "/sleepy") { showFaceScene(); robotFace.setExpression(Expression::SLEEPY); }
  else if (command == "/wow")    { showFaceScene(); robotFace.setExpression(Expression::SURPRISED); }
  else if (command == "/blink" && currentScene == Scene::FACE) robotFace.forceBlink();
  else if (command == "/status") {
    String wifiState = pixelWifi.isConnected() ? "bagli" : "bagli degil";
    telegramBot.sendMessage(fromChatId, String(FIRMWARE_NAME) + " v" + FIRMWARE_VERSION + " calisiyor. WiFi: " + wifiState);
  }
  else if (command == "/start") {
    telegramBot.sendMessage(fromChatId, "Komutlar: /heart /face /chill /penguin /happy /sleepy /wow /blink /status");
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\n%s v%s baslatiliyor...\n", FIRMWARE_NAME, FIRMWARE_VERSION);

  randomSeed(esp_random());

  display.begin();

#if ENABLE_WIFI
  pixelWifi.begin();
#endif
#if ENABLE_BLUETOOTH
  bleManager.begin();
#endif
#if ENABLE_TELEGRAM
  telegramBot.begin();
#endif

  showHeartScene(); // acilista kalp animasyonu
}

void loop() {
#if ENABLE_WIFI
  pixelWifi.update();
#endif
#if ENABLE_BLUETOOTH
  bleManager.update();
#endif

  if (currentScene == Scene::HEART) {
    framePlayer.update();
  } else {
    robotFace.update();
  }

#if ENABLE_TELEGRAM
  if (millis() - _lastTelegramPoll > TELEGRAM_POLL_MS) {
    _lastTelegramPoll = millis();
    telegramBot.update();
  }
#endif

  // ---------------- FAZ 2'DE BURAYA EKLENECEKLER ----------------
  // gyroManager.update();      -> sallama algilanirsa: handleRemoteCommand("/wow", "");
  // touchManager.update();     -> kafa oksama algilanirsa: handleRemoteCommand("/happy", "");
  // climateManager.update();   -> sicaklik/nem okuma (ekranda kucuk bir overlay olarak gosterilebilir)
  // powerManager.update();     -> pil yuzdesi + guc modu (deep sleep / ekrani sondurme)
  // lightSensor.update();      -> display.setBrightness(...) ile otomatik parlaklik
}
