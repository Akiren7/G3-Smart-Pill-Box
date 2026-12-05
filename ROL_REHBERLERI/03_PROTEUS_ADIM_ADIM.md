# 03 – Proteus: adım adım şema ve simülasyon (1 kişi)

> `03_PROTEUS.md`'nin güncellenmiş ve genişletilmiş hali. Önce `00_GENEL.md`'yi okuyun (pin tablosu orada). Takılırsanız Claude'a **bu dosyayı + `00_GENEL.md`'yi** verin, Proteus ekran görüntüsünü ve hata mesajını ekleyin.
> **Tahmini süre:** şema 1–1,5 saat, simülasyon ve ekran görüntüleri 30–45 dk.

**Claude için bağlam:** Proteus 8.13 + TheEngineeringProjects (TEP) Arduino kütüphanesi (`ArduinoTEP.LIB/.IDX`, parça adı "Arduino Uno R3"). Hex dosyaları `firmware/patient_unit` ve `firmware/caregiver_station` kodundan derlendi (`DEMO_MODE 1`, `LCD_PARALLEL 0`), `proteus/hex/` klasöründe. Hasta ünitesinde parmak ve düşük SpO₂ girişleri simülasyonda `SW-SPST` anahtar, link hattında kopma testi için bir `SW-SPST` var. Her iki Arduino'nun D0/D1'ine birer Virtual Terminal (115200) bağlı. Kodun satır okuyucusu CR ve LF'yi kabul ediyor, LCD sürücüsünde I2C zaman aşımı var.

---

## 0. Hazırlık (5 dk)

**Hex dosyaları** repo kökündeki `proteus\hex\` klasöründe:
- `patient_unit.ino.hex` → Hasta Arduino'su
- `caregiver_station.ino.hex` → İstasyon Arduino'su

İkisi de **demo modunda** derlendi: doz penceresi 1 dakika. Klasör sizde yoksa hex'leri `03_PROTEUS.md` Adım 7'deki gibi kendiniz üretin ya da Claude'dan isteyin.

**Başka bir bilgisayarda çalışacaksanız** o bilgisayarda `ArduinoTEP.LIB` ve `ArduinoTEP.IDX` dosyaları Proteus'un `DATA\LIBRARY` klasöründe olmalı.

**Yeni proje** (Proteus → New Project):
1. Name: `G3_SmartPillBox`, Path: repo kökündeki `proteus` klasörü
2. Schematic: **Landscape A3** şablonu. İki ünite olduğu için büyük sayfa gerekiyor
3. PCB: **Do not create a PCB layout**
4. Firmware: **No Firmware Project**. Önemli: hex dosyasını kendimiz yükleyeceğiz
5. Finish

---

## 1. Parçaları seçin (P tuşu → Pick Devices)

Keywords kutusuna aşağıdaki adları yazıp çift tıklayın, parça soldaki listeye eklenir.

| Arama | Adet | Ne için |
|---|---|---|
| `Arduino Uno` → **Arduino Uno R3** (TEP) | 2 | Hasta ve istasyon |
| `MOTOR-PWMSERVO` | 3 | SG90 servolar |
| `TORCH_LDR` | 3 | LDR'ler. Simülasyonda lambayla ışık değiştirilebiliyor |
| `RES` | 13 | 3 × 10 kΩ (LDR), 6 × 330 Ω (LED), 4 × 4,7 kΩ (I2C pull-up) |
| `LED-YELLOW` | 3 | Hasta LED'leri |
| `LED-GREEN`, `LED-YELLOW`, `LED-RED` | 1'er | İstasyon LED'leri |
| `BUTTON` | 3 | İstasyon: ACK, UNLOCK, MUTE |
| `SW-SPST` | 3 | Hasta: parmak ve düşük SpO₂ "butonları" + link kopma testi |
| `POT-HG` | 1 | Nabız potansiyometresi |
| `BUZZER` | 2 | Hasta ve istasyon |
| `LM016L` | 2 | 16×2 LCD'ler |
| `PCF8574` | 2 | LCD'lerin I2C kartı |

Bunlar Pick Devices'ta bulunmaz:
- **Virtual Terminal (2 adet):** sol araç çubuğu → **Virtual Instruments Mode** → VIRTUAL TERMINAL
- **POWER ve GROUND:** sol araç çubuğu → **Terminals Mode**

**Hasta ünitesinde neden SW-SPST?** Kod, ölçüm için parmak butonunun **5 saniye boyunca basılı** kalmasını bekliyor. Simülasyon yavaş çalıştığı için bu süre gerçekte 15–20 saniyeyi bulabilir, fareyle o kadar basılı tutmak zor. Aç-kapa anahtar, basılı tutulan bir butonla aynı işi görür. Raporda bunu bir cümleyle belirtin.

---

## 2. Sayfa düzeni

- **Sol yarı Hasta Ünitesi, sağ yarı Bakıcı İstasyonu.** Her birinin üstüne başlık yazın: 2D Graphics Text Mode → *"G3 Smart Pill Box – Patient Unit"* ve *"Caregiver Station"*.
- **Uzak bağlantılar için kablo çekmek yerine net etiketi kullanın:** pinden kısa bir kablo çizin, **Wire Label Mode (LBL)** ile isim verin. Aynı ismi taşıyan kablolar birbirine bağlı sayılır. Örnek: `LINK_P2S`, `LINK_S2P`.
- **Proteus'ta bütün GROUND terminalleri tek bir nettir.** İki ünite arasındaki ortak GND kendiliğinden oluşur, ayrıca kablo çekmenize gerek yok. Bütün POWER terminalleri de aynı +5V netine bağlıdır.

---

## 3. Hasta Ünitesi bağlantıları (Arduino #1)

| Parça | Bağlantı |
|---|---|
| **Servo 1 / 2 / 3** | Kontrol ucu → **D3 / D5 / D6**. + ucu POWER, − ucu GROUND |
| **LED 1 / 2 / 3** | **D7 / D8 / D11** → 330 Ω → LED'in üçgen tarafı (anot). Çizgi tarafı (katot) → GROUND |
| **LDR 1 / 2 / 3** | POWER → TORCH_LDR → düğüm → **A0 / A1 / A2**. Aynı düğüm → 10 kΩ → GROUND |
| **Parmak "butonu"** (SW-SPST) | **D2** → anahtar → GROUND |
| **Düşük SpO₂ "butonu"** (SW-SPST) | **D4** → anahtar → GROUND |
| **Nabız potu** (POT-HG) | Yan uçlar POWER ve GROUND, orta uç (ok) → **A3** |
| **Buzzer** | **D12** → buzzer + ucu, − ucu → GROUND |
| **LCD** | Bölüm 5'teki gibi: SDA → **A4**, SCL → **A5** |
| **Link** | **D10** → SW-SPST → `LINK_P2S` etiketi. **D9** ← `LINK_S2P` etiketi |
| **Virtual Terminal** | Terminal **RXD** ← **D1**, terminal **TXD** → **D0** |

Butonlarda direnç yok, kod dahili pull-up (`INPUT_PULLUP`) kullanıyor.

Link hattındaki SW-SPST, kablonun çekilmesini (S5 senaryosu) simüle etmek için. Kapalıyken normal kablo gibi davranır.

Hasta ünitesindeki Virtual Terminal `03_PROTEUS.md`'de yok, ama eklemenizi öneririz. Bu terminalde şunlar görünür:
- Durum geçişleri, ör. `[FSM] Morning: LOCKED -> DUE`
- Sesli mesaj metinleri, ör. `[AUDIO] It is time for your morning medicine...`
- LDR kalibrasyon değerleri

Simulation bölümündeki ekran görüntüleri bu sayede çok daha açıklayıcı olur.

Şemaya şu notu yazın: *"In the real circuit the servos are powered from an external 5 V 2 A supply with a 470 µF capacitor and common ground."*

---

## 4. Bakıcı İstasyonu bağlantıları (Arduino #2)

| Parça | Bağlantı |
|---|---|
| **ACK / UNLOCK / MUTE** (BUTTON) | **D2 / D3 / D4** → buton → GROUND |
| **Buzzer** | **D5** → + ucu, − ucu → GROUND |
| **LED yeşil / sarı / kırmızı** | **D6 / D7 / D8** → 330 Ω → LED → GROUND |
| **Link** | **D9** ← `LINK_P2S`, **D10** → `LINK_S2P` |
| **LCD** | Bölüm 5'teki gibi: SDA → **A4**, SCL → **A5** |
| **Virtual Terminal** | Terminal **RXD** ← **D1**, terminal **TXD** → **D0** |

Bu terminal PC panelinin yerini tutar. `CMD ...` komutları buraya yazılır.

---

## 5. LCD'ler (iki ünitede de aynı, 15–20 dk)

**PCF8574 bağlantıları:**

| PCF8574 pini | Bağlantı |
|---|---|
| SDA | Arduino **A4**, ayrıca 4,7 kΩ → POWER |
| SCL | Arduino **A5**, ayrıca 4,7 kΩ → POWER |
| A0, A1, A2 | Üçü de **POWER**. Adres 0x27 olur, kod bu adresi arıyor |
| P0 / P1 / P2 | LM016L'nin **RS / RW / E** pinleri |
| P3 | Boş (gerçek kartta arka ışığa gidiyor) |
| P4 / P5 / P6 / P7 | LM016L'nin **D4 / D5 / D6 / D7** pinleri |

**LM016L'nin kendi pinleri:** VSS → GROUND, VDD → POWER, VEE → GROUND. D0–D3 boş kalır.

Notlar:
- PCF8574'ün VDD/VSS pinleri görünmüyorsa gizli güç pinleridir, Proteus onları otomatik bağlar.
- Her Arduino'nun I2C hattı ayrı. İki LCD'nin aynı adresi (0x27) kullanması sorun değil.

---

## 6. Parça ayarları (çift tıklayınca açılan pencere)

| Parça | Ayar |
|---|---|
| **Hasta Arduino'su** | Program File → `proteus\hex\patient_unit.ino.hex`, Clock 16 MHz |
| **İstasyon Arduino'su** | Program File → `proteus\hex\caregiver_station.ino.hex`, Clock 16 MHz |
| **3 servo** | Minimum pulse **0.544m**, Maximum pulse **2.4m** (Arduino'nun Servo kütüphanesinin değerleri) |
| **2 Virtual Terminal** | Baud Rate **115200**, 8 data bit, no parity, 1 stop bit |
| **Buzzer'lar** | Çalışma gerilimi (Operating Voltage) ayarı varsa **5V** yapın |
| **Dirençler** | Değerleri tek tek yazın: 10k, 330, 4.7k |

Hex dosyalarını karıştırmayın: hasta hex'i istasyona yüklenirse istasyonda sürekli "LINK LOST" görürsünüz.

Proteus servo açısını genelde −90° ile +90° arasında gösterir. Kodun kilit açısı (90°) ekranda **0°**, açık konumu (0°) **−90°** olarak görünür. Bu normal.

---

## 7. Temizlik ve kaydetme (10 dk)

- Her parçanın yanına adını yazın: "Servo 1 (Morning)", "LDR 2 (Noon)", "Finger switch", "Pulse pot", "Link switch (unplug test)" gibi.
- **Electrical Rule Check** çalıştırın: Tools menüsünde, bazı sürümlerde Design menüsünde. Hata kalmasın.
- **Kaydedin (Ctrl+S).** İki mikrodenetleyicili simülasyonlarda Proteus zaman zaman donabilir, sık kaydedin.
- Simülasyon durmuşken bütün şemanın ekran görüntüsünü alın: **Şekil 6.1**.

---

## 8. Simülasyon (30–45 dk)

Sol alttaki **▶** ile başlatın. Virtual Terminal pencereleri açılmazsa **Debug → Virtual Terminal**. Yazmadan önce terminal penceresine tıklayın. Yazdığınızı görmek için terminale sağ tıklayıp **Echo Typed Characters**'ı açın.

**Süreler simülasyon zamanıyla işler.** İşlemci yükü %100'e yakınsa her şey gerçek zamandan daha yavaş akar. Alttaki simülasyon saatine bakın.

| # | Ne yapın | Ne görmelisiniz | Şekil |
|---|---|---|---|
| A | Başlatır başlatmaz **3 LDR'nin ışığını en düşüğe** indirin (lambanın yanındaki oklarla) | Hasta terminali: `=== G3 Smart Pill Box - Patient Unit ===` ve `[LDR] ... closed value` satırları | |
| B | ~1 dk bekleyin, sonra **hasta terminaline** `CMD STATUS` yazın | Her bölme için `LDR x (closed y, closed)` satırı. x ile y birbirine yakınsa hazırsınız | |
| C | Bekleyin | İstasyon terminali: `{"type":"BOOT",...}`, `{"type":"LINK","status":"OK"}`. İstasyon LCD'si `LINK OK    --:--`, hasta LCD'si `--:--    Link OK` | **6.2** |
| D | **İstasyon terminaline** `CMD TIME <sayı>` (sayıyı aşağıdaki komutla bulun) | Hasta LCD'si 2 sn `Clock set` | |
| E | `CMD DEMO 1` | Servo 1 açılır, LED 1 yanar, buzzer öter. Hasta LCD'si `Morning medicine` / `Open lid 1  0:59`. İstasyon `Morning: DUE`, sarı LED. Hasta terminalinde `[AUDIO]` mesajı | **6.3** |
| F | LDR 1'in ışığını en yükseğe çıkarın | Hasta LCD'si `Place finger on` / `the sensor` | |
| G | Parmak anahtarını kapatın, potu ortaya getirin, 5 sn bekleyin, anahtarı açın | `Measuring... 4s`, sonra `HR 78 SpO2 98%` / `Close the lid` (nabız sizde farklı çıkabilir) | **6.4** |
| H | LDR 1'in ışığını en düşüğe indirin | 1 sn sonra servo kilitler. Hasta LCD'si `Dose taken` / `Thank you!`. İstasyon `Morning: TAKEN`, yeşil LED | **6.5** |
| I | 2 sn'den fazla bekleyip LDR 1'i tekrar en yükseğe çıkarın (**S2 + S6**) | Hasta LCD'si `Lid 1 is locked` / `Not time yet!`. İstasyon `TAMPER! Morning`, kırmızı LED + buzzer. Sonra LDR 1'i indirip **ACK**'e basın | **6.6** |
| J | `CMD DEMO 2` yazın, hiçbir şeye dokunmayın, ~1 dk bekleyin (**S3**) | 20 sn'de bir hatırlatma bipi. Sonra hasta LCD'si `Missed dose 2` / `Caregiver called`. İstasyon `Noon: MISSED!`, kırmızı LED yanıp söner + buzzer | **6.7** |
| K | **ACK**, sonra **UNLOCK** | Buzzer susar, servo 2 açılır. Hasta LCD'si `Caregiver unlock`. İstasyon `Noon: LATE` | **6.8** |
| L | LDR 2'yi yükseltin, parmak anahtarıyla 5 sn ölçün, LDR 2'yi indirin | İstasyon `Noon: LATE OK` | |
| M | `CMD DEMO 3` → LDR 3'ü yükseltin → **potu sonuna çevirin** → 5 sn ölçün (**S4**) | İstasyon `VITAL! HR140 S98` gibi bir yazı, hızlı (acil) buzzer. **ACK** ile susar. Sonra LDR 3'ü indirin | **6.9** |
| N | Link anahtarını açın, ~30 sn bekleyin (**S5**) | İstasyon `LINK LOST!` / `Check link cable`. Hasta LCD'si `Link lost!`. Anahtarı kapatınca birkaç saniyede `LINK OK` | **6.10** |
| O | `CMD RESET` | 3 bölme kilitli duruma döner | |

D adımındaki sayıyı PowerShell'de bulun (Türkiye saati):

```powershell
python -c "import time; print(int(time.time()) + 3*3600)"
```

M adımına alternatif: potu değiştirmek yerine ölçüm sırasında SpO₂ anahtarını kapatın. Bu durumda istasyonda `... S89` yazar.

**Ekran görüntüsü (Win + Shift + S):** Her karede ilgili parçalar okunur olsun: servo, LED, LCD yazısı ve terminal satırları. Gerekirse yakınlaştırın. Dosya adları şekil numarasıyla olsun (`6_3_demo1.png` gibi) ve ortak klasördeki `proteus_ss/` altına gitsin.

**Rapor için değişiklik:** `05_RAPOR.md`'deki Simulation listesi 6.1–6.8'di. Bu sırayla 6.1–6.10 oldu ve hocanın istediği "her senaryo" artık simülasyonda da var: tamper (6.6) ve link kopması (6.10) eklendi.

| Şekil | Ne görünmeli |
|---|---|
| 6.1 | İki ünitenin tam Proteus şeması (simülasyon durmuşken) |
| 6.2 | Simülasyon başladı: terminalde BOOT ve LINK satırları, LCD'lerde "LINK OK" |
| 6.3 | `CMD DEMO 1`: servo 1 açık, LED 1 yanık, istasyon "Morning: DUE" |
| 6.4 | LDR 1 aydınlık + parmak anahtarı: ölçüm ve sonucu |
| 6.5 | LDR 1 karanlık: TAKEN, servo kilitli |
| 6.6 | Kilitli bölmede LDR 1 aydınlık: TAMPER uyarısı (aşırı doz koruması) |
| 6.7 | `CMD DEMO 2` + süre doldu: MISSED, kırmızı LED |
| 6.8 | ACK + UNLOCK: bölme 2 açık, "Noon: LATE" |
| 6.9 | Pot sonuna kadar: VITAL uyarısı |
| 6.10 | Link anahtarı açık: LINK LOST |

---

## 9. Kaydetme ve teslim (5 dk)

- Proje `proteus\` klasöründe, hex'ler `proteus\hex\` klasöründe olsun.
- **Taşınabilirlik testi:** `proteus` klasörünü başka bir yere kopyalayıp oradan açın ve simülasyonu başlatın. Hex bulunamazsa Program File yolunu yeniden gösterin ve tekrar kaydedin.
- ZIP'te `Proteus_Simulation/` altına girecekler: `G3_SmartPillBox.pdsprj` ve `hex/`. `.pdsbak` ve `Last Loaded ...` dosyalarını koymayın.
- Sunumda göstermek için 1 dakikalık bir prova yapın: aç → ▶ → `CMD TIME ...` → `CMD DEMO 1`.

---

## 10. Sık sorunlar

| Sorun | Çözüm |
|---|---|
| "Arduino Uno R3" listede yok | TEP kütüphanesi eksik: `ArduinoTEP.LIB/.IDX` → Proteus `DATA\LIBRARY` |
| Başlarken "No program file" | Arduino'ya hex atanmamış (Bölüm 6) |
| Terminalde anlamsız karakterler | Terminalin baud'u 115200 değil |
| Yazıyorum ama tepki yok | Terminale tıkladınız mı? TXD → D0 bağlı mı? Satır `CMD` ile başlamalı. Büyük/küçük harf fark etmez |
| LCD boş | A0–A2 POWER'da mı? SDA/SCL'de 4,7 kΩ pull-up var mı? P0–P7 sırası doğru mu? Olmazsa paralel LCD'li bir istasyon hex'i derlenebilir (`03_PROTEUS.md` Adım 5'teki yedek yol) |
| Servo dönmüyor | Kontrol ucu doğru pinde mi? Pulse ayarları yapıldı mı? Kod servoya her harekette sadece 0,7 sn sinyal gönderiyor, servo sonra son açısında kalıyor. Bu normal |
| Kapak açıldı ama hiçbir şey olmuyor | Hasta terminalinde `CMD STATUS` ile LDR değerlerine bakın. Işığı daha çok artırın: açık sayılması için kapalı değerin 100–150 üstüne çıkması gerekiyor (`config.h`'de `LDR_OPEN_DELTA`) |
| Ölçüm başlamıyor | Parmak anahtarı 5 sn (simülasyon zamanı) kapalı kalmalı, kapak da açık olmalı |
| İstasyonda sürekli `LINK LOST` | Link anahtarı açık mı? Etiketler (`LINK_P2S`, `LINK_S2P`) doğru pinlerde mi? Hex'ler doğru Arduino'larda mı? |
| Simülasyon çok yavaş | İki mikrodenetleyici ile normal. Süreler simülasyon saatine göre işler |
