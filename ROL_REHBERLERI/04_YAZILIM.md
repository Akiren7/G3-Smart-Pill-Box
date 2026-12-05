# 04 – Yazılım: ana kodu yükleme, kalibrasyon, PC paneli, demo provası (1–2 kişi)

> Önce `00_GENEL.md`'yi okuyun. Takılırsanız Claude'a **bu dosyayı + `00_GENEL.md`'yi** verin. Serial Monitor çıktısını ve derleme hatasını kopyalayıp ekleyin.
> **Tahmini süre:** kurulum + yükleme 30 dk, kalibrasyon 30–45 dk, panel 15 dk, senaryo testleri + prova 1–1,5 saat.
> **Ne zaman:** kablolama testleri geçtikten sonra (`02_KABLOLAMA.md` Adım 11). Kablolamacı + Proteus'u biten kişi yapar.

**Claude için bağlam:** Ana kodlar yazıldı (4 Ara), ikisi de derleniyor. Gerçek donanımda henüz denenmedi, servo açıları kalibre edilmedi.
- `firmware/patient_unit/`: `patient_unit.ino`, `config.h`, `dose_fsm` (doz durum makinesi), `hardware` (servo, LDR, vital simülatörü, LED, bip), `display` (hasta LCD'si), `schedule` (saat + EEPROM), ortak dosyalar. Derleme: flash %66, RAM %52.
- `firmware/caregiver_station/`: `caregiver_station.ino`, `config.h`, `alarms` (LED + buzzer), `pc_bridge` (PC'ye JSON), ortak dosyalar. Derleme: flash %53, RAM %45.
- **Ortak dosyalar** (iki klasörde aynı kopya): `protocol.h` (mesaj yapısı), `link` (ACK + retry'lı seri hat), `beeper`, `lcd_panel`, `cmd_parser`.
- `dashboard/`: Python Flask paneli (`app.py`, `serial_bridge.py`, `db.py`, `templates/`, `static/`). `--sim` ile donanımsız denendi.

Plan B bayrakları açık: `LINK_SERIAL`, `VITALS_SIM`, `RTC_SOFT`, `AUDIO_SERIAL`. Kod rapora tam olarak konacak ve hoca açıklayıcı yorum istiyor (`05_RAPOR.md` Bölüm 4). Senaryo testlerinin fotoğrafları raporun Demo bölümüne girecek. Seri hızlar: Arduino ↔ PC **115200**, iki Arduino arası link **9600** (SoftwareSerial D9/D10). Ayarların açıklaması `config.h` içindeki yorumlarda, bu dosyayla fark görürseniz kod esastır.

---

## Adım 1 – Kurulum (15 dk, tek laptop yeter)

1. **Arduino IDE 2** kurulu olsun.
2. **Kütüphane:** iki LCD de I2C, bu yüzden gerekli: **Tools → Manage Libraries** → "LiquidCrystal I2C" (Frank de Brabander) → Install. `Servo`, `SoftwareSerial`, `EEPROM`, `Wire` hazır gelir.
3. **Python 3** kurulu olsun (`python --version`). Panel için terminalde, `dashboard` klasörünün içinde:
   ```powershell
   python -m pip install -r requirements.txt
   ```
4. Proje klasörünü (`firmware/`, `dashboard/`) laptopa kopyalayın. Sesli mesajlar tarayıcının kendi konuşma motoruyla okunur, ayrıca ses dosyası gerekmez.

## Adım 2 – Kalibrasyon tablosu (kablolama ve kutu ekibinden toplayın)

Bu değerler kutu üzerinde, `02_KABLOLAMA.md`'deki test sketch'leriyle ölçülür. Doldurun:

| Değer | Bölme 1 (sabah) | Bölme 2 (öğle) | Bölme 3 (akşam) |
|---|---|---|---|
| Servo **LOCK** açısı (kapağı tutuyor) | | | |
| Servo **UNLOCK** açısı (kapak serbest) | | | |
| LDR kapak **kapalı** değeri | | | |
| LDR kapak **açık** değeri | | | |

| Değer | Sonuç |
|---|---|
| LCD'ler | I2C (PCF8574), biri Hasta Ünitesi'nde, biri istasyonda |
| Hasta LCD adresi (test sketch'i yazar, sadece not için) | 0x____ |
| İstasyon LCD adresi | 0x____ |

**LDR notu:** Ana kod açılışta ve her `CMD RESET` ("Reset day") komutunda her bölmenin "kapalı" değerini kendisi ölçer. Kapak açık sayılması için değer bu kapalı değerin **Sabah 120 / Öğle 100 / Akşam 150 üstüne** çıkmalı, kapalı sayılması için 70 / 60 / 80 üstünün altına inmeli (`config.h`'de `LDR_OPEN_DELTA` / `LDR_CLOSE_DELTA`, 5 Aralık'ta gerçek kutuda tavan ışığı altında ölçülerek seçildi). Kod her değerlendirmede 50 ms boyunca alınan okumaların ortalamasını kullanır, çünkü tavan ışıkları saniyede 100 kez titrer ve tek okuma ±30 sapabilir. Kapalı değer, kısa gölge ve bastırmalarla düşmez, sadece çok yavaş takip eder. Bu yüzden **Hasta Ünitesi açılırken (reset, USB takma) ve "Reset day"e basarken 3 kapak da kapalı olmalı.** Oda ışığı değiştiyse (ışık açıldı/kapandı) "Reset day" ile yeniden ölçtürün. Kilitli bir kapak **1 sn** boyunca açık görünürse zorla açma (TAMPER) sayılır, kısa gölgeler sayılmaz. Tablodaki değerler, açık/kapalı farkının yeterli olup olmadığını görmek için (en az ~100 fark olmalı). Ana kod yüklüyken de bakabilirsiniz: Hasta'nın Serial Monitor'üne `CMD STATUS` yazın, her bölmenin anlık LDR değerini ve kalibre edilen kapalı değeri yazar.

## Adım 3 – `config.h` ayarları (10 dk)

**`firmware/patient_unit/config.h`:**

| Ayar | Ne yazılır |
|---|---|
| `LOCK_ANGLE[3]` | Tablodaki LOCK açıları, ör. `{90, 90, 95}` |
| `UNLOCK_ANGLE[3]` | Tablodaki UNLOCK açıları, ör. `{0, 0, 5}` |
| `DEMO_MODE` | `1` bırakın (kısaltılmış süreler: doz penceresi 1 dk, uzaktan açma sonrası geç alım 1 dk). `0` olursa 30 dk / 15 dk |
| `LCD_I2C_ADDR` | `0x27` bırakın, bulamazsa kod `0x3F`'yi dener |

**`firmware/caregiver_station/config.h`:**

| Ayar | Ne yazılır |
|---|---|
| `LCD_PARALLEL` | `0` bırakın (LCD'ler I2C). `1` sadece Proteus'ta I2C çalışmazsa, Proteus hex'i için (`03_PROTEUS.md` Adım 5) |
| `LCD_I2C_ADDR` | `0x27` bırakın. Kod bu adreste LCD bulamazsa `0x3F`'yi kendisi dener |

Diğer ayarlara (pinler, eşikler) dokunmayın. Pinler `00_GENEL.md`'deki tabloyla aynı.

## Adım 4 – Yükleme (15 dk)

İki Arduino aynı laptopa takılırsa iki COM portu çıkar. **Hangisinin hangisi olduğunu bulmak için:** birini çıkarın, **Tools → Port** listesinde kaybolan port odur. Not edin:

- Hasta Ünitesi: COM__
- İstasyon: COM__

1. `firmware/patient_unit/patient_unit.ino`'yu açın → **Board: Arduino Uno** → **Port: Hasta'nın portu** → **Upload**.
2. Derleme çıktısında **"Global variables use X bytes"** satırına bakın. %75'i geçmemeli.
3. `firmware/caregiver_station/caregiver_station.ino`'yu açın → **Port: İstasyon'un portu** → **Upload**.

**Yükleme hatası (`avrdude: stk500_recv(): programmer is not responding` gibi):** yanlış port seçilmiş ya da o portu açık tutan bir program var (Serial Monitor, panel). Onları kapatıp tekrar deneyin.

## Adım 5 – Serial Monitor ile ilk test (15 dk)

Panel olmadan da her şey Serial Monitor'den denenebilir.

1. İstasyonun portunda Serial Monitor'ü açın. Sağ altta **115200 baud**, **Newline**.
2. Önce `{"type":"BOOT","unit":"STATION",...}` satırı gelir, birkaç saniye içinde de bağlantı ve heartbeat satırları (10 sn'de bir):
   ```
   {"type":"LINK","status":"OK"}
   {"type":"HEARTBEAT","link":"OK","states":[0,0,0],"alarms":0,"muted":0,"ts":...}
   ```
   `states` içindeki sayılar: 0 LOCKED, 1 DUE, 2 OPENED, 3 MEASURING, 4 TAKEN, 5 MISSED, 6 LATE_WINDOW, 7 TAKEN_LATE.
   İstasyon LCD'si: üst satır `LINK OK    --:--` (saat ayarlanınca `LINK OK    14:05`), alt satır `No events yet`.
   Hasta LCD'si: üst satır `--:--    Link OK`, alt satır `Clock not set`.
3. Saati ayarlayın (panel bunu kendisi yapar, Serial Monitor'de elle). Unix zamanını bulmak için PowerShell'de (Türkiye saati, UTC+3):
   ```powershell
   python -c "import time; print(int(time.time()) + 3*3600)"
   ```
   Çıkan sayıyı yazın: `CMD TIME 1796000000` (kendi sayınızla). Hasta LCD'si 2 sn `Clock set` gösterir, sonra `14:05    Link OK` / `Next: 20:00 (#3)` gibi bir sonraki dozu.
4. `CMD DEMO 1` yazın → servo 1 açılır, LED 1 yanar, kutu 3 kısa bip. Hasta LCD'si `Morning medicine` / `Open lid 1  0:59` (geri sayar). İstasyon LCD'si `Morning: DUE`, sarı LED.
5. Provadan sonra her şeyi başa almak için `CMD RESET`: 3 bölme LOCKED olur.

**İstasyona yazılabilen komutlar** (büyük/küçük harf fark etmez, bölme numarası 1–3):

| Komut | Ne yapar |
|---|---|
| `CMD TIME <unix>` | İstasyonun ve Hasta Ünitesi'nin saatini ayarlar (yerel saat, unix saniye) |
| `CMD DEMO <1-3>` | O bölmenin dozunu hemen başlatır (DUE). Kapak açıkken ya da ölçüm sürerken reddedilir |
| `CMD UNLOCK <1-3>` | Uzaktan kilit açma, sadece MISSED olan bölmede çalışır. Değilse `dose is not missed` hatası |
| `CMD SCHED <1-3> <SS:DD>` | Doz saatini değiştirir, ör. `CMD SCHED 1 08:00`. EEPROM'a yazılır |
| `CMD STATUS` | `STATUS` satırı döner: bağlantı, 3 durum, 3 doz saati, alarmlar |
| `CMD RESET` | Günü sıfırlar: 3 bölme LOCKED ve LDR'ler yeniden kalibre edilir, kapaklar kapalı olmalı (prova için) |

Her komuta `{"type":"CMD_OK"}` ya da `{"type":"CMD_ERR","reason":"..."}` döner. Bağlantı yokken `TIME` dışındaki komutlar `link lost` hatası verir.

**Hasta Ünitesi'nin Serial Monitor'ü (115200):** Durum geçişlerini ve sesli mesaj metinlerini yazar, ör. `[FSM] Morning: LOCKED -> DUE` ve `[AUDIO] It is time for your morning medicine, compartment one.` Aynı `CMD ...` komutlarını burada da yazabilirsiniz. İstasyon olmadan Hasta'yı tek başına denemek için kullanışlı. Burada `CMD STATUS` her bölmenin durumunu, doz saatini ve LDR değerini yazar.

## Adım 6 – PC paneli (10 dk)

Panel İngilizce (rapor ve sunum İngilizce). Donanım yokken de denenebilir: `python app.py --sim` sahte bir istasyonla çalışır, butonlar ve grafikler aynı.

1. **Serial Monitor'ü kapatın.** Bir port aynı anda tek programda açık olabilir.
2. Terminal:
   ```powershell
   cd dashboard
   python app.py --port COM5
   ```
   `COM5` yerine istasyonun portunu yazın. Port açılınca istasyon kendini resetler, panel onun açılmasını bekler, sonra saati gönderir ve durum ister (birkaç saniye). Saati 10 dakikada bir tekrar gönderir.
3. Tarayıcıda **http://localhost:5000** açın. Üstte üç etiket: `Station: COM5`, `Link OK`, `No alarm`.
4. **"Enable voice"** butonuna bir kez basın. Tarayıcı izin vermeden ses çalmaz. "Voice messages enabled" demeli.
5. **"Sync clock"**: saati elle tekrar gönderir. Normalde gerekmez, panel açılırken kendisi gönderir.
6. **Morning** kartında **"Demo: due now"**: laptoptan "It is time for your morning medicine, compartment one" sesi gelmeli, kart `Due` olmalı.

**Paneldeki diğer kontroller:**

| Kontrol | Ne yapar |
|---|---|
| Kartta saat kutusu + **"Save time"** | O bölmenin doz saatini değiştirir (`CMD SCHED`) |
| Kartta **"Remote unlock"** | Sadece bölme `Missed` iken aktif. İstasyondaki UNLOCK butonuyla aynı |
| **"Status"** | İstasyondan durum ister, kartları tazeler |
| **"Reset day"** | 3 bölmeyi LOCKED yapar ve LDR'leri o anki oda ışığına göre yeniden ölçer (`CMD RESET`). Kapaklar kapalıyken, her prova turundan önce basın |
| **Last measurement** | Son ölçülen nabız ve SpO₂, altında son ölçümlerin iki grafiği (kesikli kırmızı çizgi alarm sınırı) |
| **Alerts** | MISSED, VITAL, TAMPER, LINK LOST uyarıları. İstasyonda ACK'e basılınca soluklaşır |
| **Weekly adherence** | Son 7 günün her bölmesi: taken / late / missed |
| **Event log** | Gelen bütün olaylar, saatleriyle |

Veriler `dashboard/pillbox.db` dosyasında saklanır, panel kapanıp açılınca kaybolmaz. Temiz bir sunum için sunumdan önce bu dosyayı silebilirsiniz.

## Adım 7 – Senaryo testleri (45–60 dk)

Her senaryoyu en az bir kez baştan sona deneyin. Çalışmayan olursa Claude'a hangi adımda ne beklenip ne olduğunu yazın.

**Fotoğraf (rapor için, 50 puanın parçası):** Senaryolar çalışınca bir tur daha yapın ve **bir kişi sadece fotoğraf çeksin**. Hangi anın çekileceği `05_RAPOR.md` Bölüm 5'teki tabloda (Şekil 5.1–5.14). Panel ekran görüntülerini de alın. Hepsini ortak klasöre (`demo_foto/`) atın. LCD'de gördüğünüz tam yazıları da not edin, açıklamalarda kullanılacak.

Başlamadan panelde **"Reset day"** basın (3 bölme `Locked`). Aşağıdaki yazılar koddan alındı. Saat ve sayılar sizde farklı olur. İstasyon LCD'sinin alt satırı, ölçüm yapılmış bir dozda 2 sn'de bir olay ile vital değerleri arasında değişir.

| # | Senaryo | Nasıl | Beklenen |
|---|---|---|---|
| S1 | **Normal alım** | Morning kartında "Demo: due now". Kapak 1'i aç. Parmak butonunu (D2) basılı tut, pot ~78 bpm, 5 sn bekle. Bırak, kapağı kapat | **Hasta LCD:** `Morning medicine` / `Open lid 1  0:59` → kapak açılınca `Place finger on` / `the sensor` → basılıyken `Measuring... 4s` / `HR  78 bpm` → `HR 78 SpO2 98%` / `Close the lid` → kapanınca `Dose taken` / `Thank you!`, servo kilitler. **İstasyon:** `Morning: DUE` (sarı LED) → `Morning: OPENED` → `Morning: MEASURE` → `Morning: TAKEN` ile `HR 78  SpO2 98%` dönüşümlü, yeşil LED. **Panel:** kart `Taken`, grafikte yeni nokta. Sesler: "It is time for your morning medicine…", "Please place your finger…", "Measurement complete…" |
| S2 | **Erken alım / aşırı doz** | S1'den sonra kapak 1'i tekrar açmayı dene | Servo kilitli, kapak açılmaz. Zorlayıp kaldırırsanız S6 olur |
| S3 | **Kaçırılan doz + uzaktan açma** | Noon kartında "Demo: due now", kapağı açma, 1 dk bekle (her 20 sn hatırlatma bipi). Sonra istasyonda **ACK**, ardından **UNLOCK** (ya da panelde "Remote unlock"). Kapak 2'yi aç, ölç, kapat | **Hasta LCD:** `Noon medicine` / `Open lid 2  0:59` geri sayar → `Missed dose 2` / `Caregiver called`. **İstasyon:** `Noon: MISSED!`, kırmızı LED yanıp söner + buzzer. ACK: buzzer susar, kırmızı LED sabit kalır (kaçırılmış doz var). UNLOCK: istasyon `Unlocking lid 2`, servo 2 açılır, hasta LCD `Caregiver unlock` / `Open lid 2  0:59`, istasyon `Noon: LATE`. Alınca `Noon: LATE OK`, yeşil LED. **Panel:** kart `Missed` → `Unlocked (late)` → `Taken late`, Alerts'te MISSED |
| S4 | **Anormal vital** | Herhangi bir bölmede demo, kapağı aç, ölçüm sırasında potu 120 bpm'in üstüne (ör. 130) çevir. Ya da ölçüm bitene kadar D4 (düşük SpO₂) butonunu basılı tut | Ölçüm bitince **istasyon:** `VITAL! HR131 S98` (ya da `... S89`), kırmızı LED yanıp söner, acil (hızlı) buzzer. **Panel:** Alerts'te VITAL, grafikte kırmızı nokta, "Warning. Abnormal vital signs…" sesi. ACK ile susar. Alarm sınırları: nabız 50'nin altı ya da 120'nin üstü, SpO₂ 92'nin altı |
| S5 | **Bağlantı kopması** | Link kablolarından birini (D9 ya da D10) çek, ~30 sn bekle. Sonra tak | **İstasyon:** `LINK LOST! 14:05` / `Check link cable`, kırmızı LED + buzzer. **Hasta LCD:** `14:05 Link lost!`. **Panel:** `LINK LOST`, "Connection to the pill box lost" sesi. Takınca birkaç saniyede `LINK OK`, istasyon durumu yeniden ister |
| S6 | **Tamper** | Kilitlenmesinden en az 2 sn sonra, kilitli bir kapağı zorla kaldır | **Hasta:** `Lid 1 is locked` / `Not time yet!`, 2 uzun bip. **İstasyon:** `TAMPER! Morning`, kırmızı LED + acil buzzer. **Panel:** Alerts'te TAMPER |
| S7 | **Zamanlı doz** (isteğe bağlı) | Bir kartta saat kutusuna **1–2 dk sonrası**nı yaz, "Save time". O dakikayı bekle | Hasta LCD 2 sn `Dose 1 time` / `set to 14:07`. Dakika gelince bölme kendiliğinden DUE olur. Kod sadece tam o dakikada tetikler, geçmiş saatleri tetiklemez. O bölme bugün zaten alındıysa önce "Reset day" |
| – | **MUTE** | Alarm çalarken MUTE. Tekrar MUTE | İstasyon `Muted 5 min`, buzzer 5 dk susar, LED yanıp sönmeye devam eder. Panelde `Alarm (muted)`. İkinci basış `Sound on` |
| – | **ACK / UNLOCK boşta** | Alarm yokken ACK, kaçırılan doz yokken UNLOCK | İstasyon `No alarm` / `No missed dose` |

**UNLOCK butonu hangi bölmeyi açar?** En son kaçırılan dozu. Panelden "Remote unlock" ile istediğiniz bölmeyi seçebilirsiniz.

## Adım 8 – Sunum provası (2–3 tur, saat tutarak)

Sunum 15 dakika ve **herkes sırayla konuşur** (konuşma sırası ve konular `00_GENEL.md` "Sunum" bölümünde). Hoca birinin süresi bitince sözü direkt sıradakine verir, o yüzden saat tutarak prova yapın. Demo ~4 dk'ya sığmalı, ardından ~5 dk soru.

**Demo sırasında görevler** (konuşmayan üyeler cihazları kullanır):
- **Laptopta:** panel ve komutlar.
- **Kutunun başında:** kapak, parmak butonu, pot.
- **İstasyonun başında:** ACK / UNLOCK / MUTE.
- **Anlatan:** demoyu sırası gelen kişi anlatır, ne olduğunu söyler ("şimdi istasyonda DUE yazıyor, sarı LED yandı").

**Demo sırası (~4 dk):**
1. Sunumdan önce: panelde "Reset day" + "Enable voice". 3 kart `Locked`, istasyon yeşil LED.
2. **Noon** kartında "Demo: due now" (S3'ün 1 dakikası arkada işlemeye başlar, bölmeler birbirinden bağımsız).
3. Hemen **Morning** kartında "Demo: due now" → S1 normal alım.
4. S2: kapak 1 tekrar → kilitli.
5. Bu arada Noon MISSED olur (S3): istasyonda ACK → UNLOCK → kapak 2'den al → `Noon: LATE OK`.
6. S4: **Evening** demo, ölçümde potu 130'a çevir → `VITAL!` → ACK.
7. S5: link kablosunu çek (30 sn sürer, süre yoksa atlayın).

Süre yetmezse 6 ve 7'yi atlayın. Proteus simülasyonu 3. konuşmacının kısmında 30 sn gösterilir (`03_PROTEUS.md` Adım 9).

**Sunumdan önce kontrol (Salı, 10 dk erken):**
- ☐ Grup listesindeki herkes orada (gelmeyen 0 alır)
- ☐ Laptop şarjlı, adaptör ve USB kabloları yanınızda (lab'da priz yeri belli olmayabilir, uzatma kablosu getirin)
- ☐ Servo adaptörü prize takılı
- ☐ Hasta Ünitesi kapaklar **kapalıyken** açıldı (LDR kalibrasyonu)
- ☐ Panel açık, "Reset day" basıldı, "Enable voice" basıldı, üstte `Link OK`
- ☐ Laptop sesi açık, hoparlör çalışıyor
- ☐ Proteus projesi ve hex'ler açılmaya hazır

**Hocanın sorabileceği sorular (cevaplar hazır olsun):**
- *Neden kablosuz değil?* Tedarik sorunu. Aynı protokol (ACK + retry + heartbeat) kablolu seri hatta çalışıyor. Link katmanı soyut, nRF24 takılınca tek bayrak değişir.
- *Nabız nasıl ölçülüyor?* MAX30102 gelmedi. Simülatör: potansiyometre nabız, buton parmak/düşük SpO₂. Alarm mantığı gerçek sensörle aynı.
- *Elektrik kesilirse?* Doz durumları EEPROM'da, aynı doz ikinci kez açılmaz. Saat PC'den tekrar senkronlanır.
- *Karanlık odada LDR?* Açılışta göreli kalibrasyon, sınırlama olarak kabul ediyoruz.
- *2 KB RAM'e nasıl sığdı?* `String` yok, sabit metinler flash'ta (`F()`), `delay()` yok, `millis()` tabanlı.

---

## Sık sorunlar

| Sorun | Çözüm |
|---|---|
| Panel açılmıyor: `could not open port` | Serial Monitor ya da başka bir panel açık. Kapatın. Port numarası doğru mu? |
| İstasyonda sürekli `LINK LOST` | Link kablosu (D10 → D9 çapraz, GND). Hasta Ünitesi'ne doğru kod mu yüklendi? |
| Demo tetiklendi ama servo dönmüyor | Servo adaptörü takılı mı? `LOCK_ANGLE` ve `UNLOCK_ANGLE` aynı mı yazıldı? |
| Servo titriyor | Normal değil. Servo rayının GND'si Arduino GND'ye bağlı mı? 470 µF takılı mı? |
| Kapak açılmadan OPENED oluyor | LDR eşiği hassas. Kutu açılırken kapaklar kapalı mıydı? Işık sızıyor mu? Hasta'yı kapaklar kapalıyken resetleyin |
| Kapak açılıyor ama OPENED olmuyor | Ortam karanlık. Bölmeye ışık gelsin, LDR farkı en az ~100 olmalı |
| Zamanlı doz başlamıyor | Hasta LCD'sinde `Clock not set` mı yazıyor? Panel açıkken saat kendiliğinden gider, yoksa "Sync clock" ya da `CMD TIME`. Doz sadece tam o dakikada başlar: geçmiş bir saat yazdıysanız tetiklenmez. Bölme bugün alındıysa "Reset day". Demo butonu saat olmadan da çalışır |
| Demo butonu bir şey yapmıyor | O bölmenin kapağı açık ya da ölçüm sürüyor (bu durumda kod reddeder). Kapağı kapatın. Üstte `Link OK` var mı? |
| Panelde `Station not connected` | Port yanlış ya da başka program açık. Terminaldeki hatayı okuyun |
| Panelde komut `link lost` hatası veriyor | İstasyon Hasta'dan 30 sn haber alamadı. Link kablosu ve Hasta'nın gücü |
| Ses gelmiyor | Panelde "Enable voice"a basıldı mı? Laptop sesi açık mı? Chrome ya da Edge kullanın |
| LCD'de kare bloklar ya da boş | Kontrast trimpotu (I2C kartın arkasındaki mavi vida). Test sketch'i geçtiyse kablo sağlam demektir |
| Hasta yeniden başlatıldı, bölme MISSED oldu | Normal: güç kesilince bekleyen doz kaçırılmış sayılır, açılmış doz alınmış sayılır (EEPROM). Prova için "Reset day" |
| Derlemede "low memory" uyarısı | Claude'a derleme çıktısını gönderin |
