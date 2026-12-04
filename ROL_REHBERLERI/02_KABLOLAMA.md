# 02 – Kablolama ve modül testleri (1 kişi)

> Önce `00_GENEL.md`'yi okuyun (pin tablosu ve güç kuralları orada). Takılırsanız Claude'a **bu dosyayı + `00_GENEL.md`'yi** verin. Breadboard fotoğrafı ve Serial Monitor çıktısını ekleyin.
> **Tahmini süre:** 2–3 saat (her adımın sonunda kısa bir test var).

**Claude için bağlam:** Plan B kablolaması. Lehim yok, her şey breadboard + jumper. Hasta Ünitesi'nde 3 SG90 servo (5V 2A adaptör + DC klemens ile ayrı rayda), 3 LED, 3 LDR, 2 buton (parmak D2, düşük SpO₂ D4), 1 potansiyometre (A3), 1 aktif buzzer (D12). İstasyonda 3 buton, 3 LED, aktif buzzer, 16x2 LCD (I2C, PCF8574 kartlı). Hasta Ünitesi'nde de aynı tip bir I2C LCD var (A4/A5, ön panelin sağında). İki Uno SoftwareSerial (D9 RX / D10 TX) ile kablolu bağlı. Test sketch'leri bu dosyada ve `firmware/tests/` klasöründe. Elde **1 normal breadboard** (Hasta kutusunun içinde) ve **2 mini breadboard** (biri Hasta'nın ön panelinde, biri istasyonun üst kapağında) var. İstasyonda normal breadboard yok: butonlar ve buzzer mini breadboard'da, LED dirençleri doğrudan Arduino soketlerinde. Bu bağlantılar rapordaki "Design" bölümüne de birebir yazılacak (`05_RAPOR.md`).

---

## Genel kurallar

- **Kablo takarken Arduino'nun USB'si ve adaptör takılı olmasın.** Bitirince kontrol edip sonra takın.
- Her adımdan sonra o adımın testini çalıştırın. Hepsini bağlayıp en sonda test ederseniz hatayı bulmak saatler sürer.
- Renkler: **kırmızı = 5V, siyah = GND, turuncu = servo rayı +5V (adaptör)**. Diğer renkler sinyal.
- **Büyük breadboard'larda güç rayı bazen ortadan kesiktir** (kırmızı/mavi çizgide boşluk varsa). Öyleyse iki yarıyı kısa bir jumper'la birleştirin.
- **Buton:** butonu breadboard'un ortasındaki kanalın üstüne takın ve **çapraz köşedeki iki bacağı** kullanın. Çapraz bacaklar her zaman "basınca bağlanan" çifttir.
- **LED:** uzun bacak (+, anot) dirence/pine, kısa bacak (düz kenarlı taraf) GND'ye.
- **Kondansatör (470 µF):** uzun bacak +, gövdedeki şeritli taraf −. Ters takılırsa ısınıp patlayabilir.

**Test sketch'lerini yüklemek:**
1. Arduino IDE → **File → Open** → `firmware/tests/<isim>/<isim>.ino`. Klasör yoksa: **File → New**, bu dosyadaki kodu yapıştırın, aynı isimle kaydedin.
2. **Tools → Board → Arduino Uno**, **Tools → Port →** Arduino'nun COM portu.
3. **Upload** (→ ok).
4. **Tools → Serial Monitor**. Sağ altta **9600 baud** ve **Newline** seçili olsun.

Port görünmüyorsa: kablo sadece şarj kablosu olabilir, başka USB kablosu deneyin. Klon Uno (CH340) ise Windows sürücüyü genelde kendi kurar. Kurmazsa "CH340 driver" diye aratıp **WCH'nin kendi sitesinden** indirin.

---

# HASTA ÜNİTESİ

## Adım 1 – Güç rayları (15 dk)

Büyük breadboard'da iki ayrı güç rayı olacak:

| Ray | Nereden beslenir | Kim kullanır |
|---|---|---|
| **Üst ray (lojik)** | Arduino **5V** ve **GND** pinleri | LED'ler, LDR'ler, butonlar, pot, buzzer |
| **Alt ray (servo)** | 5V 2A adaptör → DC klemens | Sadece 3 servo |

1. Arduino **5V** → üst rayın **+** sırası (kırmızı kablo). Arduino **GND** → üst rayın **−** sırası (siyah).
2. DC klemensin vidalarına iki kablo bağlayın: **+ vidasına turuncu/kırmızı**, **− vidasına siyah**. Klemensin üstündeki **+ / −** işaretine bakın. Emin değilseniz okuldaki multimetreyle ölçün: adaptör takılıyken + vidası +5V göstermeli. **Ters bağlanırsa servolar yanar.**
3. Klemens **+** → alt rayın **+** sırası. Klemens **−** → alt rayın **−** sırası.
4. **Üst rayın − sırasını alt rayın − sırasına** bir siyah jumper'la bağlayın (ortak GND).
5. **Üst ve alt rayın + sıralarını ASLA birbirine bağlamayın.** Adaptörün +5V'u Arduino'nun 5V'una gitmez.
6. 470 µF kondansatörü **alt rayın + ve − sıraları arasına** takın (uzun bacak +).
7. Adaptörü şimdilik prize **takmayın** (Adım 6'da takılacak).

## Adım 2 – LED'ler (15 dk)

LED'ler kutunun ön panelinde duracak. Dirençler breadboard'da kalır, LED'lere dişi-erkek jumper ile gidilir.

| LED | Arduino pini | Bağlantı |
|---|---|---|
| LED 1 (sabah) | D7 | D7 → breadboard satırı → **330 Ω** → başka satır → jumper → LED uzun bacak; LED kısa bacak → jumper → üst ray − |
| LED 2 (öğle) | D8 | Aynısı |
| LED 3 (akşam) | **D11** | Aynısı |

330 Ω yoksa 220 Ω de olur. Kutu henüz hazır değilse LED'leri önce doğrudan breadboard'a takıp test edin, sonra kutuya taşıyın.

## Adım 3 – Ön kontrol paneli: butonlar, pot, buzzer (20 dk)

Bunlar kutunun ön yüzündeki **mini breadboard'a** takılır (`01_KUTU.md` Adım 12). Kutu hazır değilse önce masada mini breadboard'a takın.

Mini breadboard'da güç rayı yok. Bir sütunu (aynı yarıdaki 5'li delik grubu) **GND**, birini **5V** yapın: ana breadboard'un üst rayından birer uzun kablo getirin. Delik yetmezse iki sütunu kısa bir jumper'la birleştirin.

| Parça | Bağlantı |
|---|---|
| **Parmak butonu** | Bir bacak → **D2**, çapraz bacak → GND satırı |
| **Düşük SpO₂ butonu** | Bir bacak → **D4**, çapraz bacak → GND satırı |
| **Potansiyometre** (10K) | Sol bacak → 5V satırı, **orta bacak → A3**, sağ bacak → GND satırı |
| **Aktif buzzer** | **+** bacağı (uzun, üstünde + işareti) → **D12** (araya 100 Ω varsa koyun, yoksa direkt), − bacağı → GND satırı |

Butonlar için direnç gerekmez, kodda `INPUT_PULLUP` kullanılıyor.

Kutudan içeri giden kablolar: D2, D4, A3, D12, 5V, GND → **6 uzun kablo** (30 cm E-E).

## Adım 4 – Test: LED, buton, pot, buzzer (10 dk)

Sketch: `firmware/tests/patient_io_test/patient_io_test.ino`

```cpp
// Patient unit I/O test: LEDs chase, buttons, pot, buzzer
const uint8_t LEDS[3] = {7, 8, 11};
const uint8_t BUZZER = 12, BTN_FINGER = 2, BTN_SPO2 = 4, POT = A3;

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) pinMode(LEDS[i], OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(BTN_FINGER, INPUT_PULLUP);
  pinMode(BTN_SPO2, INPUT_PULLUP);
  Serial.println(F("Patient I/O test"));
}

void loop() {
  static uint8_t k = 0;
  for (uint8_t i = 0; i < 3; i++) digitalWrite(LEDS[i], i == k);
  k = (k + 1) % 3;

  bool finger = digitalRead(BTN_FINGER) == LOW;
  bool lowSpo2 = digitalRead(BTN_SPO2) == LOW;
  digitalWrite(BUZZER, finger);      // finger button -> buzzer on
  digitalWrite(13, lowSpo2);         // SpO2 button -> on-board LED on
  int bpm = map(analogRead(POT), 0, 1023, 40, 140);

  Serial.print(F("finger=")); Serial.print(finger);
  Serial.print(F("  lowSpO2=")); Serial.print(lowSpo2);
  Serial.print(F("  pot_bpm=")); Serial.println(bpm);
  delay(400);
}
```

**Beklenen:**
- 3 LED sırayla yanıp söner.
- Parmak butonuna basınca buzzer öter ve `finger=1` yazar.
- SpO₂ butonuna basınca karttaki "L" LED'i yanar ve `lowSpO2=1` yazar.
- Potu çevirince `pot_bpm` 40 ile 140 arasında değişir.

| Sorun | Kontrol |
|---|---|
| Bir LED yanmıyor | LED ters mi (uzun bacak dirence)? Direnç doğru satırda mı? |
| Buton hep 1 ya da hiç değişmiyor | Butonun çapraz bacaklarını kullanın. Buton kanalın üstünde mi? |
| pot_bpm hep 40 ya da hep 140 | Orta bacak A3'e mi? Yan bacaklar 5V ve GND'ye mi? |
| Buzzer hiç ses vermiyor | + bacağı D12'de mi? Buzzer'ın altındaki etiketi çıkardınız mı? |

## Adım 5 – LDR'ler ve test (20 dk)

Her LDR bir **gerilim bölücü**: 5V → LDR → (orta nokta → analog pin) → 10 kΩ → GND.

| LDR | Bağlantı |
|---|---|
| LDR 1 | Üst ray + → LDR bacak 1. LDR bacak 2 → satır X. Satır X → **A0**. Satır X → **10 kΩ** → üst ray − |
| LDR 2 | Aynısı, **A1** |
| LDR 3 | Aynısı, **A2** |

Kutuda LDR'ler ara kattaki deliklerde durur (`01_KUTU.md` Adım 12). Bacaklarına dişi-erkek jumper takıp aşağı indirin, bacakları izole bantla ayırın.

Sketch: `firmware/tests/ldr_test/ldr_test.ino`

```cpp
// LDR test: prints A0..A2. Bright = high value, dark = low value
void setup() { Serial.begin(9600); }

void loop() {
  Serial.print(F("LDR1=")); Serial.print(analogRead(A0));
  Serial.print(F("  LDR2=")); Serial.print(analogRead(A1));
  Serial.print(F("  LDR3=")); Serial.println(analogRead(A2));
  delay(300);
}
```

**Beklenen:** LDR'nin üstünü parmağınızla kapatınca değer belirgin **düşer**, açınca **yükselir**. Kutudayken kapak kapalı ve açık değerlerini not edin ve `04_YAZILIM.md`'deki kalibrasyon tablosuna yazın.

| Sorun | Kontrol |
|---|---|
| Değer hep 0 | LDR'nin 5V bacağı rayda mı? |
| Değer hep ~1023 | 10 kΩ GND'ye gidiyor mu? |
| Açık/kapalı farkı çok az (<100) | Ortam karanlık olabilir. Kapak altı siyah bantlı mı? Işık sızıyor mu? |

## Adım 6 – Servolar (20 dk) – **kutu ekibi bunu bekliyor**

| Servo kablosu | Bağlantı |
|---|---|
| **Kahverengi** | Alt ray (servo) **−** |
| **Kırmızı** | Alt ray (servo) **+** |
| **Turuncu** | Servo 1 → **D3**, Servo 2 → **D5**, Servo 3 → **D6** |

Servo konnektörüne erkek-erkek jumper takarak breadboard'a bağlayın.

1. Arduino'yu USB'ye, **adaptörü prize** takın.
2. Aşağıdaki sketch'i yükleyin. Açılışta **3 servo da 90°'ye gider**. Kollar takılıysa ellerinizi uzak tutun.
3. Kutu ekibi kolları 90°'deyken takar (`01_KUTU.md` Adım 11).
4. Serial Monitor'e yazın: `1 0` → servo 1 sıfıra gider, `2 180`, `3 45` vb. `4 90` hepsini 90'a getirir.

Sketch: `firmware/tests/servo_calib/servo_calib.ino`

```cpp
// Servo calibration: type "<servo 1-3, 4 = all> <angle 0-180>" e.g. "1 45"
#include <Servo.h>

Servo servos[3];
const uint8_t PINS[3] = {3, 5, 6};
char buf[16];
uint8_t len = 0;

void setAngle(uint8_t i, int a) {
  servos[i].write(a);
  Serial.print(F("Servo ")); Serial.print(i + 1);
  Serial.print(F(" -> ")); Serial.println(a);
}

void handle(const char* s) {
  int n, a;
  if (sscanf(s, "%d %d", &n, &a) != 2 || n < 1 || n > 4 || a < 0 || a > 180) {
    Serial.println(F("Format: <servo 1-3 or 4=all> <angle 0-180>, e.g. 1 45"));
    return;
  }
  if (n == 4) { for (uint8_t i = 0; i < 3; i++) setAngle(i, a); }
  else setAngle(n - 1, a);
}

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) { servos[i].attach(PINS[i]); servos[i].write(90); }
  Serial.println(F("All servos at 90. Type e.g. '1 45' (4 = all)."));
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (len) { buf[len] = 0; handle(buf); len = 0; }
    } else if (len < sizeof(buf) - 1) {
      buf[len++] = c;
    }
  }
}
```

**Kalibrasyon (kutu ekibiyle birlikte):** her servo için kapağı tutan açıyı (**LOCK**) ve kapağı tamamen serbest bırakan açıyı (**UNLOCK**) bulun. `04_YAZILIM.md`'deki tabloya yazın. Genelde LOCK ≈ 90, UNLOCK ≈ 0 ya da 180 çıkar.

| Sorun | Kontrol |
|---|---|
| Hiçbir servo dönmüyor | Adaptör takılı mı? Klemens polaritesi doğru mu? Üst ve alt rayın − sıraları bağlı mı? |
| Servo titriyor, Arduino resetleniyor | Servo Arduino 5V'una bağlanmış olabilir. Kırmızı kablo alt rayda (adaptör) olmalı |
| Tek servo dönmüyor | Turuncu kablo doğru pinde mi (D3/D5/D6)? Konnektör ters mi (kahverengi GND'de olmalı)? |
| Servo 0 ya da 180'de zorlanıp vınlıyor | Mekanik sınıra dayanmış. 5–10 derece geri alın (ör. 10 ya da 170) |

---

## Adım 6B – Hasta LCD'si ve test (15 dk)

İkinci I2C LCD hasta kutusunun ön panelinde, sağdaki pencerede durur (`01_KUTU.md` Adım 4 ve 12). İstasyondaki LCD'yle aynı tip (Adım 8'e de bakın).

**Takmadan önce:** I2C kartındaki 2 pinlik **LED jumper'ı** takılı olsun.

| I2C kartının pini | Bağlantı |
|---|---|
| GND | Ana breadboard'un üst rayı **−** (lojik GND) |
| VCC | Ana breadboard'un üst rayı **+** (Arduino 5V). **Servo rayına değil** |
| SDA | **A4** |
| SCL | **A5** |

4 dişi-erkek jumper yeter. Kütüphane kurulu değilse: **Tools → Manage Libraries** → "LiquidCrystal I2C" (yazarı **Frank de Brabander**) → Install.

Sketch: `firmware/tests/patient_lcd_test/patient_lcd_test.ino`. Serial Monitor **9600 baud**.

```cpp
// Patient unit LCD test: shows the simulated pulse (pot on A3) and the two buttons.
// The LCD has a PCF8574 I2C backpack. The sketch finds the address by itself
// (0x27 = PCF8574T chip, 0x3F = PCF8574AT chip) and prints it to the Serial Monitor.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd27(0x27, 16, 2);
LiquidCrystal_I2C lcd3F(0x3F, 16, 2);
LiquidCrystal_I2C *lcd = &lcd27;   // points to the LCD object that answered

const uint8_t FINGER_BTN = 2;
const uint8_t SPO2_BTN = 4;
const uint8_t PULSE_POT = A3;

// Returns true if a device answers at this I2C address
bool i2cFound(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

void setup() {
  Serial.begin(9600);
  pinMode(FINGER_BTN, INPUT_PULLUP);
  pinMode(SPO2_BTN, INPUT_PULLUP);

  Wire.begin();
  if (i2cFound(0x27)) {
    lcd = &lcd27;
    Serial.println(F("LCD found at 0x27"));
  } else if (i2cFound(0x3F)) {
    lcd = &lcd3F;
    Serial.println(F("LCD found at 0x3F"));
  } else {
    Serial.println(F("No LCD found. Check SDA->A4, SCL->A5, VCC->5V, GND."));
  }
  lcd->init();
  lcd->backlight();
  lcd->print(F("G3 Patient LCD"));
}

void loop() {
  int bpm = map(analogRead(PULSE_POT), 0, 1023, 40, 140);
  bool finger = digitalRead(FINGER_BTN) == LOW;
  bool lowSpo2 = digitalRead(SPO2_BTN) == LOW;

  char line[17];   // 16 characters + string terminator
  snprintf(line, sizeof(line), "HR%3d F%d S%d    ", bpm, finger, lowSpo2);
  lcd->setCursor(0, 1);
  lcd->print(line);
  delay(200);
}
```

**Beklenen:**
- Serial Monitor'de `LCD found at 0x27` (ya da `0x3F`).
- LCD'nin ilk satırında `G3 Patient LCD`, ikinci satırda `HR 78 F0 S0` gibi bir yazı.
- Potu çevirince HR 40–140 arasında değişir. Parmak butonuna basınca `F1`, SpO₂ butonuna basınca `S1`.

Yazı yoksa ya da soluksa arkadaki mavi trimpotla **kontrastı şimdi ayarlayın**. Diğer sorunlar için Adım 9'daki tablo (aynı LCD tipi).

# BAKICI İSTASYONU

## Adım 7 – Butonlar, LED'ler, buzzer (25 dk)

İstasyonda normal breadboard yok. Butonlar ve buzzer istasyon kutusunun üst kapağındaki **mini breadboard'da** (`01_KUTU.md` Adım 13), LED dirençleri **doğrudan Arduino'nun soketlerinde**. Kutu hazır değilse önce masada kurun.

**Mini breadboard'u tanıyın:** Üstten bakınca 17 sütun var (soldan sağa 1–17). Ortadaki kanal her sütunu ikiye böler: **üst yarı** ve **alt yarı**. Bir sütunun bir yarısındaki 5 delik içeride birbirine bağlıdır. Mini breadboard'da güç rayı yoktur.

**Yerleşim:**

| Parça | Nereye |
|---|---|
| ACK butonu | Kanalın üstüne, bacakları **2. ve 4. sütunda** |
| UNLOCK butonu | **6. ve 8. sütun** |
| MUTE butonu | **10. ve 12. sütun** |
| Buzzer | Alt yarı: **+ bacağı 14. sütun**, − bacağı **17. sütun** |
| **GND hattı** | 17. sütunun alt ve üst yarısı + 16. sütunun üst yarısı. Kısa jumper'larla birleştirin: **alt 17 ↔ üst 17** ve **üst 17 ↔ üst 16** |

Butonunuzun bacak aralığı farklıysa sütunları kaydırın. Önemli olan her butonun kendi sütunlarında olması ve çapraz bacak kuralı.

**Bağlantılar:**

| Kablo | Nereden → nereye |
|---|---|
| ACK | Arduino **D2** → üst yarı **2. sütun** |
| UNLOCK | Arduino **D3** → üst **6** |
| MUTE | Arduino **D4** → üst **10** |
| Buton GND'leri | Butonların çapraz bacakları: alt **4**, alt **8**, alt **12** → her birinden GND hattına kısa jumper |
| Buzzer | Arduino **D5** → alt **14** |
| GND | Arduino **GND** → GND hattı |
| LED katotları | 3 LED'in kısa bacağı → dişi-erkek jumper → GND hattı |

GND hattında 10 boş delik kalır, 7'si kullanılır (1 Arduino GND + 3 buton + 3 LED).

**LED dirençleri (breadboard'suz):**
1. 330 Ω direncin bir bacağını doğrudan Arduino'nun **D6** soketine takın.
2. Diğer bacağına **dişi-dişi jumper** takın, öbür ucunu **yeşil LED'in uzun bacağına** takın.
3. **D7 → sarı LED**, **D8 → kırmızı LED** için aynısı.
4. D6 ve D7 soketleri yan yana. Dirençlerin bacaklarını birbirinden uzağa bükün, birine izole bant sarın. Değerlerse LED'ler karışır.

LED'ler istasyonun ön panelindeki deliklerde durur. Katot kabloları kutunun içinden üst kapaktaki yarıktan mini breadboard'a çıkar.

**Arduino'nun GND pinleri:** Uno'da 3 GND pini var (ikisi güç başlığında, biri D13'ün yanında). Birini mini breadboard'un GND hattına, birini LCD'ye, birini link kablosuna kullanın.

Üst kapaktaki yarıktan geçecek kablolar: D2, D3, D4, D5, GND ve 3 LED katodu → **8 kablo**.

## Adım 8 – LCD (15–20 dk)

Elimizdeki **iki LCD'nin de arkasında I2C kartı var**: küçük siyah kart, üstünde PCF8574 çipi, mavi trimpot ve 4 pin (**GND, VCC, SDA, SCL**). Biri hasta kutusuna (Adım 6B), biri istasyona takılır. Yedek yok: istasyonunki bozulursa hastadakini sökün, hasta kodu LCD'siz de çalışır.

**Takmadan önce:** I2C kartındaki 2 pinlik **LED jumper'ı** (küçük siyah başlık) takılı olsun. Çıkarsa arka ışık yanmaz.

| I2C kartının pini | Arduino |
|---|---|
| GND | GND (Arduino'nun ikinci GND pini) |
| VCC | 5V |
| SDA | **A4** |
| SCL | **A5** |

Breadboard gerekmez: 4 dişi-erkek jumper ile LCD'den doğrudan Arduino'ya. Kodda `LCD_PARALLEL 0` kalır.

**Adres:** çipin üstünde **PCF8574T** yazıyorsa adres `0x27`, **PCF8574AT** yazıyorsa `0x3F`. Hem Adım 9'daki test hem ana kod ikisini de kendisi dener, elle ayar gerekmez. Test, bulduğu adresi Serial Monitor'e yazar.

Adım 9'da LCD bulunamazsa I2C scanner ile bakın. Sketch: `firmware/tests/i2c_scanner/i2c_scanner.ino`

```cpp
// I2C scanner: prints the address of every I2C device (LCD is usually 0x27 or 0x3F)
#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  uint8_t found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("Found device at 0x"));
      if (addr < 16) Serial.print('0');
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (!found) Serial.println(F("No I2C device. Check SDA->A4, SCL->A5, VCC, GND."));
}

void loop() {}
```

Hiç adres çıkmazsa kablolara bakın: SDA ile SCL yer değiştirmiş olabilir.

**Kütüphane:** Arduino IDE → **Tools → Manage Libraries** → "LiquidCrystal I2C" (yazarı **Frank de Brabander**) → Install.

## Adım 9 – Test: istasyon (10–15 dk)

Sketch: `firmware/tests/station_io_test/station_io_test.ino`. LCD'nin adresini kendisi bulur. Serial Monitor'ü **9600 baud**'da açın.

```cpp
// Caregiver station I/O test: buttons light LEDs + buzzer, LCD shows button states.
// Our LCDs have a PCF8574 I2C backpack. The sketch finds the address by itself
// (0x27 = PCF8574T chip, 0x3F = PCF8574AT chip) and prints it to the Serial Monitor.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd27(0x27, 16, 2);
LiquidCrystal_I2C lcd3F(0x3F, 16, 2);
LiquidCrystal_I2C *lcd = &lcd27;   // points to the LCD object that answered

const uint8_t BTN[3] = {2, 3, 4};   // ACK, UNLOCK, MUTE
const uint8_t LED[3] = {6, 7, 8};   // green, yellow, red
const uint8_t BUZZER = 5;

// Returns true if a device answers at this I2C address
bool i2cFound(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) { pinMode(BTN[i], INPUT_PULLUP); pinMode(LED[i], OUTPUT); }
  pinMode(BUZZER, OUTPUT);

  Wire.begin();
  if (i2cFound(0x27)) {
    lcd = &lcd27;
    Serial.println(F("LCD found at 0x27"));
  } else if (i2cFound(0x3F)) {
    lcd = &lcd3F;
    Serial.println(F("LCD found at 0x3F"));
  } else {
    Serial.println(F("No LCD found. Check SDA->A4, SCL->A5, VCC->5V, GND."));
  }
  lcd->init();
  lcd->backlight();
  lcd->print(F("G3 Station test"));
}

void loop() {
  lcd->setCursor(0, 1);
  bool any = false;
  for (uint8_t i = 0; i < 3; i++) {
    bool pressed = digitalRead(BTN[i]) == LOW;
    digitalWrite(LED[i], pressed);
    lcd->print(pressed ? '1' : '0');
    lcd->print(' ');
    any |= pressed;
  }
  digitalWrite(BUZZER, any);
  delay(50);
}
```

**Beklenen:**
- Serial Monitor'de `LCD found at 0x27` (ya da `0x3F`).
- LCD'nin ilk satırında `G3 Station test` yazar, ikinci satırda `0 0 0`.
- ACK'e basınca yeşil LED yanar, buzzer öter, LCD `1 0 0` gösterir.
- UNLOCK sarı LED'i, MUTE kırmızı LED'i yakar.

**Kontrastı şimdi ayarlayın:** yazı görünmüyorsa ya da soluksa arkadaki mavi trimpotu küçük düz tornavidayla yavaşça çevirin.

İki LCD'den daha net olanı istasyona takın (bakıcının ekranı daha çok yazı gösteriyor).

| Sorun | Kontrol |
|---|---|
| Serial Monitor'de `No LCD found` | SDA → A4, SCL → A5 mi (yer değiştirmiş olabilir)? VCC ve GND takılı mı? I2C scanner ile bakın (Adım 8) |
| LCD ışığı yanıyor ama yazı yok | **Kontrast.** Arkadaki mavi trimpotu tornavidayla çevirin |
| Üst satırda dolu kareler, yazı yok | Kontrast çok yüksek ya da LCD başlatılamadı. Trimpotu çevirin. Olmazsa USB'yi çıkarıp takın |
| Arka ışık hiç yanmıyor | I2C kartındaki LED jumper'ı takılı mı? VCC ve GND? |
| `LiquidCrystal_I2C.h: No such file` | Kütüphane kurulmamış (Adım 8) |
| Derleme hatası `init` | Farklı bir I2C kütüphanesi kurulmuş. Frank de Brabander'ınkini kurun |

---

# İKİ ÜNİTE ARASI

## Adım 10 – Link kablosu ve test (15 dk)

```
Hasta D10 (TX) ───────► İstasyon D9  (RX)
Hasta D9  (RX) ◄─────── İstasyon D10 (TX)
Hasta GND      ──────── İstasyon GND
```

- 3 telin hepsi şart. **GND bağlanmazsa haberleşme çalışmaz.**
- Kutu ile istasyon arası mesafe için 30 cm jumper'ları uç uca ekleyin (erkek-dişi), birleşim yerlerini bantlayın. 3 teli birbirine bantlayıp tek kablo gibi yapın, etiketleyin.

Sketch: `firmware/tests/link_test/link_test.ino`. **İki Arduino'ya da yükleyin.** Hastaya `"PATIENT"`, istasyona `"STATION"` yazarak.

```cpp
// Link test: both units send PING every second and print what they receive
#include <SoftwareSerial.h>

#define NAME "PATIENT"   // on the station board change this to "STATION"

SoftwareSerial link(9, 10);   // RX = D9, TX = D10

void setup() {
  Serial.begin(9600);
  link.begin(9600);
  Serial.println(F("Link test " NAME));
}

void loop() {
  static unsigned long last = 0;
  if (millis() - last > 1000) {
    last = millis();
    link.println(F("PING from " NAME));
  }
  while (link.available()) Serial.write(link.read());
}
```

**Beklenen:** Hasta'nın Serial Monitor'ünde her saniye `PING from STATION`, istasyonunkinde `PING from PATIENT`.

İki Arduino aynı laptopa bağlıysa iki ayrı COM portu olur. Serial Monitor'ü önce birinde, sonra diğerinde açın (IDE 2'de iki pencere açabilirsiniz). Arada bir satırın bozuk gelmesi normal, iki taraf aynı anda gönderiyor.

| Sorun | Kontrol |
|---|---|
| Hiçbir şey gelmiyor | GND bağlı mı? TX ve RX **çapraz** mı (D10 → D9)? |
| Sadece bir yönde geliyor | O yöndeki teli kontrol edin |
| Anlamsız karakterler | İki tarafta da 9600 mü? Kablo çok uzun mu (2 m'den kısa olsun)? |

---

## Adım 11 – Kutuya yerleştirdikten sonra son kontrol (20 dk)

Elektronik kutuya yerleştirildikten sonra (`01_KUTU.md` Adım 14) bütün testleri bir kez daha çalıştırın:

1. Hasta: `patient_io_test` → LED'ler, butonlar, pot, buzzer
1b. Hasta: `patient_lcd_test` → LCD yazıyor, pot ve butonlar ekranda değişiyor
2. Hasta: `ldr_test` → 3 bölmede kapak açık ve kapalı değerlerini not edin
3. Hasta: `servo_calib` → 3 servoda LOCK/UNLOCK açıları
4. İstasyon: `station_io_test`
5. İkisi: `link_test`

Hepsi geçince ana koda geçilir (`04_YAZILIM.md`). **Kalibrasyon değerlerini yazılım sorumlusuna verin.**

## Bitti kontrol listesi

- ☐ Servo rayı ile lojik rayın GND'leri birleşik, + uçları ayrı
- ☐ 470 µF servo rayında, yönü doğru
- ☐ 6 test sketch'i de geçti
- ☐ İki LCD de test edildi (hasta A4/A5, istasyon A4/A5), ikisinin de kontrastı ayarlı
- ☐ Servo LOCK/UNLOCK açıları ve LDR açık/kapalı değerleri `04_YAZILIM.md` tablosuna yazıldı
- ☐ Kutudan çıkan kablolar etiketli (link kablosu, USB, adaptör)
