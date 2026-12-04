# 03 – Proteus devre şeması ve simülasyon (1 kişi)

> Önce `00_GENEL.md`'yi okuyun (pin tablosu orada). Takılırsanız Claude'a **bu dosyayı + `00_GENEL.md`'yi** verin. Proteus ekran görüntüsü ve hata mesajını ekleyin.
> **Tahmini süre:** şema 1–1,5 saat, simülasyon 30–45 dk.

**Claude için bağlam:** Hocaya Proteus şeması ve simülasyonu gösterilecek. Proteus'ta **gerçekte kurulan Plan B devresi** çizilir: iki Arduino Uno, aralarında kablolu SoftwareSerial (D9/D10), Hasta'da 3 servo + 3 LDR + 3 LED + 2 buton + pot + buzzer + 16x2 I2C LCD, İstasyon'da 3 buton + 3 LED + buzzer + 16x2 LCD. RTC, nRF24, MAX30102 ve DFPlayer yok. Labda Arduino Uno için TheEngineeringProjects (TEP) Proteus kütüphanesi kullanıldı. Ana kodun (`firmware/patient_unit`, `firmware/caregiver_station`) derlenmiş `.hex` dosyası Proteus'taki Arduino'lara yüklenir. İstasyon ↔ PC haberleşmesi Proteus'ta **Virtual Terminal** ile yapılır (115200 baud).

---

## Ne teslim edilecek

1. **Proteus simülasyon klasörü** (hocanın istediği ZIP'in parçası): `proteus/G3_SmartPillBox.pdsprj` + `proteus/hex/` içinde iki .hex dosyası. ZIP'te `Proteus_Simulation/` adıyla yer alacak (`05_RAPOR.md`).
2. Raporun **6. Simulation** bölümü için her senaryonun **ekran görüntüsü** ve 2–4 cümlelik açıklaması (liste `05_RAPOR.md` Bölüm 6'da).
3. Sunumda gerekirse canlı açıp gösterebilecek durumda olması.
4. **Ek görev:** Raporun **3. Design** bölümü için Proteus dışı devre çizimi (Tinkercad Circuits). Adımlar `05_RAPOR.md` Bölüm 3.1'de. Proteus şemasını çizdiğiniz için devreyi en iyi siz biliyorsunuz.

---

## Adım 1 – Hazırlık (10 dk)

- Labda kullandığınız Proteus kurulumunu ve **Arduino Uno kütüphanesini** (TEP) kullanın. Arduino'yu labdaki gibi **P** (Pick Devices) penceresinden "Arduino Uno" diye arayıp bulun.
- Proje klasöründe `proteus/` klasörü açın, projeyi **`G3_SmartPillBox.pdsprj`** adıyla oraya kaydedin.
- Şemayı tek sayfada çizecekseniz sol yarı **Hasta Ünitesi**, sağ yarı **Bakıcı İstasyonu** olsun. Her birinin üstüne **Text Script / 2D text** ile başlık yazın.

## Adım 2 – Kullanılacak Proteus parçaları

**P** penceresinde şu anahtar kelimelerle arayın:

| Gerçek parça | Proteus parçası (arama) | Not |
|---|---|---|
| Arduino Uno ×2 | `ARDUINO UNO` (TEP kütüphanesi) | Labdaki model |
| SG90 servo ×3 | `MOTOR-PWMSERVO` | |
| LDR ×3 | `TORCH_LDR` (yoksa `LDR`) | TORCH_LDR'de ışık şiddeti simülasyon sırasında +/− ile değişir |
| 10 kΩ direnç ×3 (LDR), 330 Ω ×6 (LED) | `RES` | Değeri çift tıklayıp yazın |
| LED ×6 | `LED-GREEN`, `LED-YELLOW`, `LED-RED` | Hasta için 3 renk, istasyon yeşil/sarı/kırmızı |
| Buton ×5 | `BUTTON` | |
| Potansiyometre | `POT-HG` | Simülasyonda fareyle çevrilebilir |
| Aktif buzzer ×2 | `BUZZER` | Proteus'taki BUZZER DC ile öter, aktif buzzer gibi |
| 16x2 LCD ×2 | `LM016L` | Hasta ve istasyon |
| LCD'nin I2C kartı ×2 | `PCF8574` | Gerçek LCD'ler I2C. Adım 5 |
| 4,7 kΩ ×4 | `RES` | I2C pull-up (her Arduino'da SDA, SCL) |
| PC bağlantısı | `VIRTUAL TERMINAL` (sol menü → Virtual Instruments) | İstasyon D0/D1'e |
| Güç ve toprak | Sol menü → Terminals → `POWER`, `GROUND` | |

## Adım 3 – Hasta Ünitesi şeması (30 dk)

Bağlantılar `00_GENEL.md`'deki pin tablosuyla **birebir aynı** olmalı.

| Parça | Bağlantı |
|---|---|
| Servo 1 / 2 / 3 | Kontrol ucu → **D3 / D5 / D6**. + ucu POWER, − ucu GROUND |
| LED 1 / 2 / 3 | **D7 / D8 / D11** → 330 Ω → LED anot, LED katot → GROUND |
| LDR 1 / 2 / 3 | POWER → LDR → düğüm → **A0 / A1 / A2**; düğüm → 10 kΩ → GROUND |
| Parmak butonu | **D2** ↔ buton ↔ GROUND |
| Düşük SpO₂ butonu | **D4** ↔ buton ↔ GROUND |
| Potansiyometre | Uçlar POWER ve GROUND, orta uç (wiper) → **A3** |
| Buzzer | **D12** → buzzer + ucu, − ucu → GROUND |
| Link | **D10 (TX)** → İstasyon **D9**; **D9 (RX)** ← İstasyon **D10** |
| LCD (I2C) | İstasyondakinin aynısı (Adım 5): LM016L + PCF8574, SDA/SCL → **A4 / A5**, A0–A2 POWER'a (0x27), 4,7 kΩ pull-up'lar. İki Arduino'nun I2C hatları ayrı, aynı adres sorun değil |

Butonlarda direnç yok, kod `INPUT_PULLUP` kullanıyor.

**Servo ayarı:** Servoya çift tıklayın. Arduino'nun `Servo` kütüphanesi 0°–180° için 544–2400 µs darbe üretir. Servo özelliklerinde minimum darbeyi **0.544 ms**, maksimum darbeyi **2.4 ms** yapın. Proteus'taki açı göstergesi gerçek açıyla birebir uyuşmayabilir. Önemli olan kilit ve açık konumları arasında dönmesi.

**Gerçek devrede olup Proteus'ta çizilmeyenler:** 5V 2A servo adaptörü ve 470 µF kondansatör. Proteus'ta servolar POWER'dan beslenir. Şemaya bir not yazın: *"Servos are powered from an external 5V 2A supply with common ground in the real circuit."*

## Adım 4 – Bakıcı İstasyonu şeması: butonlar, LED'ler, buzzer (15 dk)

| Parça | Bağlantı |
|---|---|
| ACK / UNLOCK / MUTE butonları | **D2 / D3 / D4** ↔ buton ↔ GROUND |
| Buzzer | **D5** → buzzer → GROUND |
| LED yeşil / sarı / kırmızı | **D6 / D7 / D8** → 330 Ω → LED → GROUND |
| Link | **D9 (RX)** ← Hasta D10; **D10 (TX)** → Hasta D9 |
| Virtual Terminal | Terminal **RXD** ← Arduino **D1 (TX)**; Terminal **TXD** → Arduino **D0 (RX)** |

**Virtual Terminal ayarı:** çift tıklayın → **Baud Rate = 115200**, 8 data bit, no parity, 1 stop bit.

## Adım 5 – İstasyon LCD'si (15–20 dk)

Gerçek LCD'lerimiz **I2C kartlı** (PCF8574). Proteus'ta da aynısını çizin: **LM016L + PCF8574**. Simülasyonda LCD boş kalırsa ve bağlantılar doğruysa aşağıdaki yedek yolu kullanın.

### I2C LCD (LM016L + PCF8574)

| PCF8574 pini | Bağlantı |
|---|---|
| SDA / SCL | Arduino **A4 / A5**. Her ikisine de POWER'a giden **4,7 kΩ** pull-up direnç |
| A0, A1, A2 | **Üçü de POWER'a** → adres **0x27** |
| P0 | LCD RS |
| P1 | LCD RW |
| P2 | LCD E |
| P3 | Boş (gerçek kartta arka ışık) |
| P4 / P5 / P6 / P7 | LCD D4 / D5 / D6 / D7 |
| VDD / VSS | POWER / GROUND |

LM016L'nin kendi pinleri: VSS → GROUND, VDD → POWER, VEE → GROUND, D0–D3 boş.

Ana kod açılışta önce `0x27`'yi, cevap yoksa `0x3F`'yi dener. Proteus'ta A0–A2 POWER'da olduğu için `0x27` bulunur. Aynı hex hem Proteus'ta hem gerçek kartta çalışır.

**Hasta LCD'si** de aynı şekilde çizilir (Adım 3). Hasta'da paralel LCD'ye yetecek boş pin yok. I2C simülasyonda çalışmazsa hasta LCD'sini şemada bırakın ama boş kalacağını raporda bir cümleyle yazın: hasta kodu LCD bulamazsa onsuz çalışır.

### Yedek yol: paralel LCD (sadece I2C simülasyonda çalışmazsa)

PCF8574'ü silin, LM016L'yi doğrudan Arduino'ya bağlayın ve istasyon kodunu `LCD_PARALLEL 1` ile ayrıca derleyin. Bu durumda istasyonun iki hex'i olur: paralel olan Proteus'a, normal (I2C) olan gerçek karta. Raporun Simulation bölümüne bunu bir cümleyle yazın.

| LM016L pini | Bağlantı |
|---|---|
| VSS | GROUND |
| VDD | POWER |
| VEE (V0) | GROUND (Proteus'ta kontrast ayarı gerekmez) |
| RS | **D11** |
| RW | GROUND |
| E | **D12** |
| D0–D3 | Boş |
| D4 / D5 / D6 / D7 | **D13 / A0 / A1 / A2** |

## Adım 6 – Şemayı temizleme (10 dk)

- Kabloları düz ve okunur çizin. Çok uzayan bağlantılar için **Terminal → DEFAULT** etiketi (net label) kullanın. İki uca aynı ismi verin, ör. `LINK_P2S`, `LINK_S2P`.
- Her parçanın yanına ne olduğunu yazın: "Servo 1 (Morning)", "LDR 2 (Noon)", "ACK", "Finger button", "Pulse pot".
- Başlık: *"G3 Smart Pill Box – Patient Unit"* ve *"Caregiver Station"*.
- **Design → Electrical Rules Check** çalıştırın, hata kalmasın.
- Ekran görüntüsü alın: **File → Export Graphics** ya da Print Screen.

---

## Adım 7 – Ana kodu .hex olarak almak (10 dk)

Ana kodlar hazır: `firmware/patient_unit/` ve `firmware/caregiver_station/`.

1. Arduino IDE'de `firmware/patient_unit/patient_unit.ino`'yu açın.
2. **Proteus için `config.h` ayarları:** `config.h`'deki yorumları okuyun. Proteus için demo modu açık olsun (kısaltılmış süreler). İstasyonda `LCD_PARALLEL 0` kalır (I2C çizdiyseniz). Sadece Adım 5'teki paralel yedek yolu kullandıysanız `1` yapıp Proteus için ayrıca derleyin.
3. **Tools → Board → Arduino Uno**.
4. **Sketch → Export Compiled Binary** (Ctrl+Alt+S).
5. Oluşan dosya: sketch klasöründe `build/arduino.avr.uno/patient_unit.ino.hex`. **`with_bootloader` olmayanı** kullanın.
6. Aynısını `caregiver_station` için yapın.
7. İki `.hex`'i Proteus proje klasörünün `hex/` alt klasörüne kopyalayın. Sketch klasöründe oluşan `build/` klasörünü sonra silin, ZIP'teki `Arduino_Sketch/` içine girmesin.

## Adım 8 – Simülasyon (20–30 dk)

1. Hasta Arduino'suna çift tıklayın → **Program File** → `patient_unit.ino.hex`. **Clock Frequency 16MHz** olsun.
2. İstasyon Arduino'suna `caregiver_station.ino.hex`.
3. **LDR'ler düşük ışıkta** (kapak kapalı) olsun, sonra simülasyonu başlatın (sol alttaki ▶). Hasta Ünitesi açılışta bu değeri "kapalı" diye kaydeder.
4. Virtual Terminal penceresi açılır (açılmazsa **Debug → Virtual Terminal**). Terminale tıklayıp şu komutları yazın, her birinden sonra **Enter**:

| Komut | Ne olur |
|---|---|
| (ilk birkaç saniye) | Terminalde `{"type":"BOOT",...}`, sonra `{"type":"LINK","status":"OK"}`. İstasyon LCD `LINK OK    --:--`, hasta LCD `--:--    Link OK` |
| `CMD TIME 1796000000` | İki ünitenin saati ayarlanır, hasta LCD 2 sn `Clock set` |
| `CMD STATUS` | İstasyon `{"type":"STATUS",...}` satırı döner |
| `CMD DEMO 1` | **Bölme 1 doz zamanı:** servo 1 açılır, LED 1 yanar, buzzer öter. Hasta LCD `Morning medicine` / `Open lid 1  0:59`, istasyon LCD `Morning: DUE`, sarı LED |
| LDR 1'in ışığını artırın (TORCH_LDR'de +) | Kapak açıldı sayılır: hasta LCD `Place finger on` / `the sensor` |
| Parmak butonuna (D2) basılı tutun, potu çevirin, 5 sn | Nabız ölçülür: `Measuring... 3s`, sonra `HR 78 SpO2 98%` / `Close the lid` |
| LDR 1'in ışığını azaltın | 1 sn sonra kapak kapandı sayılır → servo kilitler → istasyon `Morning: TAKEN` |
| `CMD DEMO 2`, hiçbir şey yapmayın | 1 dk sonra (simülasyon yavaşsa daha uzun) MISSED → istasyon `Noon: MISSED!`, kırmızı LED + buzzer |
| UNLOCK butonuna basın | Bölme 2 tekrar açılır (geç alım), istasyon `Noon: LATE` |
| `CMD DEMO 3`, kapağı açın, potu sonuna çevirip ölçün | İstasyon `VITAL! HR140 S98` gibi, acil buzzer. ACK ile susar |
| `CMD RESET` | Her şey başa döner (3 bölme LOCKED) |

Komutların tam listesi ve ekranda çıkan JSON satırları `04_YAZILIM.md`'de.

5. Her adımın **ekran görüntüsünü** alın (Win + Shift + S). Rapordaki Şekil 6.1–6.8 listesine göre adlandırıp ortak klasöre (`proteus_ss/`) atın. Görüntüde ilgili parça (servo, LED, LCD, Virtual Terminal) okunur olsun, gerekirse yakınlaştırın.

**Not:** Proteus'ta iki Arduino + servolar simülasyonu yavaşlatabilir. Sağ alttaki CPU yükü %100'e yakınsa zamanlar gerçekten uzun sürer, bu normal.

## Adım 9 – Kaydetme ve gösterime hazırlık (5 dk)

- Projeyi `proteus/` klasörüne kaydedin. `.hex` dosyalarını da `proteus/hex/` klasörüne kopyalayın ve Arduino'ların **Program File** ayarını bu kopyalara gösterin. Proje başka bilgisayarda (hocanınkinde) açılınca hex yolu bozulmasın.
- Kontrol: `proteus/` klasörünü başka bir yere kopyalayıp oradan açın, simülasyon hex'leri bulabiliyor mu?
- Sunumda göstermek için: projeyi açın → simülasyonu başlatın → `CMD TIME ...` → `CMD DEMO 1`. 1–2 dakikalık prova yapın.

---

## Sık sorunlar

| Sorun | Çözüm |
|---|---|
| Arduino Uno parçası bulunamıyor | TEP kütüphane dosyalarının (`.LIB`, `.IDX`) Proteus'un `LIBRARY` klasöründe olduğunu kontrol edin. Labda kullandığınız bilgisayardaki kurulumu kopyalayın |
| Simülasyon başlarken "No program file" | Arduino'ya .hex atanmamış (Adım 8) |
| Virtual Terminal'de anlamsız karakterler | Terminal baud'u 115200 değil |
| Virtual Terminal'e yazıyorum ama tepki yok | Terminal TXD → Arduino D0 bağlı mı? Terminale tıklayıp odakladınız mı? |
| LCD boş | A0–A2 POWER'da mı (0x27)? SDA/SCL'de 4,7 kΩ pull-up var mı? P0–P7 → RS/RW/E/D4–D7 sırası doğru mu? Olmazsa Adım 5'teki paralel yedek yol (kod `LCD_PARALLEL 1` ile) |
| Servo hiç dönmüyor | Kontrol ucu doğru pinde mi? Darbe ayarı (Adım 3) |
| Link çalışmıyor, istasyonda "LINK LOST" | D10 → D9 çapraz mı? İki Arduino'ya doğru hex'ler mi atandı? |
| LDR açılıp kapanınca bir şey olmuyor | TORCH_LDR'nin ışığını daha çok değiştirin. Ana kod açılışta kapalı değeri kalibre eder, simülasyon başladığında LDR'ler "kapalı" (düşük ışık) konumunda olsun |
