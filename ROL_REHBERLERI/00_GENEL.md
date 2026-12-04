# G3 Smart Pill Box: ekip rehberi (Plan B)

> COM0454 Embedded Systems, Grup G3.
> **Teslim (rapor + kod + Proteus, tek ZIP):** 7 Aralık 2026 Pazartesi **23:55**, CATS üzerinden. Geç ya da e-postayla teslim **kabul edilmiyor**.
> **Sunum:** 8 Aralık 2026 Salı, 11:00–16:00 arası grubun saatinde (hocanın "Group presentations.pdf" dosyasına bakın), 2. kat B koridoru PC lab'larından birinde, **15 dakika**.
>
> Bu klasördeki dosyalar ekipteki her rolün adım adım ne yapacağını anlatır. Önce bu dosyayı okuyun, sonra kendi rolünüzün dosyasına geçin.

| Dosya | Rol | Kişi |
|---|---|---|
| `00_GENEL.md` | Herkes: teslim ve sunum kuralları, takvim, ortak pin tablosu, malzemeler | herkes |
| `01_KUTU.md` | Kutu ekibi: kesim, yapıştırma, menteşe, servo/LED/LDR montajı | 2 kişi |
| `02_KABLOLAMA.md` | Kablolama ve modül testleri (test sketch'leri içinde) | 1 kişi |
| `03_PROTEUS.md` | Proteus devre şeması ve simülasyon | 1 kişi |
| `04_YAZILIM.md` | Ana kodu yükleme, kalibrasyon, PC paneli, senaryo testleri ve fotoğrafları, demo provası | 1–2 kişi (kablolama ve Proteus bitince) |
| `05_RAPOR.md` | Rapor (50 puan): bölümler, şekiller, kim neyi yazacak, ZIP teslimi | herkes, 1 kişi birleştirir |

---

## Claude ile nasıl kullanılır

Takıldığınızda Claude'a şunları verin:
1. **Bu dosyayı (`00_GENEL.md`)** ve **kendi rol dosyanızı**. İkisini birlikte yükleyin, çünkü pin tablosu ve kurallar burada.
2. Hangi adımda olduğunuzu ve ne olduğunu yazın. Mümkünse fotoğraf ekleyin (breadboard, kutu, Serial Monitor çıktısı, hata mesajı).

Örnek ilk mesaj:
> "Ben kablolama rolündeyim. Ekteki 00_GENEL.md ve 02_KABLOLAMA.md'yi oku. Adım 5'teki servo testinde 2. servo hiç dönmüyor, diğerleri dönüyor. Breadboard fotoğrafı ekte."

**Claude için bağlam (Claude bunu okusun):**
- Proje **Plan B** ile yapılıyor. nRF24L01, MAX30102, DS3231 ve DFPlayer **yok**. Yerlerine: kablolu seri hat (SoftwareSerial D9/D10), potansiyometre + butonlarla simüle nabız/SpO₂, yazılım saati (PC'den senkron), buzzer bipleri + sesli mesajlar PC panelinden.
- **Teslim:** tek ZIP içinde **proje raporu + Arduino sketch klasörü + Proteus simülasyon klasörü**, 7 Ara 23:55, CATS. Rapor İngilizce, bölümleri hocanın duyurusunda sabit (`05_RAPOR.md`). Demo videosu istenmiyor.
- **Not:** 50 puan rapor, 50 puan sunum + demo. Sunumda **her üye sırayla konuşmak zorunda**. Sunuma gelmeyen üye 0 alır.
- **Breadboard:** 1 normal breadboard (Hasta Ünitesi'nde) + 2 mini breadboard (biri Hasta'nın ön panelinde, biri istasyonun üst kapağında). İstasyonda normal breadboard yok.
- **Pinler bu dosyadaki tabloda sabittir.** Tek bir kişinin pin değiştirmesi diğer rollerin dosyalarını ve raporu bozar. Pin değişikliği gerekiyorsa önce ekibe söylenmeli ve tablo güncellenmeli.
- Tüm projenin ayrıntılı kaynak belgesi `README.md`, Plan B ayrıntıları `PLAN_B.md` (ikisi de proje klasöründe).
- Kod kuralları: `delay()` yok (test sketch'leri hariç), `String` yok, sabit metinler `F("...")` ile, kod ve yorumlar İngilizce. Hoca kodda **açıklayıcı yorum** istiyor.

---

## Hocanın duyurusu: ne isteniyor (özet)

**1. Rapor (50 puan):** Kapak + 6 numaralı bölüm (Introduction, Components, Design, Code, Demo, Simulation). Her bölüm **yeni sayfada başlar**, her tablo ve şeklin **numaralı açıklaması** (caption) olur. Ayrıntı: `05_RAPOR.md`.

**2. Teslim:** Rapor + Arduino sketch klasörü + Proteus simülasyon klasörü **tek RAR/ZIP**. **7 Aralık Pazartesi 23:55, CATS.** Geç teslim yok.

**3. Sunum (50 puan):** 8 Aralık Salı, 15 dakika.
- Saatinizden **10 dk önce** orada olun.
- Hoca grup üyelerinin isimlerini ve proje başlığını okuyunca başlar.
- **1. öğrenci başlar, 2. devam eder, ...** Herkes konuşur. Birinin süresi biterse hoca sözü direkt bir sonrakine verir.
- İçerik: **projenin özeti + kullanılan araçlar + kısa bir demo.** Net ve kısa olun.
- Sonra hoca **en fazla 5 dk** soru sorabilir.
- Bitince lab'dan hemen çıkılır, dışarıda bekleyenler sessiz olmalı.

**4. Not:** Proje dönem notunun %20'si.

---

## Takvim

| Gün | Ne yapılır |
|---|---|
| **Cuma 4 Ara (bugün)** | Kutu, kablolama, Proteus şeması. Ana kod gelince yükleme ve kalibrasyon |
| **Cumartesi 5 Ara** | Montaj, senaryo testleri (`04_YAZILIM.md` Adım 7) ve **her senaryonun fotoğrafları**, Proteus simülasyon ekran görüntüleri, Tinkercad devre çizimi (rapor için) |
| **Pazar 6 Ara** | Rapor bölümleri (herkes kendi kısmı, `05_RAPOR.md`), sunum provası |
| **Pazartesi 7 Ara** | Rapor birleştirme, son kontrol, ZIP. **CATS'e en geç 20:00'de yükleyin**, 23:55'i beklemeyin |
| **Salı 8 Ara** | Sunum. 10 dk erken orada olun |

### Bugünün akışı (4 kişi)

| Zaman | Kutu ekibi (2) | Kablolama (1) | Proteus (1) |
|---|---|---|---|
| **0–3 saat** | `01_KUTU.md` Adım 0–8: çizim, kesim, delikler, gövde montajı | `02_KABLOLAMA.md` Adım 1–10: güç, LED, buton/pot/buzzer, LDR, servo, istasyon, LCD, link + her adımda test sketch'i | `03_PROTEUS.md` Adım 1–6: iki ünitenin şeması |
| **3–5 saat** | Adım 9–13: kapaklar, menteşe, servo montajı (servolar 90°'deyken), istasyon kutusu | `04_YAZILIM.md`: ana kodu yükleme, kalibrasyon | Adım 7–9: hex yükleyip simülasyon, ekran görüntüleri |
| **5–6 saat** | Herkes: elektroniği kutuya yerleştirme (`01_KUTU.md` Adım 14, `02_KABLOLAMA.md` Adım 11), `04_YAZILIM.md`'deki senaryolar ve prova | | |

**Bağımlılıklar (kim kime ne verir):**
- **Kablolama → Kutu:** Servoları kutuya takmadan önce servo test sketch'iyle **90°'ye** getirilmiş olmalı (`02_KABLOLAMA.md` Adım 6). Kutu ekibi kolu (horn) bu konumda takar.
- **Kutu → Kablolama:** Kutunun alt katı bitince breadboard ve Uno içeri yerleşir. Kablolar kutuya göre uzatılır.
- **Ana kod → Yazılım ve Proteus:** Ana kodlar (`firmware/` ve `dashboard/` klasörleri) Claude tarafından yazılıyor. Gelene kadar `02_KABLOLAMA.md`'deki test sketch'leriyle ilerleyin. Proteus şeması koddan bağımsız çizilebilir, simülasyon kod gelince yapılır.
- **Herkes → Rapor:** Fotoğraflar, ekran görüntüleri ve kalibrasyon değerleri rapora girecek. Çektiğiniz her şeyi ortak klasöre atın (`05_RAPOR.md` "Ortak klasör").

---

## Ortak pin tablosu (tek kaynak)

### Hasta Ünitesi (Arduino 1, kutunun içinde)

| Pin | Bağlantı | Not |
|---|---|---|
| D0 / D1 | USB | Debug mesajları (Serial Monitor) |
| **D2** | **Parmak butonu** → GND | Basılı tutmak = "parmak sensörde" |
| **D3** | Servo 1 (sabah) sinyal (turuncu) | |
| **D4** | **Düşük SpO₂ butonu** → GND | Ölçüm sırasında basılıysa SpO₂ %89 |
| **D5** | Servo 2 (öğle) sinyal | |
| **D6** | Servo 3 (akşam) sinyal | |
| **D7** | LED 1 (sabah) + 330 Ω | |
| **D8** | LED 2 (öğle) + 330 Ω | |
| **D9** | Link RX ← İstasyon D10 | SoftwareSerial |
| **D10** | Link TX → İstasyon D9 | SoftwareSerial |
| **D11** | LED 3 (akşam) + 330 Ω | |
| **D12** | Buzzer + ucu (araya 100 Ω varsa) | Aktif buzzer |
| D13 | Kart üstü LED | Heartbeat göstergesi, harici bağlantı yok |
| **A0 / A1 / A2** | LDR 1 / 2 / 3 | 5V – LDR – A0 – 10 kΩ – GND |
| **A3** | Potansiyometre orta ucu | Yan uçlar 5V ve GND. Nabız 40–140 bpm |
| **A4 / A5** | **Hasta LCD'si** SDA / SCL (I2C) | LCD'nin VCC/GND'si ana breadboard'un lojik rayına. Adres 0x27 ya da 0x3F, kod kendisi bulur |
| **GND** | İstasyon GND'si + servo adaptörünün GND'si | **İkisi de şart** |

### Bakıcı İstasyonu (Arduino 2, PC'ye USB ile bağlı)

| Pin | Bağlantı | Not |
|---|---|---|
| D0 / D1 | USB → PC paneli | |
| **D2 / D3 / D4** | ACK / REMOTE UNLOCK / MUTE butonları → GND | |
| **D5** | Buzzer + ucu (araya 100 Ω varsa) | |
| **D6 / D7 / D8** | LED yeşil / sarı / kırmızı + 330 Ω | Direnç doğrudan Arduino soketine takılır (`02_KABLOLAMA.md` Adım 7) |
| **D9** | Link RX ← Hasta D10 | |
| **D10** | Link TX → Hasta D9 | |
| **LCD (I2C)** | SDA → **A4**, SCL → **A5**, VCC → 5V, GND → GND | Breadboard'suz, 4 kabloyla doğrudan. Adres 0x27 ya da 0x3F, kod ikisini de dener. D11–D13, A0–A2 boş |

### Link kablosu (iki Arduino arası, 3 tel)

```
Hasta D10 (TX) ───────► İstasyon D9  (RX)
Hasta D9  (RX) ◄─────── İstasyon D10 (TX)
Hasta GND      ──────── İstasyon GND
```

### Güç kuralları
- **Hasta Arduino'su** USB'den beslenir (laptop ya da telefon şarjı).
- **Servolar** 5V 2A adaptörden beslenir: adaptör → DC klemens → breadboard'un ayrı bir güç rayı.
- **Adaptörün GND'si Arduino GND'sine bağlanır. Adaptörün +5V'u Arduino'nun 5V pinine BAĞLANMAZ.**
- Servo rayında + ile − arasına 470 µF kondansatör (uzun bacak +, şeritli taraf −).

### Kablo renkleri (herkes aynısını kullansın)
Kırmızı = 5V, siyah/kahverengi = GND, servo rayı için ayrı bir renk (ör. turuncu) = adaptör +5V. Sinyal kabloları diğer renkler.

---

## Malzemeler: nerede ne var

| Nereden | Parçalar |
|---|---|
| **Robotistan** (ofisten teslim alındı) | SG90 servo, 2 aktif buzzer (TMB12A05), 2 × 10K potansiyometre, 2 × 470 µF kondansatör, 5V 2A adaptör, DC dişi klemens, jumper kablolar (30 cm E-E 40'lı, D-D 40'lı, E-D 40'lı, 65'li karışık E-E), **2 mini breadboard**, silikon tabancası + 10 silikon çubuk, siyah izole bant. Siparişe eklendiyse: 4'lü AA pil yuvası + pil, 2. Uno (CH340), I2C LCD / I2C dönüştürücü |
| **Koçtaş + nalbur** | Maket bıçağı seti (2 parça) + 10 adet 18 mm yedek uç, Pattex Power Tape (menteşe), çift taraflı köpük bant 20 mm, üçgen zımpara, gönye |
| **Kırtasiye** | 2 × beyaz 5 mm fotoblok (kapa) levha, 50 × 70 cm |
| **Setten / elde** | 2 Arduino Uno + USB kabloları, **2 × 16x2 LCD, ikisi de I2C kartlı (PCF8574)**: biri hasta kutusunun ön panelinde, biri istasyonda, **1 normal breadboard**, 3 LDR, 3 × 10 kΩ, 6 LED (istasyon için yeşil, sarı, kırmızı), 6 × 330 Ω (220 Ω da olur), 5 buton, 1 micro servo (yedek), laptop |
| **Yok, okulda ödünç** | 50 cm+ metal cetvel (kesim masasında), varsa matkap, kurşun kalem |

**Servolar:** 3 bölmeye aynı model 3 SG90 takın. Eldeki micro servo ve fazla SG90 varsa yedek kalır.

**Breadboard dağılımı:**

| Breadboard | Nerede | Üstünde ne var |
|---|---|---|
| Normal (setten) | Hasta kutusunun alt katı | İki güç rayı (Arduino 5V + servo adaptörü), LED dirençleri, LDR bölücüleri, servo bağlantıları, link GND'si |
| Mini 1 | Hasta kutusunun ön yüzü | Parmak butonu, düşük SpO₂ butonu, nabız potu, buzzer |
| Mini 2 | İstasyon kutusunun üst kapağı | ACK / UNLOCK / MUTE butonları, buzzer, istasyonun GND hattı |

Bu üçü yeterli. LCD'ler I2C olduğu için istasyonda ikinci bir breadboard gerekmez: LCD 4 kabloyla doğrudan Arduino'ya bağlanır.

---

## Sunum (15 dk, herkes konuşur)

Hoca grubu okuyunca **sırayla** konuşulur. Süre ~10 dk sunum + ~5 dk soru. Sırayı ve kimin ne anlatacağını önceden belirleyin, bir kez saat tutarak prova yapın.

| Sıra | Kim | Ne anlatır | Süre |
|---|---|---|---|
| 1 | ______ | **Projenin özeti:** problem (ilaç unutma, yanlış saatte/iki kez alma, bakıcının uzaktan takip edememesi), çözüm, iki ünite + PC paneli | ~2 dk |
| 2 | ______ | **Kullanılan araçlar:** donanım (2 Uno, 3 SG90, LDR, LED, buton, pot, buzzer, LCD, 5V adaptör) ve yazılım (Arduino IDE, Proteus, Tinkercad, Python/Flask). Devre ve güç tasarımı | ~2 dk |
| 3 | ______ | **Yazılım ve simülasyon:** doz durum makinesi (LOCKED → DUE → OPENED → MEASURING → TAKEN / MISSED), üniteler arası protokol (ACK, heartbeat, link lost), Proteus simülasyonunu kısa gösterme | ~2 dk |
| 4 | ______ | **Canlı demo** (diğerleri kutuyu, istasyonu ve laptopu kullanır, 4. kişi anlatır) | ~4 dk |

Grup listesinde 5 kişi varsa 5. kişi demoyu ikiye bölüp anlatır ya da hocanın sorularını karşılar. **Listede adı olan herkes gelmeli ve konuşmalı**, gelmeyen 0 alır.

**Demo akışı (kısa, ayrıntılı adımlar `04_YAZILIM.md` Adım 8):**
1. Sunumdan önce panelde **"Reset day"** ve **"Enable voice"**.
2. **Noon** kartında **"Demo: due now"**, sonra hemen **Morning** kartında da. Noon'un 1 dakikalık penceresi arkada işler.
3. **Normal alım (Morning):** PC "It is time for your morning medicine" der, servo 1 açılır, LED 1 yanar, kutu 3 kısa bip, hasta LCD'si "Morning medicine", istasyonda "Morning: DUE", sarı LED. Kapak açılır → **parmak butonu basılı**, pot ~78 bpm, 5 sn → kapak kapanır → istasyonda "Morning: TAKEN" ve "HR 78  SpO2 98%".
4. **Aynı kapağı tekrar açmayı dene** → kilitli (aşırı doz koruması).
5. **Kaçırılan doz (Noon):** bu arada süre dolar → "Noon: MISSED!", kırmızı LED + buzzer → **ACK** → **UNLOCK** → kapak 2'den al → "Noon: LATE OK".
6. **Anormal vital (Evening):** demo, ölçümde pot 130 bpm → istasyonda "VITAL! HR131 S98", acil buzzer → ACK.
7. **Link lost:** link kablosunu çek → 30 sn sonra "LINK LOST!".

Süre yetmezse 6 ve 7'yi atlayın, hoca sorarsa gösterin.

**Hocaya söylenecek cümle:** "Tedarik sorunu yüzünden radyo yerine aynı protokolü kablolu seri hatta çalıştırdık. Link katmanı soyut olduğu için nRF24 takılınca tek bayrak değişiyor. MAX30102 yerine nabız/SpO₂ simülatörü kullandık."
