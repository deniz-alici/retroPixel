# RetroPixel: ESP32 Retro Smart Companion

RetroPixel, ESP32 ve ILI9341 ekran kullanılarak tasarlanmış, retro hissiyatlı, etkileşimli bir masaüstü robot/saat asistanı projesidir. 
Telegram bot entegrasyonuyla uzaktan komut alabilir, "Chunky" (kalın pikselli) özel grafik motoruyla nostaljik 16-bit tarzında GIF'ler ve yüz ifadeleri gösterebilir.

## 🚀 Projenin Güncel Durumu (Faz 1 Tamamlandı)

Şu ana kadar yapılan geliştirmeler:
- **Donanım:** ESP32 + ILI9341 SPI Ekran bağlantısı tamamlandı.
- **Grafik Motoru:** Başlangıçta tek renkli basit çizimler desteklenirken, 256-renk paletli devasa GIF'leri çipin kısıtlı hafızasına (3MB) sıkıştıran özel bir motor yazıldı.
- **Robot Yüzü:** İki gözlü, yanıp sönen ve Telegram'dan gelen komutlara göre (Mutlu, Uykulu, Şaşkın) tepki veren dinamik yüz animasyonları eklendi.
- **GIF Desteği:** `tools/gif_to_sprite.py` kullanılarak internetten alınan standart `.gif` dosyaları C++ array'lerine dönüştürülüp hafızaya gömüldü (Penguen, Chill Guy).
- **İletişim:** WiFi ve Universal Telegram Bot altyapısı kuruldu. İnternet üzerinden uzaktan yönetilebilir hale geldi.

---

## 🛠️ Gelecek Planlar (Roadmap)

Kullanıcı ile yaptığımız beyin fırtınaları sonucunda projenin gelecekteki fazları şu şekildedir:

### Faz 2: Sensörler ve Hafıza Genişletme (SIRADAKİ ADIM)
*   **SD Kart Modülü (MicroSD):** Çipin hafızasını zorlamak yerine GIF'leri, PNG'leri ve MP3 dosyalarını doğrudan ekrana entegre MicroSD kart yuvasından okumak. (Sınırsız GIF kapasitesi!)
*   **Donanımsal GIF Çözücü:** `AnimatedGIF` kütüphanesi kullanılarak SD karttaki GIF'lerin dönüştürülmeden, bilgisayardaki gibi 60 FPS akıcılığında ekranda oynatılması.
*   **MPU6050 (Jiroskop/İvmeölçer):** Cihazı sallayınca robotun başının dönmesi, ters çevirince uyuması (Sleepy face).
*   **Işık Sensörü (LDR):** Odanın ışığı kapandığında ekran parlaklığının kısılması ve gece moduna geçmesi.

### Faz 3: Ses ve Güç Yönetimi
*   **Piezo Buzzer veya I2S DAC:** Robot göz kırparken veya komut alırken "bip", "boop" gibi nostaljik 8-bit R2D2 tarzı sesler çıkarması.
*   **Batarya ve Şarj (TP4056):** Cihazın prize bağlı kalmadan Lipo pille çalışması ve pil yüzdesinin ekranda/Telegram'da gösterilmesi.

### Faz 4: Akıllı Ev Entegrasyonu (Smart Home)
*   **MQTT Bağlantısı:** Home Assistant gibi platformlarla entegre olup evdeki ışıklar açıldığında tepki vermesi.
*   **Pomodoro & Saat:** Ekranda retro fontlarla Pomodoro sayacı ve hava durumu gösterimi.

---

## 💻 Klasör Yapısı

*   `retroPixel/` : Arduino (C++) kaynak kodları, WiFi/Telegram yöneticileri ve Grafik Motoru sınıfları.
*   `retroPixel/tools/` : Harici Python scriptleri (GIF dönüştürücü).
*   `TODO.md` : Projedeki günlük/haftalık görevlerin takibi.

## ⚙️ Kurulum ve Yükleme

1. `retroPixel/secrets.h.example` dosyasının adını `secrets.h` yapın.
2. İçine WiFi bilgilerinizi ve Telegram Bot Token'ınızı girin.
3. Arduino IDE üzerinden ESP32 kartınızı (Baud Rate: 921600 önerilir) seçip yükleyin.
4. Telegram'a gidip botunuza `/start` yazarak animasyonları tetikleyin!
