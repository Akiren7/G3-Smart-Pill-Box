# G3 Smart Pill Box – PLAN B (internetten gelen hiçbir şey yoksa)

> **Durum:** Plan A (README + `G3_Malzeme_Listesi.xlsx`) ile devam ediyoruz. Bu dosya sadece siparişler zamanında gelmezse açılacak.
> **Karar anı:** **4 Aralık Cuma akşamı.** O saate kadar elde olmayan her parça için aşağıdaki karşılığına geçilir. Parça parça geçilebilir: sadece DS3231 gelmediyse sadece saat kısmı Plan B olur.
> Sunum: **8 Aralık Salı.**

---

## 0. Plan B'ye geçmeden önce son iki deneme (Perşembe–Cuma)

| Ne | Nasıl | İletişim |
|---|---|---|
| **Robotistan'dan elden almak** | Siteden sipariş verip teslimat seçeneğini **"Ofisten Teslim Al"** yapın, sonra gidip alın. Kargoya verilmiş bir sipariş varsa arayıp ne yapılabileceğini sorun. | İkitelli OSB, Atatürk Bulvarı No:108/8, Başakşehir. **0850 766 04 25** |
| **Direnc.net'ten elden almak** | Sitede elden teslim yazmıyor. Arayıp "gelip alabilir miyiz" diye sorun. | Yukarı Dudullu, Eser Sk. No:7/A, Ümraniye. **0850 450 47 47** |

Bu ikisi de olmazsa Plan B'ye geçin.

---

## 1. Plan B'de ne değişiyor?

Mimari **aynı kalıyor**: 2 Arduino + PC paneli, aynı durum makinesi, aynı mesaj yapısı (`protocol.h`), aynı ACK/retry/heartbeat. Sadece eksik donanımın yerine setteki parçalar ya da yazılım geçiyor.

| Gelmeyen parça | Plan B karşılığı | Kod bayrağı | Demoda kaybedilen |
|---|---|---|---|
| **nRF24L01 ×2** | İki Uno arasında **3 telli kablolu seri hat** (TX, RX, GND), SoftwareSerial 9600 baud | `LINK_SERIAL` | Sadece "kablosuz" olma. Protokol, ACK, retry, heartbeat, link-lost aynen çalışır |
| **MAX30102** | **Potansiyometre** = nabız, **buton basılı** = parmak sensörde, **2. buton** = düşük SpO₂ | `VITALS_SIM` | Gerçek ölçüm. Anormal vital alarmı (S4) istendiği an gösterilebilir |
| **DS3231** | **Yazılım saati** (`millis()`). Panel bağlanınca `CMD TIME` ile saat otomatik ayarlanır | `RTC_SOFT` (yeni) | Elektrik kesilince saat kaybolur, PC tekrar ayarlar. Doz durumları EEPROM'da kalır |
| **DFPlayer + hoparlör** | Hasta Ünitesi'nde **buzzer bip desenleri**. **Sesli mesajlar PC panelinden** çalınır (aynı mp3 dosyaları) | `AUDIO_SERIAL` + panelde ses | Ses kutudan değil PC'den gelir |
| **I2C LCD ×2** | Setteki tek LCD **İstasyona** takılır (I2C ise I2C, değilse paralel). Hasta Ünitesi'nde LCD yok, LED + Serial | `LCD_PARALLEL` (yeni, gerekirse) | Hasta tarafında ekran |
| **SG90 ×3** | Setteki servo(lar) gerçek kilit olur. Servo olmayan bölmeler **"sanal kilit"**: LED kilit durumunu gösterir, LDR açılmayı algılar, zamansız açılırsa **TAMPER alarmı** | `SERVO_COUNT` (yeni) | Fiziksel kilit sadece servolu bölmede. Tamper senaryosu (S6) burada doğal olarak gösterilir |
| **5V 2A adaptör** | **4×AA pil yuvası** (6V, SG90 için uygun) ya da **telefon şarjı + kesilmiş eski USB kablosu** (kırmızı = +5V, siyah = GND) | – | Yok |
| **Foreks levha** | Kırtasiyeden **5 mm kapa karton / dekota**, o da yoksa **kalın koli kartonu**. Ölçüler aynı | – | Görünüm |

> **Hocaya söylenecek:** "Tedarik sorunu yüzünden radyo katmanı yerine aynı protokolü kablolu seri hatta çalıştırdık. Link katmanı soyut olduğu için nRF24 takılınca tek satır değişiyor." Bu, README'de zaten tasarlanmış bir özellik, yani savunulabilir.

---

## 2. Plan B pin planı

### 2.1 Hasta Ünitesi (LCD yok, radyo yok, DFPlayer yok)

| Pin | Bağlantı | Not |
|---|---|---|
| D0 / D1 | USB Serial | Debug + sesli mesaj metinleri |
| D2 | **Parmak butonu** (INPUT_PULLUP → GND) | Basılı tutmak = parmak sensörde |
| D3 / D5 / D6 | Servo 1 / 2 / 3 sinyal | Eksik servo varsa o pin boş kalır, bölme sanal kilitli olur |
| D4 | **Düşük SpO₂ butonu** (INPUT_PULLUP → GND) | Ölçüm sırasında basılıysa SpO₂ %89 |
| D7 / D8 / D11 | LED 1 / 2 / 3 (330 Ω) | **LED 3 A3'ten D11'e taşındı** |
| D9 | SoftwareSerial **RX** ← İstasyon D10 | Kablolu link |
| D10 | SoftwareSerial **TX** → İstasyon D9 | Kablolu link |
| D12 | **Buzzer** (+ uç, 100 Ω seri) | Sesli hatırlatma yerine bip desenleri |
| D13 | Kart üstü LED | Heartbeat göstergesi (her 10 sn yanıp söner) |
| A0 / A1 / A2 | LDR 1 / 2 / 3 (5V–LDR–A0–10 kΩ–GND) | Değişmedi |
| A3 | **Potansiyometre orta ucu** (yan uçlar 5V ve GND) | Nabız: 40–140 bpm'e eşlenir |
| A4 / A5 | Boş | |
| **GND** | **İstasyon GND'sine kabloyla** | Link için **şart** |

### 2.2 Bakıcı İstasyonu

| Pin | Bağlantı | Not |
|---|---|---|
| D0 / D1 | USB → PC (panel) | Değişmedi |
| D2 / D3 / D4 | ACK / REMOTE UNLOCK / MUTE butonları | Değişmedi |
| D5 | Buzzer (100 Ω) | Yeni buzzer |
| D6 / D7 / D8 | LED yeşil / sarı / kırmızı | Değişmedi |
| D9 | SoftwareSerial **RX** ← Hasta D10 | |
| D10 | SoftwareSerial **TX** → Hasta D9 | |
| **LCD I2C ise** | A4 = SDA, A5 = SCL | D11–D13, A0–A2 boş kalır |
| **LCD paralel ise** | **D11 = RS, D12 = E, D13 = D4, A0 = D5, A1 = D6, A2 = D7** | LCD RW → GND, VSS → GND, VDD → 5V, A (arka ışık) → 5V üzerinden 220 Ω, K → GND, **V0 (kontrast) → potansiyometre orta ucu** (pot yoksa V0 → 1–2.2 kΩ → GND) |

Paralel LCD için Arduino'nun dahili `LiquidCrystal` kütüphanesi kullanılır: `LiquidCrystal lcd(11, 12, 13, A0, A1, A2);`

### 2.3 Link kablosu

```
Hasta D10 (TX) ───────► İstasyon D9  (RX)
Hasta D9  (RX) ◄─────── İstasyon D10 (TX)
Hasta GND      ──────── İstasyon GND
```
- 1–2 m'ye kadar sorun olmaz. 3 damarlı ince kablo kullanın ya da setteki jumper'ları uç uca ekleyip bantlayın.
- **Link lost demosu:** Kabloyu çekin ya da Hasta Ünitesi'nin USB'sini çıkarın. 30 sn sonra istasyonda "LINK LOST" yazar.

### 2.4 Servo gücü
- **1 servo varsa:** Arduino 5V'tan beslenebilir. Hareketten sonra `detach()` edin, VCC–GND arasına 470 µF kondansatör koyun (varsa).
- **2–3 servo varsa:** 4×AA pil yuvası ya da telefon şarjı + kesilmiş USB kablosu kullanın. **GND'yi Arduino GND'sine bağlayın.**

---

## 3. Yazılımda yapılacak değişiklikler

Bayraklar her ünitenin `config.h` dosyasında. Plan A kodunu **baştan bu bayraklarla** yazarsanız Plan B'ye geçiş sadece bayrak değiştirmekten ibaret olur.

| Bayrak | Ünite | Ne yapar |
|---|---|---|
| `LINK_SERIAL` | İkisi de | `link.cpp`: nRF24 yerine `SoftwareSerial(9, 10)`, 9600 baud. 14 baytlık `Message` aynı. Çerçeve: `0xAA` başlangıç baytı + 14 bayt + 1 bayt XOR checksum. Checksum tutmazsa paket atılır, karşı taraf ACK gelmediği için tekrar gönderir (mevcut retry mantığı). |
| `VITALS_SIM` | Hasta | `vitals.cpp`: MEASURING durumunda D2 basılıysa ölçüm başlar. 5 sn sonra HR = `map(analogRead(A3), 0, 1023, 40, 140)`, SpO₂ = D4 basılıysa 89, değilse 97–99 arası. D2 bırakılırsa "not measured". |
| `RTC_SOFT` | Hasta | `schedule.cpp`: `RTClib` yerine `baseUnix + (millis() - baseMillis)/1000`. `CMD_SET_TIME` gelince base güncellenir. Saat ayarlanmadan önce doz kontrolü yapılmaz, sadece demo trigger çalışır. |
| `AUDIO_SERIAL` | Hasta | `audio.cpp`: `play(n)` → Serial'e mesaj metni + D12 buzzer'da desen (doz zamanı: 3 kısa bip, "parmağını koy": 1 uzun, hata: 2 alçak). |
| `LCD_PARALLEL` | İstasyon | `display.cpp`: `LiquidCrystal_I2C` yerine `LiquidCrystal(11,12,13,A0,A1,A2)`. Ekran içeriği aynı. |
| `SERVO_COUNT` | Hasta | `locks.cpp`: `i >= SERVO_COUNT` olan bölmeler için servo komutu atlanır, kilit durumu sadece değişkende ve LED'de tutulur. Kilitli bölmede LDR "açık" okursa `MSG_TAMPER`. |
| Panel sesi | PC | `dashboard`: Gelen olaya göre `sd_card/mp3/000X.mp3` tarayıcıda çalınır (DOSE_DUE → 0001–0003, OPENED → 0004, TAKEN → 0005, MISSED → 0008, REMOTE UNLOCK → 0009). Tarayıcı otomatik sesi engellediği için sunum başında sayfada bir kez "Sesi aç" butonuna basılır. |

**Bellek:** Plan B, Plan A'dan daha hafif. RF24, MAX30102 ve DFPlayer kütüphaneleri çıkıyor, SRAM kullanımı düşer.

---

## 4. Plan B demo akışı (sunumda)

1. Panelde **"Sesi aç"** butonuna basın, sonra **"Saat senkronize"**.
2. **Demo trigger (bölme 1):** PC "It is time for your morning medicine" der, servo 1 açılır, LED 1 yanar, Hasta Ünitesi 3 kısa bip çalar, istasyon LCD'sinde "Morning: DUE" yazar, sarı LED yanar.
3. Kapak açılır (LDR algılar), PC "Please place your finger on the sensor" der.
4. **D2 butonuna basılı tutun**, potansiyometreyi ~78 bpm'e getirin. 5 sn sonra "Measurement complete" sesi gelir.
5. Kapak kapanır, servo kilitler. İstasyonda "Morning: TAKEN 78bpm", panelde kayıt ve grafik görünür.
6. **Aynı kapağı tekrar açmayı deneyin:** Kilitli (aşırı doz koruması).
7. **Demo trigger (bölme 2), almayın:** Kısaltılmış süre dolunca MISSED → istasyon alarmı (kırmızı LED + buzzer) → **REMOTE UNLOCK** → PC "Your caregiver unlocked your medicine" der → alın → TAKEN_LATE.
8. **Anormal vital:** Bir ölçümde potansiyometreyi 130+ bpm'e çevirin ya da D4'e basın → istasyonda acil uyarı.
9. **Tamper:** Servosuz (sanal kilitli) bir bölmeyi zamansız açın → TAMPER alarmı.
10. **Link lost:** Link kablosunu çekin → 30 sn sonra "LINK LOST".

---

## 5. Plan B alışveriş listesi (hepsi fiziksel mağazadan, aynı gün)

> **Fiyatlar tahmini.** Fiziksel dükkân fiyatları kontrol edilmedi. Referans olarak 1 Aralık 2026'daki online fiyatlar kullanıldı, dükkânda daha pahalı olabilir.
> Koçtaş aletleri (maket bıçağı, cetvel, bant vb.) zaten fiziksel alındığı için Plan A listesinde kalıyor, burada tekrar yok.

### 5.1 Zorunlu

| # | Ürün | Adet | Nereden | Tahmini fiyat |
|---|---|---|---|---|
| 1 | Aktif buzzer 5V | 2 | Elektronikçi (setteki bozuk; biri istasyona, biri hastaya) | 2 × 15–30 = **30–60 TL** |
| 2 | 4'lü AA pil yuvası | 1 | Elektronikçi | **20–40 TL** |
| 3 | AA alkalin pil | 4 | Market / bakkal | **80–150 TL** |
| 4 | 3 damarlı ince kablo (alarm kablosu) 2 m, ya da uzun jumper | 1 | Elektrikçi / hırdavat / Koçtaş (setteki jumper'lar da olur) | **0–60 TL** |
| 5 | 5 mm kapa karton / dekota (A3 ya da 50×70) | 1–2 | Kırtasiye / hobi mağazası (yoksa koli kartonu, ücretsiz) | **0–400 TL** |
| | **Zorunlu toplam** | | | **≈ 130–710 TL** |

Pil yuvası ve pil yerine **telefon şarjı + eski USB kablosu** kullanılırsa 2. ve 3. kalem 0 TL olur.

### 5.2 Duruma göre (önce setlere bakın)

| # | Ürün | Ne zaman gerekli | Nereden | Tahmini fiyat |
|---|---|---|---|---|
| 6 | SG90 servo | Setlerde 3'ten az varsa (eksik kadar) | Elektronikçi / hobi-model dükkânı | adet başı 90–230 TL |
| 7 | 10 kΩ potansiyometre | Setlerde pot yoksa (1 nabız + 1 LCD kontrastı) | Elektronikçi | adet başı 10–25 TL |
| 8 | 470 µF 16V kondansatör | Servo Arduino'dan beslenecekse | Elektronikçi | 5–15 TL |
| 9 | 2. Arduino Uno | Ekipte sadece 1 Uno varsa | Elektronikçi | 220–400 TL |
| 10 | I2C LCD adaptörü | Setteki LCD paralelse ve bulunursa (bulunmazsa paralel bağlantı) | Elektronikçi | 60–100 TL |
| | **Hepsi gerekirse** (3 servo, 2 pot, 1 kondansatör, 1 Uno, 1 adaptör) | | | **≈ 580–1.255 TL** |

### 5.3 Genel tahmini toplam

| Senaryo | Tutar |
|---|---|
| En iyi durum (setlerde servo/pot/Uno var, şarj + karton kullanılır) | **≈ 30–100 TL** |
| Tipik (2 servo + buzzer + pil + kapa karton) | **≈ 400–1.100 TL** |
| En kötü (5.1 + 5.2'nin hepsi) | **≈ 705–1.965 TL** |

### 5.4 Fiziksel mağaza notu
- İstanbul'da elektronik dükkânları için forumlarda **Karaköy, Eminönü (Selanik Pasajı çevresi) ve Perpa** geçiyor ([techolay.net forum](https://techolay.net/sosyal/konu/istanbul-avrupa-yakasinda-arduino-malzemeleri-satan-yer-onerisi.202225/)). Bu bilgiler eski ve doğrulanmamış. **Gitmeden Google Maps'ten güncel yorumlara bakın ve telefonla stok sorun** ("SG90 servo, aktif buzzer, 10k pot var mı?").
- Robotistan ve Direnc.net ofislerinin İstanbul'da olduğunu unutmayın (Bölüm 0). Elden teslim mümkünse modüllerin hepsi tek seferde çözülür.

---

## 6. Plan B takvimi (Cuma akşamı karar verilirse)

| Gün | İş |
|---|---|
| **Cmt 5 Ara sabah** | Eksik parça listesini setlerle karşılaştırın. Gerekirse elektronikçiye gidin (telefonla stok sorduktan sonra). |
| **Cmt 5 Ara öğleden sonra** | Bayrakları değiştirin. Link kablosunu bağlayın, protokol testi yapın (heartbeat, ACK). Servo kilit + LDR + LED'leri bağlayın. |
| **Paz 6 Ara** | Panele ses ekleyin. S1–S7 testleri. **Yedek demo videosunu çekin.** |
| **Pzt 7 Ara** | Rapora "Implementation & Testing" ve "Discussion" bölümleri için Plan B notu ("tedarik kısıtı, wired link, simulated vitals"), 2 tam prova. |
| **Sal 8 Ara** | Sunum |

---

## 7. Raporda nasıl yazılır (Discussion – Limitations)

> *Due to component supply delays, the final prototype uses a wired serial link instead of the nRF24L01 radio, a potentiometer-based vital-sign simulator instead of the MAX30102, and a software real-time clock synchronised from the PC instead of the DS3231. The communication layer, message protocol, acknowledgement/retry mechanism and heartbeat supervision are identical to the wireless design; replacing the link requires changing a single compile-time flag. The full wireless design, including circuit diagrams, is presented in Section 6.*

Plan A'nın devre şemaları (Proteus/Fritzing) yine rapora konur. Tasarım tam, prototip kısıtlı olarak sunulur.
