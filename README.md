# G3 – Smart Pill Box with Vital Sign Monitoring and Remote Caregiver Station

> COM0454 Embedded Systems – Dönem Projesi – Grup G3
> Bu dosya projenin **tek kaynak belgesidir**: ne yapacağımızı, hangi parçaları kullanacağımızı, devrenin ve kodun nasıl olacağını, raporun ve sunumun nasıl hazırlanacağını anlatır.

---

## 0. Claude Code için talimat (önce bunu oku)

1. Bu dosyanın **tamamını** oku.
2. **Kod yazmadan önce** projeyi ekibe **Türkçe** olarak açıkla. Açıklaman şunları içersin:
   - Projenin amacı ve çözdüğü problem (2–3 cümle)
   - İki ünitenin (Hasta Ünitesi, Bakıcı İstasyonu) ve PC panelinin görevleri
   - Senaryonun adım adım akışı (Bölüm 3)
   - Her ünitedeki parçalar ve pin bağlantıları (tablo halinde)
   - Hasta Ünitesi'ndeki doz durum makinesi ve ünitelerin haberleşme protokolü
   - Dosya/klasör yapısı ve hangi kütüphanelerin kullanılacağı
   - Bölüm 15'teki **açık sorular** ve senin fark ettiğin çelişki/eksik/riskler
3. Ekip "onaylıyoruz" demeden **kod yazmaya başlama**. Ekip düzeltme verirse bu dosyayı güncelle ve özeti tekrar ver.
4. Onaydan sonra Bölüm 11'deki sırayla, **küçük adımlarla** ilerle: her modülü önce tek başına test edilebilir bir sketch olarak yaz, sonra birleştir.
5. Kod kuralları Bölüm 8.1'de. Hocaya gönderilen teklifin kapsamının (Ek A) dışına **çıkma**; opsiyonel genişletmeler (Bölüm 14) sadece ekip "hoca onayladı" derse yapılacak.

---

## 1. Ders ve grup bilgileri

| | |
|---|---|
| Ders | COM0454 Embedded Systems (Fall 2026/2027) |
| Öğretim üyesi | Assist. Prof. Dr. Visam Elmasry |
| Grup | G3 (5 kişi) |
| Teslim | Proje sunumları **12. haftadan sonra** (Aralık 2026 ortası civarı – kesin tarihi ekip teyit etmeli) |
| Durum | İlk teklif (basit akıllı ilaç kutusu) "iyi ama yetersiz" dendi. Ek A'daki **revize teklif** gönderildi. Onay durumu: ekip teyit edecek. |

| Ekip |
|---|
| Barış Bağbekleyen |
| Mert Eser |
| Ege Arıcan |
| Bahadır Duran |
| Mert Özek |

---

## 2. Proje özeti

**Başlık:** Smart Pill Box with Vital Sign Monitoring and Remote Caregiver Station
**Kategori:** Smart Health / IoT / Client-Server

**Problem:** Yaşlı ve kronik hastalar ilaçlarını unutur, yanlış saatte ya da iki kez alır; bakıcı hastanın ilacını alıp almadığını ve genel durumunu uzaktan takip edemez.

**Çözüm:** Kablosuz haberleşen iki Arduino Uno ünitesi + PC paneli:

- **Ünite 1 – Hasta Ünitesi (Patient Unit):** Hastanın başucundaki akıllı ilaç kutusu. 3 bölme (sabah / öğle / akşam), her bölmenin kapağı servo ile kilitli. İlaç saatini tutar, sesli hatırlatır, sadece doğru zamanda doğru bölmenin kilidini açar, kapağın gerçekten açıldığını LDR ile doğrular, ilaç alınırken nabız ve SpO₂ ölçer.
- **Ünite 2 – Bakıcı İstasyonu (Caregiver Station):** Başka odadaki cihaz. LCD, LED'ler, buzzer ve butonlarla hastanın durumunu gerçek zamanlı gösterir, alarm verir, bakıcının uzaktan müdahale etmesini sağlar (onay, uzaktan kilit açma, alarm susturma).
- **PC Paneli (Dashboard):** Bakıcı İstasyonu'na USB ile bağlı PC'de çalışan Python uygulaması. Tüm olayları veritabanına kaydeder; ilaç programı, haftalık uyum tablosu, nabız/SpO₂ grafikleri ve alarm geçmişini web arayüzünde gösterir.

**Not:** Telegram / telefon bildirimi **yok** (tekliften çıkarıldı).

---

## 3. Senaryo (hocaya söz verilen davranış)

1. **Zamanlama:** Hasta Ünitesi'ndeki DS3231 gerçek zamanlı saat, saati ve ilaç programını tutar. Kutuda 3 bölme var: sabah, öğle, akşam.
2. **Kilitli bölmeler:** Her bölmenin kapağı kendi SG90 servosu ile kilitlidir. Bir kapak **yalnızca kendi doz zaman penceresinde** açılabilir → hasta erken ya da aynı dozu iki kez alamaz (**aşırı doz koruması**).
3. **Sesli hatırlatma:** Doz saati gelince ilgili bölmenin kilidi açılır, LED'i yanar, DFPlayer Mini sesli mesaj çalar ("It is time for your morning medicine, compartment 1"). Bakıcı İstasyonu'nda "Dose due" görünür.
4. **Alım doğrulama:** Her kapağın altındaki LDR kapağın gerçekten açıldığını algılar (bölme aydınlanır). Doğru kapak açılınca sesli modül hastadan parmağını vital sensöre koymasını ister.
5. **Vital ölçüm:** MAX30102 nabız ve SpO₂ ölçer. Değerler doz kaydıyla birlikte saklanır. Kapak kapanınca servo tekrar kilitler, doz **"taken"** olarak kaydedilir.
6. **Kaçırılan doz:** Kapak 30 dakika içinde açılmazsa bölme tekrar kilitlenir, doz **"missed"** kaydedilir. Bakıcı İstasyonu sesli alarm verir; bakıcı **"remote unlock"** butonuyla hastaya geç alım penceresi açabilir.
7. **Anormal vitaller:** Nabız 120 bpm üstü / 50 bpm altı ya da SpO₂ %92 altı ise Bakıcı İstasyonu'na acil uyarı gider.
8. **Bakıcı etkileşimi:** Bakıcı uyarıları butonla onaylar, bölmeyi uzaktan açabilir, alarmı susturabilir. Üniteler arası tüm mesajlar onay (ACK) ve tekrar deneme kullanır; Hasta Ünitesi 10 saniyede bir **heartbeat** gönderir; heartbeat gelmezse istasyon **"connection lost"** gösterir.
9. **Panel:** Bakıcı İstasyonu tüm olayları PC'ye iletir. Python uygulaması veritabanına kaydeder ve web panelinde ilaç programı, haftalık uyum tablosu (taken / late / missed), nabız ve SpO₂ grafikleri ve alarm geçmişini gösterir.

**Ek (teklifte yok ama kolay ve değerli – ekip onaylarsa):**
- **Tamper uyarısı:** Kilitli bir bölmenin LDR'si açık okursa (zorlama) istasyona uyarı.
- **Demo modu:** Panelden "bir sonraki dozu 10 sn sonra başlat" komutu (sunumda beklememek için). **Bu gerçekten gerekli** – sunumda saat beklenemez.

---

## 4. Sistem mimarisi

```
┌──────────────────────── ÜNİTE 1: HASTA ÜNİTESİ (Arduino Uno) ───────────────────────┐
│ DS3231 RTC ─┐                                                                        │
│ MAX30102 ───┼── I2C (A4/A5)        3 × SG90 servo (kapak kilitleri)  D3, D5, D6      │
│ LCD 16x2 I2C┘                      3 × LDR (kapak algılama)          A0, A1, A2      │
│ DFPlayer Mini ── SoftwareSerial D2/D4 → hoparlör                                     │
│ 3 × LED (bölme göstergesi)        D7, D8, A3                                         │
│ nRF24L01 ── SPI (D9–D13) ───────────────────────────────┐                            │
└─────────────────────────────────────────────────────────┼────────────────────────────┘
                                                          │ 2.4 GHz (nRF24L01)
┌──────────────────────── ÜNİTE 2: BAKICI İSTASYONU (Arduino Uno) ─┼───────────────────┐
│ nRF24L01 ── SPI (D9–D13) ─────────────────────────────────────────┘                  │
│ LCD 16x2 I2C (A4/A5)   Buzzer D5   LED yeşil/sarı/kırmızı D6/D7/D8                   │
│ Butonlar: ACK D2, REMOTE UNLOCK D3, MUTE D4                                          │
│ USB Serial (D0/D1) ─────────────────────────────────┐                                │
└─────────────────────────────────────────────────────┼────────────────────────────────┘
                                                      │ USB (JSON satırları)
┌──────────────────────── PC ──────────────────────────┴───────────────────────────────┐
│ Python: serial_bridge (pyserial) → SQLite → Flask web panel (Chart.js grafikler)     │
└──────────────────────────────────────────────────────────────────────────────────────┘
```

**Tasarım ilkesi:** Tüm kritik kararları (kilit, zaman, alarm) **Arduino'lar kendi başına** verir. PC kapalı olsa bile kutu ve istasyon çalışmaya devam eder. PC sadece kayıt, görselleştirme ve ayar içindir.

---

## 5. Donanım listesi

### 5.1 Ünite 1 – Hasta Ünitesi

| Parça | Adet | Not |
|---|---|---|
| Arduino Uno | 1 | |
| nRF24L01 modülü | 1 | **nRF24L01 adaptör kartı (3.3V regülatörlü) şiddetle önerilir**; yoksa VCC–GND arasına 10 µF kondansatör |
| DS3231 RTC modülü | 1 | I2C, adres 0x68; pil (CR2032) takılı olsun |
| MAX30102 nabız/SpO₂ modülü | 1 | I2C, adres 0x57. 5V ile çalışabilen modül seçin (ör. GY-MAX30102); bazı ucuz mor modüllerde I2C pull-up 1.8V'a bağlı, sorun çıkarır |
| 16x2 LCD + I2C adaptör (PCF8574) | 1 | Adres genelde 0x27 veya 0x3F (I2C scanner ile bulunur) |
| DFPlayer Mini | 1 | + microSD (≤32 GB, FAT32) + küçük hoparlör (3W, 4–8 Ω) + 1 kΩ direnç (RX hattına) |
| SG90 servo | 3 | Kapak kilitleri |
| LDR | 3 | Her bölmenin tabanına |
| 10 kΩ direnç | 3 | LDR voltaj bölücü |
| LED (tercihen 3 farklı renk) | 3 | Bölme göstergesi |
| 330 Ω direnç | 3 | LED'ler için |
| Harici 5V güç kaynağı | 1 | Servolar için (5V 2A adaptör ya da 4×AA). **GND'ler ortak** |
| Breadboard, jumper kablolar | | |
| 3 bölmeli kapaklı kutu maketi | 1 | Bölüm 7 |

### 5.2 Ünite 2 – Bakıcı İstasyonu

| Parça | Adet | Not |
|---|---|---|
| Arduino Uno | 1 | |
| nRF24L01 modülü (+ adaptör / 10 µF) | 1 | |
| 16x2 LCD + I2C adaptör | 1 | |
| Buzzer | 1 | Pasif buzzer önerilir (`tone()` ile farklı alarm sesleri). 330 Ω seri |
| LED yeşil / sarı / kırmızı | 3 | + 3 × 330 Ω |
| Push button | 3 | ACK, REMOTE UNLOCK, MUTE (INPUT_PULLUP, diğer uç GND) |
| PC + USB kablo | | Python panel |

### 5.3 Setten çıkanlar / alınacaklar

Setlerde genelde olanlar: Uno, LED, direnç, buton, buzzer, LDR, LCD (I2C adaptörsüz), breadboard, kablo, belki 1 servo.
**Alınacaklar (yaklaşık):** 2× nRF24L01 (+2 adaptör) ~150 TL, 3× SG90 ~120 TL, MAX30102 ~80 TL, DFPlayer + hoparlör + SD ~150 TL, DS3231 ~50 TL, 2× I2C LCD adaptörü ~100 TL. **Toplam ≈ 650 TL.** İkinci Uno seti gerekiyorsa ayrıca.

---

## 6. Devre ve pin planı

### 6.1 Ünite 1 – Hasta Ünitesi pinleri

| Arduino pini | Bağlantı | Not |
|---|---|---|
| D0 / D1 | USB Serial | Sadece debug (Serial Monitor) |
| D2 | DFPlayer **RX** (1 kΩ seri direnç ile) | SoftwareSerial TX |
| D3 | Servo 1 sinyal (sabah) | |
| D4 | DFPlayer **TX** | SoftwareSerial RX |
| D5 | Servo 2 sinyal (öğle) | |
| D6 | Servo 3 sinyal (akşam) | |
| D7 | LED 1 (330 Ω) | |
| D8 | LED 2 (330 Ω) | |
| D9 | nRF24L01 **CE** | |
| D10 | nRF24L01 **CSN** | |
| D11 | nRF24L01 **MOSI** | SPI |
| D12 | nRF24L01 **MISO** | SPI |
| D13 | nRF24L01 **SCK** | SPI |
| A0 | LDR 1 (5V–LDR–A0–10kΩ–GND) | |
| A1 | LDR 2 | |
| A2 | LDR 3 | |
| A3 | LED 3 (330 Ω) | Dijital çıkış olarak |
| A4 (SDA) | DS3231, MAX30102, LCD I2C | Ortak I2C hattı |
| A5 (SCL) | DS3231, MAX30102, LCD I2C | Ortak I2C hattı |

**Güç:**
- nRF24L01 VCC → **3.3V** (5V'a bağlarsan modül yanar). Adaptör kartı varsa adaptör 5V'a.
- Servolar: sinyal Arduino'dan, **+5V ve GND harici kaynaktan**, harici GND ↔ Arduino GND birleşik.
- DFPlayer VCC 5V, GND; SPK1/SPK2 → hoparlör.
- DS3231 / MAX30102 / LCD: VCC 5V (modül 5V uyumluysa), GND.

**Pin durumu:** Uno'nun tüm pinleri dolu, Hasta Ünitesi'nde buton yok (butonlar istasyonda). Ek pin gerekirse: LCD'yi kaldırmak ya da PCF8574 I/O genişletici (I2C) eklemek.

**Zamanlayıcı çakışmaları (bilinçli kontrol edildi):**
- `Servo` Timer1 kullanır → D9/D10 PWM'i kapanır. D9/D10 nRF24'te dijital olarak kullanıldığı için **sorun yok**.
- Hasta Ünitesi'nde `tone()` kullanılmıyor (ses DFPlayer'dan).
- `SoftwareSerial` gönderim sırasında kesmeleri kapatır → servo kısa titreyebilir. Servoyu hareket ettirdikten sonra `detach()` edip kilit konumunda bırakmak bu sorunu ve gereksiz akımı engeller (SG90 kilitli konumda güç olmadan da yerinde kalır).

### 6.2 Ünite 2 – Bakıcı İstasyonu pinleri

| Arduino pini | Bağlantı |
|---|---|
| D0 / D1 | USB Serial → PC (panel haberleşmesi) |
| D2 | ACK butonu (INPUT_PULLUP) |
| D3 | REMOTE UNLOCK butonu (INPUT_PULLUP) |
| D4 | MUTE butonu (INPUT_PULLUP) |
| D5 | Buzzer (330 Ω) |
| D6 | Yeşil LED – her şey yolunda |
| D7 | Sarı LED – doz zamanı / bekleniyor |
| D8 | Kırmızı LED – alarm |
| D9 / D10 | nRF24L01 CE / CSN |
| D11 / D12 / D13 | nRF24L01 MOSI / MISO / SCK |
| A4 / A5 | LCD I2C SDA / SCL |

### 6.3 Devre şeması teslimi

Hoca "circuit design" istiyor. Her ünite için **ayrı şema** çizilecek:
- **Proteus** (lab'larda kullandığımız): Arduino (TheEngineeringProjects kütüphanesi), LM016L + PCF8574 (I2C LCD), MOTOR-PWMSERVO, LDR/TORCH_LDR, LED, BUTTON, buzzer. nRF24L01, MAX30102, DFPlayer'ın Proteus modeli yok → şemada bağlantı noktalarına **etiketli konnektör/blok** (ör. CONN-SIL8 + "nRF24L01" yazısı) konur.
- Alternatif: Fritzing (breadboard görünümü rapora güzel görünür).

### 6.4 Proteus simülasyon stratejisi

Tam sistem Proteus'ta simüle edilemez (nRF24, MAX30102, DFPlayer modeli yok). Bu yüzden kodda **derleme bayrakları** olacak:

| Bayrak | Gerçek donanım | Proteus simülasyonu |
|---|---|---|
| `LINK_RF24` / `LINK_SERIAL` | nRF24L01 | İki Arduino'nun TX/RX'i çapraz bağlanır (radyo yerine kablolu UART) |
| `VITALS_REAL` / `VITALS_SIM` | MAX30102 | Potansiyometreden sahte nabız/SpO₂ |
| `AUDIO_DFPLAYER` / `AUDIO_SERIAL` | DFPlayer | Sesli mesaj metni Virtual Terminal'e yazılır |
| RTC | DS3231 | Proteus'taki **DS1307** modeli (RTClib ikisini de destekler) |

Asıl teslim/demonun **gerçek donanım** üzerinde olması hedeflenir; Proteus devre görselleri ve mantık testi içindir.

---

## 7. Mekanik tasarım (kutu)

- **Gövde:** 3 bölmeli kutu. Seçenekler: hazır 3 bölmeli kapaklı ilaç kutusu, dekota/kapa karton (5 mm), ya da okul/kulüp 3D yazıcısı (en temiz sonuç).
- **Bölme ölçüsü:** ~4×4×3 cm. Her bölmenin menteşeli kapağı.
- **Kilit mekanizması:** Servo, kapağın önündeki gövde duvarına içeriden monte. Servo kolu (horn):
  - **KİLİTLİ (ör. 0°):** kol kapağın kenarının üstüne/önüne girer, kapak kalkmaz.
  - **AÇIK (ör. 90°):** kol çekilir, kapak serbest.
  - Açılar montaja göre değişir → kodda `LOCK_ANGLE[3]`, `UNLOCK_ANGLE[3]` dizileriyle kalibre edilir.
- **LDR:** Her bölmenin **tabanına**, yukarı bakacak şekilde. Kapak kapalı → karanlık (düşük okuma), açık → aydınlık (yüksek okuma).
  - **Risk:** Karanlık odada kapak açılınca da karanlık kalır. Çözüm: açılışta her LDR için "kapalı" taban değeri kalibre edilir, eşik **göreli** (taban + X) seçilir; demo aydınlık ortamda yapılır. Raporda "limitation" olarak yazılır.
- **MAX30102:** Kutunun önünde parmak konacak yere sabitlenir (parmağı tutan küçük bir yuva/oyuk). Ölçüm için parmak ~10–15 sn sabit durmalı.
- **Hoparlör, LCD, LED'ler:** Kutunun ön yüzünde.
- **Kablolama:** Uno + breadboard kutunun arkasında/altında.

---

## 8. Yazılım

### 8.1 Kod kuralları

- Dil: Arduino C++ (firmware), Python 3 (panel). **Kod ve yorumlar İngilizce.**
- **`delay()` yok** (kısa debounce hariç). Her şey `millis()` tabanlı, bloklamayan görevlerle (cooperative scheduler).
- **Uno'da 2 KB SRAM var → bellek en büyük risk:**
  - `String` sınıfı kullanma; `char[]` ve `snprintf` kullan.
  - Sabit metinler `F("...")` makrosuyla flash'ta.
  - Her derlemede "Global variables use X bytes" çıktısını kontrol et; **%75'i geçmesin**.
  - MAX30102 SpO₂ algoritması (SparkFun `spo2_algorithm`) Uno'da 100 örneklik **16-bit** tamponlarla çalışır (kütüphane Uno'yu algılayıp bunu yapıyor); yine de bellek yetmezse sadece nabız (heartRate.h) + basit SpO₂ oranı kullanılır ya da Hasta Ünitesi Mega'ya geçer (hoca onayı ile).
- Tüm ayarlar (pinler, eşikler, süreler, açılar) her ünitenin `config.h` dosyasında.
- Ortak mesaj yapısı `common/protocol.h` – iki ünite aynı dosyayı kullanır.
- Her modül önce tek başına test sketch'i ile doğrulanır (`firmware/tests/`).

### 8.2 Kütüphaneler (Arduino IDE Library Manager)

| Kütüphane | Kullanım |
|---|---|
| `RF24` (TMRh20) | nRF24L01 |
| `RTClib` (Adafruit) | DS3231 (Proteus'ta DS1307) |
| `SparkFun MAX3010x Pulse and Proximity Sensor Library` | MAX30102 (`heartRate.h`, `spo2_algorithm.h`) |
| `DFRobotDFPlayerMini` | DFPlayer Mini |
| `LiquidCrystal I2C` (Frank de Brabander) | I2C LCD |
| `Servo`, `Wire`, `SPI`, `SoftwareSerial`, `EEPROM` | Dahili |

### 8.3 Klasör yapısı

```
G3_SmartPillBox/
├── README.md                     ← bu dosya
├── firmware/
│   ├── common/
│   │   └── protocol.h            ← ortak mesaj tipleri ve struct
│   ├── patient_unit/
│   │   ├── patient_unit.ino
│   │   ├── config.h
│   │   ├── schedule.h / .cpp     ← doz programı, EEPROM
│   │   ├── dose_fsm.h / .cpp     ← bölme durum makinesi
│   │   ├── locks.h / .cpp        ← servo kilitleri
│   │   ├── lid_sensors.h / .cpp  ← LDR okuma, kalibrasyon
│   │   ├── vitals.h / .cpp       ← MAX30102 (gerçek / sim)
│   │   ├── audio.h / .cpp        ← DFPlayer (gerçek / serial)
│   │   ├── link.h / .cpp         ← nRF24 (gerçek / serial)
│   │   └── display.h / .cpp      ← LCD
│   ├── caregiver_station/
│   │   ├── caregiver_station.ino
│   │   ├── config.h
│   │   ├── link.h / .cpp
│   │   ├── alarms.h / .cpp       ← buzzer, LED, mute
│   │   ├── buttons.h / .cpp      ← debounce
│   │   ├── display.h / .cpp
│   │   └── pc_bridge.h / .cpp    ← PC ile JSON satır protokolü
│   └── tests/                    ← modül test sketch'leri (i2c_scanner, rtc_set, ldr_calib, servo_calib, dfplayer_test, rf24_pingpong, max30102_test)
├── dashboard/
│   ├── app.py                    ← Flask
│   ├── serial_bridge.py          ← pyserial okuma/yazma thread'i
│   ├── db.py                     ← SQLite
│   ├── requirements.txt          ← flask, pyserial
│   ├── templates/ (index.html, schedule.html, history.html)
│   └── static/ (chart.js, style.css)
├── sd_card/mp3/                  ← DFPlayer ses dosyaları (0001.mp3 ...)
├── proteus/                      ← simülasyon projeleri
└── docs/                         ← rapor, sunum, şemalar, fotoğraflar
```

> Arduino IDE `.ino` ile aynı klasördeki `.h/.cpp` dosyalarını derler. `common/protocol.h` iki ünitede de kopyası tutulabilir ya da göreli `#include "../common/protocol.h"` ile alınır (IDE'de göreli include sorun çıkarırsa kopya tutulsun, ikisi aynı kalmalı).

### 8.4 Hasta Ünitesi – doz durum makinesi (her bölme için)

```
             doz saati geldi
   LOCKED ─────────────────────► DUE  (kilit açık, LED yanık, sesli hatırlatma, istasyona DOSE_DUE)
     ▲                            │  │
     │                 LDR: açık  │  │ 30 dk geçti
     │                            ▼  ▼
     │                        OPENED   MISSED (kilitle, istasyona DOSE_MISSED)
     │                            │       │
     │           "parmağınızı     │       │ istasyondan CMD_REMOTE_UNLOCK
     │            koyun" sesi     ▼       ▼
     │                       MEASURING   LATE_WINDOW (kilit açık, 15 dk) ──► OPENED ...
     │                (MAX30102 ~15 sn;
     │                 parmak yoksa atla)
     │                            │
     │                 LDR: kapalı │
     │                            ▼
     └──────────────────────── TAKEN / TAKEN_LATE  (kilitle, istasyona DOSE_TAKEN + vitaller)
```

- Kilitli bir bölmenin LDR'si "açık" okursa → **TAMPER** olayı.
- Gece yarısı (RTC) tüm bölmeler günün yeni dozları için sıfırlanır.
- Doz durumları ve program **EEPROM**'da tutulur → elektrik kesilince "bugün alındı" bilgisi kaybolmaz (aşırı doz koruması korunur).
- **Demo modu:** `CMD_DEMO_TRIGGER` gelince belirtilen bölme hemen DUE olur.
- Varsayılan program: 08:00 / 13:00 / 20:00 (panelden değiştirilebilir).

### 8.5 Ana döngü görevleri (Hasta Ünitesi)

| Görev | Periyot |
|---|---|
| RTC oku, program kontrol et | 1 sn |
| LDR'leri oku (ortalama + histerezis) | 100 ms |
| Durum makinesini ilerlet | her döngü |
| MAX30102 örnekle (sadece MEASURING) | sürekli (sensör FIFO'su) |
| Radyo: gelen mesajları işle | her döngü |
| Heartbeat gönder | 10 sn |
| LCD güncelle | 500 ms |

### 8.6 Üniteler arası protokol (nRF24L01)

- `RF24` otomatik ACK + `setRetries(5, 15)`; payload ≤ 32 bayt.
- Uygulama seviyesinde `seq` numarası: alıcı aynı `seq`'i iki kez işlemez; gönderen önemli mesajlarda (DOSE_*, VITAL_ALERT, TAMPER) uygulama ACK'i bekler, gelmezse 3 kez tekrar dener.
- Adresler: Hasta → İstasyon `"PATNT"`, İstasyon → Hasta `"CARE1"`. Kanal sabit (ör. 108, Wi-Fi'den uzak).

```cpp
// common/protocol.h (taslak)
enum MsgType : uint8_t {
  MSG_HEARTBEAT = 1,   // patient -> station, every 10 s (includes current state)
  MSG_DOSE_DUE,        // patient -> station
  MSG_DOSE_TAKEN,      // patient -> station (with hr, spo2, late flag)
  MSG_DOSE_MISSED,     // patient -> station
  MSG_VITAL_ALERT,     // patient -> station (abnormal hr/spo2)
  MSG_TAMPER,          // patient -> station
  MSG_ACK,             // both directions (ackSeq)
  CMD_REMOTE_UNLOCK,   // station -> patient (compartment)
  CMD_SET_SCHEDULE,    // station -> patient (compartment, hour, minute)
  CMD_SET_TIME,        // station -> patient (unix time)
  CMD_DEMO_TRIGGER,    // station -> patient (compartment)
  CMD_STATUS_REQUEST   // station -> patient
};

struct __attribute__((packed)) Message {
  uint8_t  type;        // MsgType
  uint8_t  seq;         // sequence number
  uint8_t  compartment; // 0..2, 0xFF = none
  uint8_t  state;       // dose state / flags
  uint8_t  hour;        // for schedule
  uint8_t  minute;
  uint16_t heartRate;   // bpm, 0 = not measured
  uint8_t  spo2;        // %, 0 = not measured
  uint8_t  ackSeq;      // for MSG_ACK
  uint32_t timestamp;   // unix time from RTC
};                      // 14 bytes
```

### 8.7 Bakıcı İstasyonu davranışı

- **LCD:** 1. satır bağlantı + saat (ör. `LINK OK    14:05`), 2. satır son olay (ör. `Noon: TAKEN`, ölçüm varsa `HR 78  SpO2 98%` ile dönüşümlü; `Evening: MISSED!`, `VITAL! HR131 S98`, `Check link cable`).
- **LED'ler:** yeşil = her şey yolunda; sarı = doz bekleniyor; kırmızı (yanıp söner) = alarm (missed, vital alert, tamper, link lost).
- **Buzzer:** olay türüne göre farklı desen (`tone()`), MUTE ile 5 dk susar.
- **Butonlar:** ACK → aktif alarmı onaylar, buzzer durur; REMOTE UNLOCK → kaçırılan/bekleyen bölmeye `CMD_REMOTE_UNLOCK`; MUTE → alarm sesi 5 dk kapalı.
- **Link lost:** 30 sn (3 heartbeat) mesaj gelmezse.
- Gelen her olayı PC'ye **JSON satırı** olarak iletir.

### 8.8 İstasyon ↔ PC seri protokolü (115200 baud, satır sonu `\n`)

İstasyon → PC (JSON):
```json
{"type":"DOSE_TAKEN","comp":1,"late":0,"hr":78,"spo2":97,"ts":1796000000}
{"type":"HEARTBEAT","link":"OK","states":[3,1,0],"ts":1796000000}
{"type":"ALERT","kind":"VITAL","hr":131,"spo2":95,"ts":1796000000}
```
PC → İstasyon (komut):
```
CMD UNLOCK 2
CMD SCHED 0 08:00
CMD TIME 1796000000
CMD DEMO 1
CMD STATUS
```
İstasyon her komuta `{"type":"CMD_OK"}` ya da `{"type":"CMD_ERR","reason":"..."}` döner.

### 8.9 PC paneli (dashboard)

- **Teknoloji:** Python 3, Flask, pyserial, SQLite, Chart.js. Seri port ayarı `config` ile (ör. `COM5`).
- `serial_bridge.py`: arka plan thread'i satırları okur → `db.py` ile kaydeder; komut kuyruğunu porta yazar.
- **Veritabanı:**
  - `events(id, ts, type, compartment, late, hr, spo2, detail)`
  - `schedule(compartment, hour, minute)`
  - `alerts(id, ts, kind, detail, acknowledged)`
- **Sayfalar:**
  - **Canlı durum:** bağlantı, 3 bölmenin bugünkü durumu, son vitaller (2 sn'de bir `/api/status` sorgusu).
  - **Program:** doz saatlerini düzenle → `CMD SCHED`.
  - **Geçmiş:** haftalık uyum tablosu (gün × bölme: taken / late / missed), nabız ve SpO₂ grafikleri, alarm listesi.
  - **Butonlar:** uzaktan kilit açma, saati senkronize et (`CMD TIME`), **demo tetikle**.

### 8.10 DFPlayer ses dosyaları

microSD → `mp3/` klasörü, dosya adları 4 haneli (`playMp3Folder(n)` ile çalınır):

| Dosya | Metin (İngilizce; Türkçe de kaydedilebilir) |
|---|---|
| 0001.mp3 | "It is time for your morning medicine, compartment one." |
| 0002.mp3 | "It is time for your noon medicine, compartment two." |
| 0003.mp3 | "It is time for your evening medicine, compartment three." |
| 0004.mp3 | "Please place your finger on the sensor." |
| 0005.mp3 | "Measurement complete. Thank you." |
| 0006.mp3 | "Please close the lid." |
| 0007.mp3 | "This compartment is locked. It is not time yet." |
| 0008.mp3 | "You missed your medicine. Your caregiver has been notified." |
| 0009.mp3 | "Your caregiver unlocked your medicine. You can take it now." |

Sesler bir TTS aracıyla üretilip MP3 olarak kaydedilir.

### 8.11 Eşikler ve süreler (config.h)

| Parametre | Değer |
|---|---|
| Doz penceresi | 30 dk |
| Geç alım penceresi (remote unlock) | 15 dk |
| Nabız alarm | < 50 veya > 120 bpm |
| SpO₂ alarm | < %92 |
| Parmak algılama | IR değeri > 50000 (kalibre edilecek) |
| Vital ölçüm süresi | ~15 sn (geçerli okuma yoksa "not measured") |
| Heartbeat | 10 sn; link lost: 30 sn |
| LDR eşiği | açılışta kalibre edilen taban + histerezis |

> MAX30102 hobi sensörüdür, **tıbbi cihaz değildir**; raporda bu not düşülmeli.

---

## 9. Test planı

### 9.1 Modül testleri (`firmware/tests/`)

| Test | Beklenen |
|---|---|
| I2C scanner | 0x27 (LCD), 0x57 (MAX30102), 0x68 (DS3231) görünür |
| RTC set/read | Saat doğru, güç kesilince korunur |
| LDR kalibrasyon | Kapalı/açık değerleri Serial'e yazılır, eşik belirlenir |
| Servo kalibrasyon | Her servo için LOCK/UNLOCK açıları bulunur |
| DFPlayer | 1–9 arası tüm dosyalar çalar |
| nRF24 ping-pong | 2 ünite arası mesaj + ACK, kayıp oranı |
| MAX30102 | Parmakta nabız/SpO₂ makul değer |

### 9.2 Entegrasyon senaryoları (sunumda da gösterilecek)

| # | Senaryo | Beklenen |
|---|---|---|
| S1 | Normal alım | DUE → ses → kapak açılır → ölçüm → kapak kapanır → TAKEN; istasyon "Morning: TAKEN" + "HR 78  SpO2 98%"; panelde kayıt |
| S2 | Erken alım denemesi | Kapak açılmaz (kilitli), istasyon değişmez |
| S3 | Kaçırılan doz + uzaktan açma | 30 dk (demo: kısaltılmış) → MISSED, istasyon alarmı → REMOTE UNLOCK → hasta alır → TAKEN_LATE |
| S4 | Anormal vital | Hızlı nabız/düşük SpO₂ (ya da sim) → istasyonda acil uyarı |
| S5 | Bağlantı kopması | Hasta Ünitesi kapatılır → 30 sn sonra "LINK LOST" + alarm |
| S6 | Tamper | Kilitli kapak zorlanır → TAMPER uyarısı |
| S7 | Elektrik kesintisi | Hasta Ünitesi resetlenir → bugün alınan doz tekrar açılmaz (EEPROM) |

**Demo için:** doz penceresi ve link-lost süreleri demo modunda kısaltılabilir (ör. 30 dk → 30 sn).

---

## 10. Görev dağılımı (5 kişi – isimleri ekip yazacak)

| Rol | Sorumluluk |
|---|---|
| 1. Donanım & mekanik | Kutu maketi, servo kilit mekanizması, kablolama, devre şemaları (Proteus/Fritzing) |
| 2. Hasta Ünitesi firmware | Durum makinesi, RTC/program, LDR, servo, DFPlayer, EEPROM |
| 3. Haberleşme & İstasyon firmware | nRF24 protokolü, İstasyon (LCD, alarm, butonlar), PC seri köprüsü |
| 4. Sensör & panel | MAX30102 entegrasyonu, Python panel (Flask + SQLite + grafikler) |
| 5. Test, rapor & sunum | Test senaryoları, ses dosyaları, rapor, sunum, demo videosu |

Herkes kendi bölümünün rapor kısmını yazar; 5. kişi birleştirir.

---

## 11. Geliştirme sırası ve takvim (sunuma ~2 hafta)

**Öncelik: önce çalışan bir çekirdek (MVP), sonra ekler.**

| Aşama | İş | Çıktı |
|---|---|---|
| 0 (hemen) | Parça siparişi; hoca onayı teyidi | Parçalar yolda |
| 1 | Modül testleri (Bölüm 9.1) | Her modül tek başına çalışıyor |
| 2 | Hasta Ünitesi çekirdeği: RTC + program + 1 bölme kilit + LDR + LED + durum makinesi (radyosuz, Serial'den izlenir) | S1/S2 tek bölmede çalışıyor |
| 3 | 3 bölme + DFPlayer + LCD + EEPROM | Hasta Ünitesi tamam |
| 4 | nRF24 protokolü + İstasyon (LCD, LED, buzzer, butonlar, heartbeat/link lost) | S3, S5 çalışıyor |
| 5 | MAX30102 + vital alarm | S4 çalışıyor |
| 6 | PC paneli + seri köprü + demo modu | Panel canlı |
| 7 | Kutu maketi montaj, uçtan uca test, fotoğraf/video | Demo hazır |
| 8 | Rapor + sunum + yedek demo videosu | Teslim |

**Bellek sorunu çıkarsa** (aşama 5'te en olası): MAX30102'yi sadece nabız modunda kullan ya da Hasta Ünitesi için Mega iste.

---

## 12. Rapor hazırlanışı

**Dil:** İngilizce. **Biçim:** lab raporlarımızla aynı stil – Times New Roman, kapak sayfasında İKÜ logosu, "COM0454 Embedded Systems", "Fall 2026/2027", grup G3 ve öğrenci tablosu; şekiller altında italik "Figure X – ..." açıklamaları, kodlar Consolas.

**Bölümler:**
1. **Cover page**
2. **Abstract** (150–200 kelime)
3. **Introduction** – problem (ilaç uyumsuzluğu, yaşlı bakımı), motivasyon, hedefler
4. **Related Work** – piyasadaki akıllı ilaç kutuları/dağıtıcılar ve bizim farkımız (kilitli bölmeler + vital ölçüm + uzak istasyon)
5. **System Design** – mimari blok diyagramı, iki ünite + PC, senaryo, durum makinesi diyagramı, haberleşme protokolü
6. **Hardware Design** – parça listesi tablosu, pin tabloları, devre şemaları (her ünite), güç tasarımı, mekanik tasarım (fotoğraflar)
7. **Software Design** – firmware yapısı (modüller), bloklamayan döngü, protokol mesajları, EEPROM, panel mimarisi ve ekran görüntüleri
8. **Implementation & Testing** – modül testleri, entegrasyon senaryoları tablosu (S1–S7) ve sonuçları, fotoğraflar, seri çıktı örnekleri
9. **Discussion** – karşılaşılan sorunlar ve çözümleri (bellek, LDR ve ortam ışığı, servo gücü, radyo güvenilirliği), sınırlamalar (MAX30102 tıbbi cihaz değil)
10. **Conclusion & Future Work** – ESP32 ile Wi-Fi, Nano bileklik (düşme algılama), daha fazla bölme, mobil uygulama
11. **References**
12. **Appendix** – kodun tamamı ya da GitHub linki

**Toplanacak görseller:** blok diyagramı, durum makinesi diyagramı, 2 devre şeması, breadboard ve kutu fotoğrafları, LCD ekranları, panel ekran görüntüleri, vital grafiği.

---

## 13. Sunum hazırlanışı

**Süre:** ~10–15 dk + canlı demo + soru-cevap (hocanın verdiği süreye göre ayarlanacak).

**Slayt planı (~12 slayt):**
1. Başlık, grup, üyeler
2. Problem: ilaç unutma / yanlış alma, bakıcının uzaktan takip edememesi
3. Çözümümüz tek cümle + sistem fotoğrafı
4. Sistem mimarisi (blok diyagram)
5. Senaryo akışı (DUE → OPENED → MEASURING → TAKEN / MISSED)
6. Donanım: Hasta Ünitesi (parçalar + fotoğraf)
7. Donanım: Bakıcı İstasyonu
8. Haberleşme: nRF24 protokolü, ACK/retry, heartbeat
9. Yazılım: bloklamayan firmware, EEPROM, panel
10. Testler ve sonuçlar (S1–S7 tablosu)
11. Zorluklar & çözümler, sınırlamalar
12. Gelecek çalışmalar + teşekkür

**Canlı demo akışı (demo modu ile):**
1. Panelden "demo trigger" → kutu konuşur, 1. bölme açılır, istasyonda "Dose due".
2. Kapak açılır → "parmağınızı koyun" → nabız/SpO₂ → kapak kapanır → istasyon "Morning: TAKEN" + "HR 78  SpO2 98%", panelde kayıt ve grafik.
3. Aynı kapağı tekrar açmayı dene → kilitli (aşırı doz koruması).
4. 2. bölmeyi tetikle ve alma → MISSED alarmı → bakıcı REMOTE UNLOCK → geç alım.
5. Hasta Ünitesi'nin fişini çek → "LINK LOST".

**Yedek:** Canlı demo bozulursa diye tüm senaryoların **demo videosu** önceden çekilir.

**Muhtemel sorular (cevapları hazırlansın):**
- Neden nRF24, neden Wi-Fi değil? (Uno'da Wi-Fi yok, düşük güç, düşük gecikme; ESP32 future work)
- LDR karanlıkta nasıl çalışır? (göreli kalibrasyon, sınırlama)
- Elektrik kesilirse? (EEPROM + RTC pili)
- Mesaj kaybolursa? (ACK + retry + seq + heartbeat)
- MAX30102 ne kadar doğru? (tıbbi değil, eğilim takibi)
- 2 KB SRAM'e nasıl sığdırdınız? (F(), String yok, 16-bit tampon)

---

## 14. Opsiyonel genişletmeler (SADECE hoca onaylarsa)

Teklifte şöyle yazdık: başka kart kullanmamıza izin verilirse
- **ESP32 Bakıcı İstasyonu:** İstasyon Uno yerine ESP32 olur; panel Wi-Fi üzerinden ESP32'de çalışır, PC bağlantısı kalkar. (nRF24 korunabilir ya da Hasta Ünitesi de ESP32 olursa ESP-NOW.)
- **Arduino Nano bileklik:** Hastanın bileğinde üçüncü ünite; nabız ve hareket (MPU6050 ile düşme algılama) ölçer, titreşimli hatırlatma ve acil durum butonu; nRF24 ile istasyona düşme/acil uyarısı gönderir.

Kod bu genişletmelere hazır olsun: `link` katmanı soyut, mesaj tiplerine yeni tür eklemek kolay.

---

## 15. Açık sorular / varsayımlar (ekip teyit etmeli)

1. Hoca revize teklifi onayladı mı? Opsiyonel genişletmeler için cevap ne?
2. Sunum tarihi ve süresi?
3. Raporun formatı/sayfa sınırı hoca tarafından belirtildi mi?
4. Elimizdeki buzzer aktif mi pasif mi? LCD'ler I2C adaptörlü mü?
5. Ses dosyaları İngilizce mi Türkçe mi?
6. Varsayılan doz saatleri 08:00 / 13:00 / 20:00 uygun mu?
7. Kutu: hazır kutu mu, karton mu, 3D baskı mı?
8. Kod GitHub'da mı tutulacak (rapora link)?
9. Tamper uyarısı ve demo modu eklensin mi? (Öneri: evet)

---

## Ek A – Hocaya gönderilen revize teklif (kapsam referansı)

> Subject: Re: COM0454 Project Proposal – Group G3: Revised Proposal – Smart Pill Box with Remote Caregiver Station

**PROJECT TITLE**
Smart Pill Box with Vital Sign Monitoring and Remote Caregiver Station (Smart Health / IoT / Client-Server)

**SYSTEM OVERVIEW**
The system consists of two Arduino Uno units that communicate wirelessly with nRF24L01 modules:
- Unit 1 – Patient Unit: the smart pill box at the patient's bedside. It controls the medication schedule, locks and unlocks the compartments, gives voice reminders, verifies that the dose is taken and measures the patient's vital signs.
- Unit 2 – Caregiver Station: a separate device in another room with an LCD, LEDs, a buzzer and buttons. It shows the patient's status in real time, raises alarms and lets the caregiver respond remotely. It is also connected to a PC over USB, where a Python application stores all data and serves a web dashboard.

**SCENARIO**
1. Scheduling: A DS3231 real-time clock in the Patient Unit keeps the time and the medication schedule. The box has three compartments (morning, noon, evening).
2. Locked compartments: Each compartment lid is locked by its own SG90 servo motor. A lid can only be opened during its dose time window, so the patient cannot take a dose early or take the same dose twice (overdose protection).
3. Voice reminder: When a dose time comes, the related compartment is unlocked, its LED turns on and a DFPlayer Mini module plays a voice message such as "It is time for your morning medicine, compartment 1". The Caregiver Station shows "Dose due".
4. Intake verification: An LDR under each lid detects when the lid is actually opened (the compartment becomes bright). When the correct lid is opened, the voice module asks the patient to place a finger on the vital sign sensor.
5. Vital sign measurement: A MAX30102 sensor measures heart rate and blood oxygen saturation (SpO2). The values are stored together with the dose record. After the lid is closed, the servo locks it again and the dose is recorded as "taken".
6. Missed dose: If the lid is not opened within 30 minutes, the compartment is locked again and the dose is recorded as "missed". The Caregiver Station gives an audible alarm, and the caregiver can press a "remote unlock" button to give the patient a late time window.
7. Abnormal vital signs: If the heart rate or SpO2 is outside safe limits (e.g. heart rate above 120 or below 50 bpm, SpO2 below 92%), an urgent alert is sent to the Caregiver Station.
8. Caregiver interaction: The caregiver acknowledges alerts with a button, can unlock a compartment remotely and can mute the alarm. All messages between the units use acknowledgements and retries, and the Patient Unit sends a heartbeat every 10 seconds; if the heartbeat is lost, the Caregiver Station shows a "connection lost" warning.
9. Dashboard: The Caregiver Station forwards all events to the PC. The Python application stores them in a database and serves a web dashboard with the medication schedule, a weekly adherence table (taken / late / missed), heart rate and SpO2 graphs and an alert log.

**COMPONENTS**
Unit 1 – Patient Unit: Arduino Uno; nRF24L01; DS3231 RTC; MAX30102; 16x2 LCD with I2C adapter; DFPlayer Mini + microSD + small speaker; 3 × SG90 servo motors; 3 × LDR + 3 × 10 kΩ; 3 × LEDs + 330 Ω resistors; external 5V supply for the servos; three-compartment pill box model with hinged lids.
Unit 2 – Caregiver Station: Arduino Uno; nRF24L01; 16x2 LCD with I2C adapter; buzzer; 3 × LEDs (green: OK, yellow: dose due, red: alarm) + 330 Ω resistors; 3 × push buttons (acknowledge, remote unlock, mute); PC with Python (pyserial, Flask, SQLite).

**OPTIONAL**
If we are allowed to use other boards as well, we have also considered two possible extensions: building the Caregiver Station with an ESP32 instead of an Arduino Uno, so that the dashboard runs over Wi-Fi without the need for a PC connection, or adding a wristband based on an Arduino Nano that measures the patient's values, such as heart rate and movement for fall detection.
