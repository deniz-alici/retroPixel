# PixelHeart — Yapılacaklar Listesi

Bu liste her an güncellenebilir; istediğin maddeyi ekle/çıkar.

## Faz 1 — Temel + Modüler Yazılım İskeleti (ŞİMDİ)
- [x] Proje klasör yapısı
- [x] `config.h` — pin / ölçek / zamanlama ayarları tek yerde
- [x] `display_driver` — ILI9341 init + pixel-art sprite çizici
- [x] `sprites.h/.cpp` — renk paleti, kalp animasyonu, 5 göz ifadesi (placeholder pixel art)
- [x] `frame_player` — genel amaçlı sprite animasyon oynatıcı (loop/tek seferlik)
- [x] `robot_face` — tek göz, otomatik kırpma, ifade değiştirme
- [x] `wifi_manager` — bağlan + otomatik yeniden bağlanma
- [x] `ble_manager` — BLE yayını (varlık testi)
- [x] `telegram_bot` — `/heart /face /happy /sleepy /wow /blink /status /start` komutları
- [x] `tools/png_to_sprite.py` — kendi pixel art'ını PNG'den header'a çevirme aracı
- [ ] Gerçek donanımda derle + yükle (pin eşleşmeleri seninkiyle aynı mı kontrol et — `config.h`)
- [ ] Kalp / göz pixel art'larını kendi tasarımınla değiştir (Aseprite/Piskel + `png_to_sprite.py`)

## Faz 2 — Sensörler (SONRA)
- [ ] Jiroskop/ivmeölçer (örn. MPU6050) → sallama algılama → `/wow` tetikle
- [ ] Dokunma sensörü (ESP32 dahili touch pini veya kapasitif modül) → kafa okşama → `/happy` tetikle
- [ ] Sıcaklık/nem sensörü (örn. DHT22 / SHT31) → ekranda küçük overlay
- [ ] Işık sensörü (LDR / BH1750) → `display.setBrightness()` ile otomatik parlaklık
- [ ] Piezo buzzer → pasif küçük sesler (örn. blink'te tık, mesaj geldiğinde "ding")
- [ ] Pil yönetimi (2500mAh + şarj devresi) → yüzde göstergesi + güç modları (deep sleep, ekranı söndürme)

## Faz 3 — "İkiz Robot" Etkileşimi (DAHA SONRA)
- [ ] Uzaktan emoji/sticker gönderme (web app veya Telegram → cihazda animasyon olarak oynat)
- [ ] İki cihaz arası senkron — birini okşayınca diğerine bildirim/animasyon gitsin
- [ ] Web app arayüzü (Next.js + MQTT.js gibi) — ilk konuştuğumuz konsept, istersen tekrar gündeme alırız

## Notlar / Açık Sorular
- BLE şu an sadece yayın yapıyor (telefonla görülebilir); gerçek komut almıyor. İstersen Faz 2/3'te
  bir characteristic ekleyip telefon uygulamasından doğrudan BLE ile de komut gönderebiliriz.
- `setBrightness()` ESP32 Arduino core 3.x'te `ledcWrite`'a geçmek isteyebilir — ışık sensörü fazında netleşecek.
