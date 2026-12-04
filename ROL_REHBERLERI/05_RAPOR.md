# 05 – Rapor ve ZIP teslimi (herkes katkı verir, 1 kişi birleştirir)

> Önce `00_GENEL.md`'yi okuyun. Takılırsanız Claude'a **bu dosyayı + `00_GENEL.md`'yi** verin. Hangi bölümü yazdığınızı söyleyin, elinizdeki fotoğrafları ve metni ekleyin.
> **Rapor 50 puan.** Son teslim **7 Aralık Pazartesi 23:55, CATS**. Geç teslim kabul edilmiyor. **Hedef: Pazar akşamı rapor bitmiş, Pazartesi 20:00'ye kadar yüklenmiş olsun.**

**Claude için bağlam:** Rapor İngilizce. Bölümler hocanın duyurusunda sabit ve sırası değişmez: Cover, 1 Introduction, 2 Components, 3 Design, 4 Code (Sketch), 5 Demo, 6 Simulation. **Introduction'dan Simulation'a kadar her bölüm numaralı ve yeni sayfada başlar.** Her tablo ve şeklin numaralı ve amacını anlatan bir açıklaması (caption) olmalı. Biçim grubun lab raporlarıyla aynı (şablon `Downloads/G3_Lab5.docx`): İKÜ logolu kapak, Times New Roman gövde, kod Consolas/Courier, şekil altında italik açıklama. Proje Plan B ile yapıldı (kablolu link, simüle vitaller, yazılım saati). Pin bağlantıları `00_GENEL.md`'deki tabloyla aynı.

---

## Kim neyi hazırlar

| Bölüm | Hazırlayan | Ne zaman | Kaynak |
|---|---|---|---|
| Kapak | Rapor sorumlusu | Pazar | Lab raporu kapağı |
| 1 Introduction | Sunumda 1. konuşan kişi | Pazar | `README.md` Bölüm 2–3, `PLAN_B.md` Bölüm 1 |
| 2 Components | Kablolama sorumlusu | Cumartesi | Aşağıdaki hazır tablo |
| 3 Design (şekil) | Proteus sorumlusu | Cumartesi | Tinkercad çizimi, aşağıda |
| 3 Design (metin) | Kablolama sorumlusu | Cumartesi | Aşağıdaki hazır bağlantı cümleleri |
| 4 Code | Yazılım sorumlusu | Pazar | `firmware/` ve `dashboard/` dosyaları |
| 5 Demo | Yazılım sorumlusu + kutu ekibi | Cumartesi (fotoğraf), Pazar (metin) | Aşağıdaki fotoğraf listesi |
| 6 Simulation | Proteus sorumlusu | Cumartesi (ekran görüntüsü), Pazar (metin) | `03_PROTEUS.md` |
| Birleştirme, biçim, PDF, ZIP | Rapor sorumlusu: ______ | Pazar–Pazartesi | Bu dosya |

**Ortak klasör:** Bir Google Drive (ya da WhatsApp grubunda tek bir klasör) açın: `G3_Rapor_Malzeme/` altında `demo_foto/`, `proteus_ss/`, `tinkercad/`, `metinler/`. Herkes ürettiğini oraya atar. Dosya adları açıklayıcı olsun: `S1_a_due.jpg`, `S3_b_unlock.jpg`.

---

## Biçim kuralları (hocanın şartları + lab raporu stili)

- **Her bölüm yeni sayfada başlar.** Word'de her bölüm başlığından önce **Ekle → Sayfa Sonu** (Ctrl+Enter).
- **Bölümler numaralı:** `1. Introduction`, `2. Components`, `3. Design`, `4. Code (Sketch)`, `5. Demo`, `6. Simulation`. Alt başlıklar `3.1`, `3.2`...
- **Her tablonun üstünde, her şeklin altında numaralı açıklama.** Numara bölüme göre: `Table 2.1 – ...`, `Figure 3.1 – ...`, `Figure 5.4 – ...`. Açıklama şeklin **neyi göstermek için** konduğunu söylesin.
  - Kötü: *"Figure 5.2 – Photo"*
  - İyi: *"Figure 5.2 – Scenario 1: compartment 1 unlocked at dose time, LED 1 on and the station LCD showing 'Morning: DUE'"*
- Yazı tipi ve kapak lab raporlarındaki gibi. Kod Consolas, 8–9 punto, tek satır aralığı.
- Sayfa numarası olsun. Sonda **PDF olarak kaydedin**.

---

## Kapak

Hocanın istediği her şey kapakta olmalı:
- Üniversite logosu (İKÜ)
- Fakülte ve bölüm (lab raporu kapağından kopyalayın)
- Ders kodu ve adı: **COM0454 Embedded Systems**
- Proje adı: **Smart Pill Box with Vital Sign Monitoring and Remote Caregiver Station**
- Grup: **G3**
- **Tüm öğrencilerin numarası ve adı** (grup listesindeki herkes)
- Danışman: **Assist. Prof. Dr. Visam Elmasry**
- Tarih: **7 December 2026**
- Dönem: Fall 2026/2027

---

## 1. Introduction (~1 sayfa)

Projenin tam açıklaması, amacı ve hedefi. Şunları anlatın:
- **Problem:** yaşlı ve kronik hastalar ilaçlarını unutur, yanlış saatte ya da iki kez alır; bakıcı uzaktan takip edemez.
- **Çözüm:** iki Arduino Uno'lu sistem. Hasta Ünitesi (3 bölmeli, servo kilitli ilaç kutusu) + Bakıcı İstasyonu (LCD, LED, buzzer, butonlar) + PC paneli.
- **Senaryo:** doz saati → kilit açılır + uyarı → kapak açılır (LDR) → vital ölçüm → kapak kapanır → TAKEN. Zamanında alınmazsa MISSED → istasyon alarmı → uzaktan kilit açma. Anormal vital, tamper ve bağlantı kopması uyarıları.
- **Hedefler:** aşırı doz koruması (kapak sadece kendi zamanında açılır), alım doğrulama, bakıcının gerçek zamanlı takibi.
- **Kapsam notu (Plan B):** tedarik sorunu yüzünden nRF24L01 yerine kablolu seri hat, MAX30102 yerine potansiyometre + buton ile vital simülasyonu, DS3231 yerine PC'den senkronlanan yazılım saati, DFPlayer yerine buzzer + PC'den sesli mesaj. Protokol ve durum makinesi kablosuz tasarımla aynı. Bunu dürüstçe yazın, hoca sunumda da duyacak.

Claude'a `README.md` + `PLAN_B.md`'yi verip "Introduction bölümünü yaz" diyebilirsiniz. Çıkan metni kendi cümlelerinizle düzeltin.

---

## 2. Components (tablo)

Hazır tablo. **Kullandığınız gerçek adetlere göre kontrol edin** (ör. buzzer için 100 Ω kullandıysanız ekleyin).

*Table 2.1 – Components used in the Patient Unit and the Caregiver Station, with quantities and purpose*

| Component | Quantity | Used in / purpose |
|---|---|---|
| Arduino Uno R3 | 2 | Patient Unit controller, Caregiver Station controller |
| SG90 micro servo motor | 3 | Lid locks of the three compartments |
| LDR (photoresistor) | 3 | Detecting that a compartment lid is opened |
| 10 kΩ resistor | 3 | LDR voltage dividers |
| 5 mm LED | 6 | 3 compartment indicators (Patient Unit); green / yellow / red status (Station) |
| 330 Ω resistor | 6 | LED current limiting |
| Push button | 5 | Finger and low-SpO₂ buttons (Patient Unit); ACK, remote unlock and mute (Station) |
| 10 kΩ potentiometer | 1 | Simulated heart rate input (Patient Unit) |
| 5 V active buzzer (TMB12A05) | 2 | Dose reminder beeps (Patient Unit); alarms (Station) |
| 16×2 LCD with PCF8574 I2C adapter | 2 | Patient Unit prompts and vital readings; Caregiver Station display |
| 470 µF 16 V electrolytic capacitor | 1 | Servo supply decoupling |
| 5 V 2 A DC adapter + DC jack screw terminal | 1 | External power for the servos |
| Breadboard | 1 | Patient Unit main circuit |
| Mini breadboard | 2 | Patient Unit front control panel; Station buttons |
| Jumper wires (M-M, M-F, F-F) | ~70 | Connections, 3-wire link cable between the units |
| USB cable | 2 | Programming and power; Station ↔ PC |
| 5 mm foam board enclosure | 2 boxes | Pill box with three hinged lids; Station box |
| PC (Python, Flask, pyserial) | 1 | Dashboard: event log, voice messages, demo commands |

İsterseniz yanına bir **"Software tools"** tablosu da ekleyin (*Table 2.2*): Arduino IDE 2, Proteus 8, Tinkercad Circuits, Python 3 + Flask + pyserial.

---

## 3. Design

### 3.1 Devre şekli (Proteus DEĞİL) – Tinkercad Circuits

Hoca **Proteus dışında** bir devre çizimi istiyor. Ücretsiz ve tarayıcıda çalışan **Tinkercad Circuits** kullanın (Proteus sorumlusu, 1–1,5 saat).

1. **tinkercad.com** → giriş yapın → **Circuits → Create new Circuit**.
2. Sağdaki **Components** listesinde "All"u seçip arayın:

| Gerçek parça | Tinkercad'deki adı |
|---|---|
| Arduino Uno | Arduino Uno R3 (2 adet) |
| SG90 | Micro Servo |
| LDR | Photoresistor |
| Direnç | Resistor (değerini 10 kΩ / 330 Ω yapın) |
| LED | LED (rengini seçin) |
| Buton | Pushbutton |
| Pot | Potentiometer |
| Buzzer | Piezo |
| LCD | LCD 16 x 2 (I2C) |
| Breadboard | Breadboard (normal) ve Breadboard Mini |
| Servo adaptörü | Power Supply (5 V'a ayarlayın) |
| Kondansatör | Polarized Capacitor (470 µF) |

3. `00_GENEL.md`'deki pin tablosuna göre bağlayın. Kablo renkleri: kırmızı 5V, siyah GND, sinyaller farklı renk. Kabloya tıklayıp renk seçilir.
4. Gerçek yerleşime benzer olsun: Hasta Ünitesi'nde normal breadboard + ön panel mini breadboard, istasyonda mini breadboard.
5. Ekran görüntüsü: iki ünite için ayrı ayrı yakın çekim (**Win + Shift + S**). Gerekirse bir de ikisi birlikte (link kablosu görünsün).

Şekiller:
- *Figure 3.1 – Full hardware circuit of the Patient Unit (breadboard view)*
- *Figure 3.2 – Full hardware circuit of the Caregiver Station*
- *Figure 3.3 – Wired serial link and common ground between the two units* (isteğe bağlı)

### 3.2 Bağlantıların açıklaması (hazır metin)

Hoca her parçanın nereye bağlandığını tek tek yazmanızı istiyor (örneği: *"Arduino's digital pin 4 is connected to the left leg of the 330 Ohm resistor..."*). Aşağıdaki metin pin tablosundan hazırlandı. **Gerçek kurulumla karşılaştırıp düzeltin** (özellikle buzzer direnci).

**Patient Unit**
- **Power:** The 5V and GND pins of the Arduino are connected to the upper power rails (+ and −) of the breadboard (logic rail). The 5 V 2 A adapter is connected through a DC jack screw terminal to the lower power rails (servo rail). The negative rail of the servo supply is connected to the Arduino ground so that both supplies share a common ground; the +5 V of the adapter is not connected to the Arduino 5V pin. A 470 µF capacitor is connected across the servo rail with its positive leg on +5 V.
- **Servos:** The brown wire of each SG90 servo is connected to the servo rail ground and the red wire to the servo rail +5 V. The orange signal wires of Servo 1 (morning), Servo 2 (noon) and Servo 3 (evening) are connected to digital pins 3, 5 and 6.
- **LEDs:** Digital pins 7, 8 and 11 are each connected to one leg of a 330 Ω resistor. The other leg of each resistor is connected to the anode (long leg) of LED 1 (morning), LED 2 (noon) and LED 3 (evening). The cathodes of the LEDs are connected to GND.
- **LDRs:** One leg of each LDR is connected to +5 V. The other leg of LDR 1, LDR 2 and LDR 3 is connected to analog pins A0, A1 and A2 and, at the same point, to one leg of a 10 kΩ resistor whose other leg is connected to GND (voltage divider).
- **Finger button:** One leg of the finger button is connected to digital pin 2 and the diagonally opposite leg to GND. The internal pull-up resistor of pin 2 is enabled in software.
- **Low-SpO₂ button:** One leg is connected to digital pin 4 and the diagonally opposite leg to GND (internal pull-up).
- **Potentiometer:** The two outer legs are connected to +5 V and GND, and the middle leg (wiper) is connected to analog pin A3.
- **Buzzer:** The positive leg of the active buzzer is connected to digital pin 12 and the negative leg to GND.
- **LCD (I2C):** VCC of the LCD's I2C adapter is connected to the +5 V logic rail, GND to the ground rail, SDA to analog pin A4 and SCL to analog pin A5.
- **Link:** Digital pin 10 (software serial TX) is connected to digital pin 9 of the Station, digital pin 9 (RX) is connected to digital pin 10 of the Station, and the GND of the Patient Unit is connected to the GND of the Station.
- **USB:** The Arduino is powered over USB.

**Caregiver Station**
- **Buttons:** One leg of the ACK, REMOTE UNLOCK and MUTE buttons is connected to digital pins 2, 3 and 4; the diagonally opposite legs are connected to GND (internal pull-ups).
- **Buzzer:** The positive leg of the active buzzer is connected to digital pin 5 and the negative leg to GND.
- **LEDs:** Digital pins 6, 7 and 8 are each connected to one leg of a 330 Ω resistor; the other legs are connected to the anodes of the green, yellow and red LEDs. The cathodes are connected to GND.
- **LCD (I2C):** VCC of the I2C adapter is connected to 5V, GND to GND, SDA to analog pin A4 and SCL to analog pin A5.
- **Link:** Digital pin 9 (RX) ← Patient Unit pin 10, digital pin 10 (TX) → Patient Unit pin 9, common GND.
- **PC:** The Station is connected to the PC over USB (115200 baud) for the dashboard.

İsterseniz pin tablolarını da tablo olarak ekleyin (*Table 3.1 – Pin assignment of the Patient Unit*, *Table 3.2 – Pin assignment of the Caregiver Station*).

---

## 4. Code (Sketch)

- Projenin **tam kodu**: `firmware/patient_unit/` ve `firmware/caregiver_station/` içindeki **bütün dosyalar** (`.ino`, `config.h` ve diğer `.h/.cpp`). PC paneli de projenin parçası, onun dosyalarını da ekleyin.
- Bölümün başına 3–4 cümlelik bir giriş yazın: kod modüllere bölündü, her ünitenin kendi `config.h`'si var, iki ünitenin ortak kullandığı 5 modül iki klasörde aynı kopya olarak duruyor (Arduino IDE bir sketch klasörünün dışındaki dosyayı derlemiyor). Ortak dosyaları **bir kez** koyun.
- Her dosya kendi alt başlığıyla, bu sırayla (`.h` ve `.cpp` aynı alt başlıkta, önce `.h`). Toplam ~2900 satır, 8 puntoda ~35 sayfa:

| Alt başlık | Dosya | Ne yapar (alt başlığın altına bir cümle) |
|---|---|---|
| 4.1 Patient Unit – main sketch | `patient_unit.ino` | setup/loop, istasyondan gelen komutlar, heartbeat |
| 4.2 Patient Unit – configuration | `config.h` | pinler, servo açıları, süreler, alarm sınırları |
| 4.3 Patient Unit – dose state machine | `dose_fsm.h/.cpp` | her bölmenin LOCKED → DUE → OPENED → MEASURING → TAKEN / MISSED akışı |
| 4.4 Patient Unit – hardware drivers | `hardware.h/.cpp` | servo kilitleri, LDR kapak algılama, vital simülatörü, LED, sesli mesaj |
| 4.5 Patient Unit – LCD screens | `display.h/.cpp` | hasta LCD'sinde ne yazacağı |
| 4.6 Patient Unit – clock and schedule | `schedule.h/.cpp` | yazılım saati, doz saatleri, EEPROM |
| 4.7 Shared – message format | `protocol.h` | iki ünite arasındaki 14 baytlık mesaj ve mesaj tipleri |
| 4.8 Shared – reliable link | `link.h/.cpp` | çerçeve, checksum, ACK, tekrar gönderme |
| 4.9 Shared – command parser | `cmd_parser.h/.cpp` | `CMD ...` satırlarını çözer |
| 4.10 Shared – LCD driver | `lcd_panel.h/.cpp` | I2C LCD, adres bulma |
| 4.11 Shared – beeper | `beeper.h/.cpp` | engellemeyen bip desenleri |
| 4.12 Caregiver Station – main sketch | `caregiver_station.ino` | Hasta'dan gelen mesajlar, butonlar, istasyon LCD'si, PC komutları |
| 4.13 Caregiver Station – configuration | `config.h` | pinler ve süreler |
| 4.14 Caregiver Station – alarms | `alarms.h/.cpp` | LED ve buzzer davranışı, ACK, MUTE |
| 4.15 Caregiver Station – PC bridge | `pc_bridge.h/.cpp` | PC'ye JSON satırları |
| 4.16 Dashboard – web server | `dashboard/app.py` | Flask sunucusu ve API |
| 4.17 Dashboard – serial bridge | `dashboard/serial_bridge.py` | istasyonla seri haberleşme, alarmlar, saat senkronu |
| 4.18 Dashboard – database | `dashboard/db.py` | SQLite: olaylar, uyarılar, uyum tablosu |
| 4.19 Dashboard – web page | `templates/index.html`, `static/app.js` | sayfa, grafikler, sesli mesajlar. `style.css` sadece görünüm, koymayabilirsiniz |
- Kodu Word'e **Consolas 8–9 punto** ile yapıştırın. Satırlar kaymasın diye sayfayı gerekirse yatay yapmayın, puntoyu küçültün.
- Hoca **açıklayıcı yorum** istiyor. Ana kod yorumlu yazılıyor. Yorum eksik bir yer görürseniz Claude'a o dosyayı verip "bu kodu hocanın anlayacağı şekilde İngilizce yorumla, mantığı değiştirme" deyin. Sonra kodu **tekrar derleyip yükleyin**, rapordaki kod ile ZIP'teki kod aynı olsun.
- Test sketch'leri (`firmware/tests/`) isteğe bağlı. Koyacaksanız en sona `4.x Module test sketches` olarak.

---

## 5. Demo (gerçek devrenin fotoğrafları)

Hoca **tüm senaryoları gösteren birden fazla fotoğraf** ve **her senaryo için tam açıklama** istiyor. Fotoğraflar Cumartesi senaryo testleri sırasında çekilir (`04_YAZILIM.md` Adım 7). Bir kişi sadece fotoğrafçı olsun.

**Fotoğraf kuralları:**
- Gün ışığı ya da iyi aydınlatma, flaş yok (LCD parlar).
- Yatay çekin. Her senaryoda **bir geniş** (kutu + istasyon birlikte) ve **bir yakın** (LCD, LED, açık kapak) kare.
- Her karede ne olduğu anlaşılsın: açık kapak, yanan LED, LCD yazısı okunur olsun.
- Panel (tarayıcı) ekran görüntülerini de alın.

| Şekil | Senaryo | Ne görünmeli |
|---|---|---|
| 5.1 | Genel görünüm | Kutu + istasyon + laptop, link kablosu |
| 5.2 | Kutunun içi | Alt kattaki breadboard ve Uno, servo şeridi (servo plakası açık) |
| 5.3 | **S1 Normal alım – DUE** | Bölme 1 kilidi açık, LED 1 yanık, hasta LCD'si "Morning medicine / Open lid 1  0:45", istasyon LCD "Morning: DUE", sarı LED |
| 5.4 | S1 – ölçüm | Kapak açık, parmak butonuna basılıyor, hasta LCD'si "Measuring... 3s / HR  78 bpm" |
| 5.5 | S1 – TAKEN | Kapak kapalı ve kilitli, hasta LCD'si "Dose taken / Thank you!", istasyon LCD "Morning: TAKEN" (ya da "HR 78  SpO2 98%"), yeşil LED |
| 5.6 | S1 – panel | Panelin tamamı: Morning kartı "Taken", Last measurement, grafik (ekran görüntüsü) |
| 5.7 | **S2 Aşırı doz koruması** | Kilitli kapağı açmaya çalışırken servo kolu kapağı tutuyor |
| 5.8 | **S3 Kaçırılan doz** | Hasta LCD'si "Missed dose 2 / Caregiver called", istasyon LCD "Noon: MISSED!", kırmızı LED |
| 5.9 | S3 – uzaktan açma | UNLOCK'a basılıyor, bölme 2 kilidi açık, hasta LCD'si "Caregiver unlock", istasyon "Noon: LATE" |
| 5.10 | S3 – geç alım | İstasyon LCD "Noon: LATE OK", panelde Noon kartı "Taken late" |
| 5.11 | **S4 Anormal vital** | Pot 130 bpm'e çevrilmiş, istasyon LCD "VITAL! HR131 S98", kırmızı LED. Panelde Alerts ve grafikteki kırmızı nokta |
| 5.12 | **S5 Bağlantı kopması** | Link kablosu çıkarılmış, istasyon LCD "LINK LOST! 14:05 / Check link cable", hasta LCD'si "14:05 Link lost!" |
| 5.13 | **S6 Tamper** | Kilitli kapak zorlanmış, hasta LCD'si "Lid 1 is locked / Not time yet!", istasyon LCD "TAMPER! Morning" |
| 5.14 | Panel – uyum tablosu | Weekly adherence ve Event log (ekran görüntüsü, bütün senaryolardan sonra) |

Saat, geri sayım ve nabız değerleri sizde farklı olur, açıklamalara gördüğünüzü yazın. Beklenen yazıların tamamı `04_YAZILIM.md` Adım 7 tablosunda.

**Her senaryo için açıklama (5.x alt başlıkları):** 4–6 cümle. Ne yapıldı → sistem ne yaptı (Hasta Ünitesi, İstasyon, panel) → neden önemli. Örnek başlangıç:
> *5.1 Scenario 1 – Normal dose intake. The demo command for compartment 1 was sent from the dashboard ("Demo: due now"). The Patient Unit unlocked compartment 1 by turning Servo 1 to its unlock angle, turned on LED 1, played three short beeps and showed "Morning medicine" with a countdown on its LCD, while the Caregiver Station displayed "Morning: DUE" and turned on its yellow LED (Figure 5.3). ...*

---

## 6. Simulation (Proteus)

Proteus sorumlusu `03_PROTEUS.md` Adım 8'de her senaryonun ekran görüntüsünü alır.

| Şekil | Ne görünmeli |
|---|---|
| 6.1 | İki ünitenin tam Proteus şeması (simülasyon durmuşken, okunur yakınlıkta) |
| 6.2 | Simülasyon başladı, Virtual Terminal'de heartbeat satırları, LCD "LINK OK" |
| 6.3 | `CMD DEMO 1` sonrası: servo 1 açık, LED 1 yanık, LCD "Morning: DUE" |
| 6.4 | LDR ışığı artırıldı + parmak butonu: ölçüm |
| 6.5 | LDR ışığı azaltıldı: TAKEN, servo kilitli |
| 6.6 | `CMD DEMO 2` + süre doldu: MISSED, kırmızı LED |
| 6.7 | UNLOCK butonu: bölme 2 açık |
| 6.8 | Pot 130+ bpm: vital uyarısı |

Her şekil için 2–4 cümle açıklama: hangi komut/girdi verildi, devre ne yaptı.

---

## ZIP teslimi (Pazartesi, en geç 20:00)

Tek dosya: **`G3_SmartPillBox.zip`** (RAR da olur). İçi:

```
G3_SmartPillBox.zip
├── G3_Project_Report.pdf
├── Arduino_Sketch/
│   ├── patient_unit/          (patient_unit.ino, config.h, diğer .h/.cpp)
│   ├── caregiver_station/     (caregiver_station.ino, config.h, ...)
│   ├── dashboard/             (app.py, serial_bridge.py, db.py, requirements.txt, templates/, static/; pillbox.db ve __pycache__ olmadan)
│   └── tests/                 (isteğe bağlı)
└── Proteus_Simulation/
    ├── G3_SmartPillBox.pdsprj
    └── hex/                   (patient_unit.ino.hex, caregiver_station.ino.hex)
```

**Yüklemeden önce kontrol:**
- ☐ Raporda kapak + 6 bölüm var, her bölüm yeni sayfada, numaralı
- ☐ Her tablo/şeklin numaralı açıklaması var, metinde şekillere atıf var ("Figure 5.3")
- ☐ Kapakta grup listesindeki herkesin adı ve numarası var
- ☐ Rapordaki kod ile `Arduino_Sketch/` klasöründeki kod aynı
- ☐ ZIP'i başka bir klasöre açıp: `.ino` dosyaları Arduino IDE'de derleniyor, `.pdsprj` Proteus'ta açılıyor ve hex dosyaları bulunuyor
- ☐ Dosya boyutu CATS sınırını aşmıyor (fotoğraflar raporda çok büyükse Word'de **Resimleri Sıkıştır**)
- ☐ **CATS'e yüklendi ve yüklenen dosya tekrar indirilip açıldı**

**CATS'e bir kişi yükler**, yükledikten sonra ekran görüntüsünü gruba atar.
