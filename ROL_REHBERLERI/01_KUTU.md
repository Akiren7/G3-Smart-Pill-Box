# 01 – Kutu ekibi (2 kişi)

> Önce `00_GENEL.md`'yi okuyun. Takılırsanız Claude'a **bu dosyayı + `00_GENEL.md`'yi** verin, hangi adımda olduğunuzu söyleyin ve fotoğraf ekleyin.
> **Tahmini süre:** gövde 2–3 saat, kapak + servo montajı 1–1,5 saat, istasyon kutusu 45 dk.

**Claude için bağlam:** Malzeme **5 mm beyaz fotoblok (kapa / foam board)**, 2 adet 50×70 cm. İçi köpük, iki yüzü kağıt. Yapıştırıcı sıcak silikon (Robotistan 20 W küçük tabanca). Menteşe için Pattex Power Tape (gri tamir bandı). Kıskaç yok. Elde 50 cm çelik cetvel yok, gönyenin metal kenarı ve okuldaki metal cetveller kullanılıyor. Plan B olduğu için Hasta Ünitesi'nde **hoparlör ve MAX30102 yok**. Ön panelde solda küçük bir "kontrol paneli" (mini breadboard: parmak butonu, düşük SpO₂ butonu, nabız potansiyometresi, buzzer), sağda **16x2 I2C LCD** penceresi var (4 Ara'da eklendi; ikinci LCD hastaya takılıyor).

---

## İş bölümü

- **Kişi A:** ölçer, çizer, her kesilen parçayı ölçüp kontrol eder, harfini yazar.
- **Kişi B:** keser, zımparalar.
- Yapıştırmayı ikiniz birlikte yapın: biri tutar ve gönyeyle kontrol eder, diğeri silikon sürer.

**Önce tek bölmeyle deneyin:** Gövde bitince 1. bölmeye servo kilidini takıp deneyin, çalışırsa diğer ikisine geçin.

---

## Adım 0 – Malzeme ve alet kontrolü (10 dk)

| Var mı? | Ne | Ne için |
|---|---|---|
| ☐ | 2 × fotoblok 50×70×5 mm | 1. levha Hasta Ünitesi, 2. levha istasyon + yedek |
| ☐ | Maket bıçağı (geniş 18 mm) + 10 yedek uç | Kesim |
| ☐ | Gönye + okuldan **50 cm'den uzun metal cetvel** | Düz kesim. **Plastik cetvel kullanmayın**, bıçak keser |
| ☐ | Kurşun kalem, silgi | İşaret |
| ☐ | Üçgen zımpara kağıdı | Kenar düzeltme (elle, bir parça artık fotoboka sararak) |
| ☐ | Silikon tabancası + çubuklar | Yapıştırma |
| ☐ | Pattex Power Tape | Kapak menteşesi |
| ☐ | Siyah izole bant | Kapak altlarını karartmak (LDR için) |
| ☐ | Çift taraflı köpük bant | Arduino, breadboard sabitleme |
| ☐ | Kesim masası (okulda) | |
| ☐ | Yazıcı çıktısı ya da elle: SABAH / ÖĞLE / AKŞAM, ACK / UNLOCK / MUTE, PARMAK / SpO₂ / NABIZ etiketleri | |

**Silikon testi (önce yapın):** Artık bir fotoblok parçasına silikon sürün. Köpük eriyip çöküyorsa tabanca çok sıcak demektir. Tabancayı fişten çekip 1–2 dk bekleyin, silikonu biraz soğumuş halde sürün. Silikonu köpüğe değil, mümkün olduğunca kağıt yüzeye ve kenara sürün.

**Güvenlik:** Bıçağı hep kendinizden uzağa çekin. Cetveli tutan elin parmakları cetvelin iç tarafında kalsın. Sıcak silikon ciddi yakar, uçtan akan silikona dokunmayın.

---

## Adım 1 – Ölçü kuralları (kesmeden önce okuyun)

- Tüm ölçüler **milimetre**. Malzeme kalınlığı her yerde **5 mm**.
- Her parçada ölçüyü **sol alt köşeden** alın. Parçaya kutuda durduğu yüzden bakın: ön panele önden, ara kata ve servo plakasına üstten (ön kenar alta gelecek şekilde).
  - **X** = soldan sağa, **Y** = alttan yukarı (ya da önden arkaya).
- **Hep aynı kenardan ölçün.** "Önce 30, sonra oradan 40 daha" demeyin, "soldan 70" deyin. Hata birikmez.
- **Tolerans ±1 mm.** Servo yuvalarını önce **1 mm küçük** kesin, servoyu takarken genişletin.
- Her parçanın **iç yüzüne** harfini yazın (A, B, C...).

---

## Adım 2 – Kesim listesi ve levhaya çizim (30–40 dk)

### Hasta Ünitesi parçaları (dış ölçü 220 × 150 × 100)

| Harf | Parça | Adet | Ölçü (G × Y) |
|---|---|---|---|
| A | Taban | 1 | 220 × 150 |
| B | Yan duvar | 2 | 150 × 95 |
| C | Ön panel | 1 | 210 × 90 |
| D | Ara kat (bölmelerin tabanı) | 1 | 210 × 145 |
| E | Arka duvar (sadece üst kat) | 1 | 210 × 40 |
| F | Uzun ara duvar (servo şeridi ile bölmeler arası) | 1 | 210 × 40 |
| G | Bölme ayırıcı | 2 | 90 × 40 |
| H | Servo plakası | 1 | 210 × 55 |
| I | Kapak (sol ve sağ) | 2 | 68 × 94 |
| I2 | Kapak (orta) | 1 | 70 × 94 |
| J | Ara kat destek çıtası | 2 | 140 × 10 |
| K | Kapak dayanak çıtası | 3 | 60 × 8 |
| L | Kapak tutamağı | 3 | 15 × 10 |

### Levha 1'e yerleşim (şerit yöntemi)

Levhayı 50 cm kenarı yatay olacak şekilde koyun. Önce aşağıdaki **yatay şeritleri** levhanın bir kenarından başlayarak çizin, sonra her şeridin içini parçalara bölün. Her şerit arası 1 mm kesim payı bırakın.

| Şerit | Yükseklik | İçine soldan sağa |
|---|---|---|
| 1 | 150 | A (220) · D (210, yüksekliği 145'e kesilir) · kalan 70 mm'lik parçadan 3 × K ve 3 × L |
| 2 | 95 | B (150) · B (150) · I2 (70 × 94) · I (68 × 94) |
| 3 | 90 | C (210) · I (94 × 68, yatık) · G (40 × 90) · G (40 × 90) |
| 4 | 55 | H (210) · E (210 × 40) |
| 5 | 40 | F (210) · J ve J (140 × 10, alt alta) |

Toplam ~435 mm yükseklik kullanılır. Levha 1'in kalan ~265 mm'si ve levha 2'nin tamamı yedek ve istasyon kutusu içindir.

---

## Adım 3 – Kesim tekniği (60–80 dk)

1. Çizgiyi gönyeyle çizin. Metal cetveli çizginin **kullanılacak parça tarafına** koyun. Bıçak kayarsa parça değil, artık zarar görür.
2. **1. geçiş:** çok hafif, sadece üst kağıdı çizin. Bu kanal sonraki geçişleri yönlendirir.
3. **2. geçiş:** orta kuvvetle köpüğü kesin.
4. **3. geçiş:** alt kağıdı kesin. Bıçak **dik (90°)** dursun, yoksa kenar eğik çıkar.
5. Bıçak kağıdı yırtmaya ya da köpüğü ezmeye başlarsa **ucu kırın** (bıçağın çizgili yerinden). 10 yedek uç var, cimrilik etmeyin.
6. **Cetvel yeterince uzun değilse:** önce uzun çizgiyi kalemle net çizin. İlk hafif geçişi cetveli kaydırarak çizgi boyunca yapın. Sonraki geçişler bu kanalı takip eder.
7. Kesilen her parçayı Kişi A ölçsün. ±1 mm'den fazla sapma varsa zımparayla düzeltin ya da yeniden kesin.
8. Kenarları üçgen zımparayla hafifçe düzeltin. Kenarlar düz olmazsa birleşimler çarpık olur.

---

## Adım 4 – Delikler (birleştirmeden ÖNCE, 20–30 dk)

**Ø5 delik açmak:** Kalem ucuyla ya da bıçak ucuyla delip, bıçağı deliğin içinde döndürerek genişletin. LED ve LDR sıkı otursun, gevşek olursa silikonla sabitlenir.

**Dikdörtgen delik (yuva) açmak:** 4 kenarı ayrı ayrı kesin, köşelerden taşırmayın.

### C – Ön panel (210 × 90, dışarıdan bakarken sol alt köşeden)

| Delik | Ölçü | Konum |
|---|---|---|
| LED 1 / 2 / 3 | Ø5 | Merkez X **33 / 105 / 177**, Y **70** |
| Kontrol paneli kablo yarığı | 8 × 30 (dik) | X **66–74**, Y **12–42** |
| **LCD penceresi** (4 Ara'da eklendi) | 72 × 25 (LCD'nin önündeki siyah çerçeveyi ölçün, +0,5 mm) | X **115–187**, Y **13–38** |

Kontrol paneli (mini breadboard) panelin **dış yüzüne**, yarığın soluna yapışacak: yaklaşık X 15–62, Y 10–45. Mini breadboard'u ölçün; farklıysa yarığı breadboard'un sağ kenarının 4 mm sağına kaydırın.

**LCD penceresi için kural:** LCD'nin yeşil kartı (80 × 36) içeride pencerenin etrafına oturur ve **Y 45'teki ara katın (D) altında kalmalı**. Pencereyi çizmeden önce LCD'yi C'nin iç yüzüne koyup kontrol edin: kartın üst kenarı Y 44'ü geçmesin, alt kenarı Y 7'nin altına inmesin. Siyah çerçeve kartın tam ortasında değilse pencereyi çerçeveye göre kaydırın. **C zaten birleştirildiyse** pencereyi yerinde kesin: önce köşelere bıçak ucuyla delik açın, sonra 4 kenarı kesin, arkadan bir eli destek yapın.

### D – Ara kat (210 × 145, üstten, ön kenar altta)

| Delik | Ölçü | Konum |
|---|---|---|
| LDR 1 / 2 / 3 | Ø5 | Merkez X **33 / 105 / 177**, Y **95** |
| Kablo yarığı | 150 × 10 | X **30–180**, Y **10–20** |

### H – Servo plakası (210 × 55, üstten, ön kenar altta)

| Delik | Ölçü | Konum |
|---|---|---|
| Servo 1 / 2 / 3 yuvası | 23 × 12,5 (önce **22 × 11,5** kesin) | X **27–50 / 99–122 / 171–194**, Y **38–50,5** |

SG90'ın mili gövdenin bir ucuna yakındır. Mil, yuvanın **sol ucundan ~6 mm içeride** ve bölmenin tam ortası hizasında olmalı (X 33 / 105 / 177). Servoyu yuvanın üstüne koyup kontrol edin. Mil sağda kalıyorsa servoyu ters çevirin ya da yuvayı 12 mm sola kaydırın.

---

## Adım 5 – Ara kat destek çıtaları (10 dk)

- Her yan duvarın (B) **iç yüzüne** bir J yapıştırın.
- J'nin **üst kenarı**, yan duvarın **alt kenarından 45 mm yukarıda** olsun.
- Önden 5 mm boşluk bırakın (ön panelin yeri): J, duvarın önünden 5 mm ile 145 mm arasında durur.
- İki duvarı yan yana koyup çıtaların aynı yükseklikte olduğunu kontrol edin.

---

## Adım 6 – Taban, ön panel, yan duvarlar (20 dk)

Her birleşimde: kenara silikon sürün → parçayı bastırın → **gönyeyle 90° kontrol** → silikon donana kadar **30–40 sn elle tutun**. Kıskaç yerine kağıt bant, mandal ya da üstüne kitap koymak da olur.

1. **C'yi A'nın ön kenarına** dik yapıştırın. C, A'nın üstüne oturur. Sol ve sağdan **5'er mm** boşluk kalsın (yan duvarların yeri).
2. **İki B'yi** A'nın sol ve sağ kenarına, C'nin yanlarına yapıştırın. B'nin ön kenarı C'nin dış yüzüyle hizalı, J çıtaları içeride olsun.
3. **Kare kontrolü:** kutunun üstten iki köşegenini ölçün. Eşit olmalı (±2 mm). Değilse silikon donmadan düzeltin.

---

## Adım 7 – Ara kat (10 dk)

- D'yi J çıtalarının üstüne oturtun. Ön kenarı C'nin iç yüzüne değsin, arka kenarı kutunun arkasıyla hizalı olsun.
- **Kablo yarığı önde, LDR delikleri arkada** kalmalı.
- Kenarlarından silikonlayın.
- **Alt katın arkası açık kalır.** USB ve adaptör kablosu oradan girer, hoca kablolamayı da görür.

---

## Adım 8 – Bölmeler (20 dk)

1. **F (uzun ara duvar):** D'nin üstüne, **C'nin iç yüzünden 45 mm geriye** dik yapıştırın. Önde kalan 45 mm'lik şerit servo şerididir.
2. **E (arka duvar):** D'nin en arka kenarına dik yapıştırın. F ile E arasında 90 mm kalmalı. Ölçün.
3. **G (bölme ayırıcılar):** F ile E arasına, sol yan duvarın iç yüzünden ölçerek:
   **66,5 mm boşluk → G → 67 mm boşluk → G → 66,5 mm boşluk.**
   Yapıştırmadan önce her LDR deliğinin kendi bölmesinin ortasında kaldığını kontrol edin.

---

## Adım 9 – Kapak dayanakları ve ışık sızdırmazlığı (15 dk)

- Her bölmede, F'nin **arka yüzüne** (bölmenin içine bakan yüz) bir K yapıştırın. **K'nin üst kenarı F'nin üst kenarıyla hizalı** olsun. Kapağın ön kenarı K'nin üstüne oturur.
- Bölmelerin iç köşelerinde boşluk varsa silikonla doldurun.
- **Kapakların alt yüzünü siyah izole bantla tamamen kaplayın.** Beyaz fotoblok ışık geçirir, LDR kapağı kapalıyken bile "açık" sanabilir.

---

## Adım 10 – Kapaklar, menteşe, tutamak (20 dk)

1. Kapakları yerine koyun: soldan **I (68) – I2 (70) – I (68)**. Aralarda ~1,5 mm boşluk kalır.
2. Kapağın **arka kenarı** arka duvarın (E) dış yüzüyle hizalı, **ön kenarı** F'nin 1 mm gerisinde, K'nin üstünde olsun.
3. **Menteşe:** Pattex Power Tape'ten 60 mm'lik bir parça kesin. Yarısı kapağın üstünde, yarısı E'nin **dış** yüzünde olacak şekilde arka köşeye yapıştırın. Bandın genişliği fazlaysa ikiye bölün. Kapağı birkaç kez açıp kapatın, sıkışıyorsa bandı biraz gevşek yapıştırın.
4. **Tutamak (L):** her kapağın üstüne, **ön kenardan 20 mm geride**, ortaya yapıştırın. Daha öne koymayın, servo kolu oradan geçecek.
5. Etiketleri yapıştırın: SABAH / ÖĞLE / AKŞAM.

---

## Adım 11 – Servo plakası ve servolar (30–40 dk)

> **Önce:** Kablolama sorumlusundan servoların **90°'ye getirilmesini** isteyin (`02_KABLOLAMA.md` Adım 6, servo test sketch'i). Ya da sketch'i kendiniz yükleyin, Serial Monitor'e `1 90`, `2 90`, `3 90` yazın.

1. **H'yi yapıştırmayın.** H, ön panelin (C) ve F'nin üst kenarlarına oturur. İki yandan birer parça bantla tutturun. Servo ayarı için içine ulaşmanız gerekecek.
2. Servoyu **H'nin altından** yuvasına sokun. Mil ve gövdenin tepesi plakanın üstüne çıkar. **Servonun kulaklarını H'nin alt yüzüne** silikonla yapıştırın. Kablosu aşağı, servo şeridinin içine sarksın.
3. Servo 90°'deyken **tek kollu horn'u**, kol **arkaya (kapağa doğru)** bakacak şekilde takın. Bu **kilitli** konumdur. Küçük horn vidasını takın.
4. **Kontrol:**
   - Kol kapağın üstüne **yaklaşık 8 mm** girmeli.
   - Kol kapağın üst yüzünün **1–3 mm** üstünden geçmeli. Kapağı kaldırmaya çalışın, kol tutmalı.
   - Kol kapağa sürtüyorsa kapağın ön üst köşesini zımparayla pahlayın.
   - Kol ile kapak arasında 4 mm'den fazla boşluk varsa kapak biraz kalkıp oynar. Kolun geldiği yere kapağın üstüne 2 kat çift taraflı köpük bant yapıştırın.
5. Kablolama sorumlusu servo sketch'inde açıyı değiştirsin (`1 0` ya da `1 180`). Kol yana dönüp kapağı **tamamen serbest** bırakmalı. Hangi açıda kilitli, hangi açıda açık olduğunu not edin ve `04_YAZILIM.md`'deki kalibrasyon tablosuna yazın.
6. 1. bölme çalışınca 2. ve 3. bölmeye geçin.

---

## Adım 12 – LED, LDR ve ön kontrol paneli (20–30 dk, kablolamacıyla birlikte)

- **LED'ler:** C'deki deliklere **içeriden** sokun. Gövdenin kenarına bir damla silikon. Uzun bacağı (+) not edin. Bacaklara dişi jumper takıp alt kattaki breadboard'a indirin.
- **LDR'ler:** D'deki deliklere **aşağıdan** sokun. LDR'nin başı bölmenin tabanıyla aynı hizada olsun. Bacaklara dişi-erkek jumper takın, alt kattaki breadboard'a gider. Bacakları izole bantla birbirinden ayırın.
- **Hasta LCD'si:** Önce `02_KABLOLAMA.md` Adım 6B'deki testle çalıştırıp kontrastını ayarlayın. Sonra istasyondaki gibi monte edin (Adım 13'teki "LCD montajı"): siyah çerçeve C'deki pencereye otursun, kart 4 köşeden silikonla C'nin iç yüzüne. I2C kartının 4 pini önden bakınca sola, yarığa doğru bakar; o tarafta ~25 mm boşluk var. Alt kattaki büyük breadboard LCD'nin arkasına değmesin (en az ~20 mm geride).
- **Ön kontrol paneli:** Mini breadboard'u yapışkanıyla C'nin dış yüzüne, yarığın soluna yapıştırın. Kablolamacı üstüne şunları takacak:
  - Parmak butonu (D2)
  - Düşük SpO₂ butonu (D4)
  - Nabız potansiyometresi (A3)
  - Buzzer (D12)

  Kablolar yarıktan içeri girer. Altına etiket: **PARMAK – SpO₂ – NABIZ**.
- Servo kabloları D'deki kablo yarığından alt kata iner.

---

## Adım 13 – Bakıcı İstasyonu kutusu (45 dk, levha 2'den)

Dış ölçü **180 × 140 × 80**. Arkası açık. İçinde sadece Uno ve kablolar duracak (istasyonda normal breadboard yok), ölçü rahat çalışılsın diye büyük tutuldu. LCD I2C kartlı, 4 kabloyla doğrudan Uno'ya bağlanır.

| Parça | Adet | Ölçü |
|---|---|---|
| Taban | 1 | 180 × 140 |
| Yan duvar | 2 | 140 × 70 |
| Ön panel | 1 | 170 × 70 |
| Üst kapak | 1 | 180 × 140 |

**Ön panel delikleri** (170 × 70, dışarıdan, sol alt köşeden):

| Delik | Ölçü | Konum |
|---|---|---|
| LCD penceresi | 72 × 25 (LCD'nin önündeki siyah çerçeveyi ölçün, +0,5 mm) | X **49–121**, Y **17,5–42,5** |
| LED yeşil / sarı / kırmızı | Ø5 | X **55 / 85 / 115**, Y **57** |

**Üst kapak** (180 × 140, üstten, ön kenar altta):
- İkinci mini breadboard'u ön kenara yakın, ortaya yapıştırın: yaklaşık X 66–113, Y 10–45. Üstüne 3 buton + buzzer + istasyonun GND hattı gelir (`02_KABLOLAMA.md` Adım 7).
- Breadboard'un hemen arkasına kablo yarığı: **30 × 8**, X 75–105, Y 50–58. Buradan 8 kablo geçecek (4 sinyal, GND, 3 LED katodu).
- Butonların altına etiket: **ACK – UNLOCK – MUTE**.
- Butonları panelin arkasına koymayın, 5 mm malzemenin arkasından basılamaz.

**Montaj sırası:** taban → ön panel (tabanın üstüne, yanlardan 5'er mm içeride) → yan duvarlar → LCD ve LED'ler (içeriden silikonla) → elektronik → üst kapak.

**Üst kapağı yapıştırmayın.** Bantla tutturun, kabloya ulaşmanız gerekecek.

**LCD montajı:**
- Yapıştırmadan önce LCD'yi `02_KABLOLAMA.md` Adım 9'daki testle çalıştırın ve kontrastını ayarlayın. İki LCD'den daha net olanı istasyona, diğeri yedek.
- LCD'nin siyah çerçevesi pencereye otursun. PCB'yi 4 köşesinden silikonla panelin iç yüzüne yapıştırın. Silikonu ekrana ve arkadaki I2C kartına değdirmeyin.
- I2C kartının 4 pini LCD'nin bir kısa kenarından dışarı bakar (önden bakınca genelde sol). O tarafta jumper uçları için ~25 mm boşluk kalsın. Pencere konumu bunu zaten bırakıyor.
- Kartın üstündeki mavi trimpot (kontrast) arkadan erişilebilir kalsın.

---

## Adım 14 – Elektroniği yerleştirme (kablolamacıyla birlikte, 30–45 dk)

**Hasta Ünitesi alt katı** (iç ölçü ~210 × 145, yükseklik 45):
- Büyük breadboard: ön panelden ~25 mm geride, uzun kenarı soldan sağa.
- Uno: breadboard'un arkasında, USB girişi arkadaki açıklığa bakacak şekilde.
- İkisini çift taraflı köpük bantla tabana sabitleyin.
- Adaptör kablosu ve USB arkadan girer. **Link kablosu** (3 tel) da arkadan çıkıp istasyona gider.

**İstasyon:** Uno'yu tabana köpük bantla, USB girişi arkaya baksın. USB arkadan PC'ye. LED dirençleri Uno'nun soketlerinde durduğu için Uno'yu ön panele çok yakın koymayın.

**Kapatmadan önce** kablolamacı tüm testleri bir kez daha çalıştırsın (`02_KABLOLAMA.md` Adım 11). Kutunun içinde bir kablo çıkarsa bulmak zor.

---

## Bitti kontrol listesi

- ☐ Kutu kare, sallanmıyor, köşegenler eşit
- ☐ 3 kapak rahat açılıp kapanıyor, menteşe sağlam
- ☐ Kapak altları siyah bantlı
- ☐ 3 servo kilitli konumda kapağı tutuyor, açık konumda serbest bırakıyor
- ☐ Kilit/açık açıları `04_YAZILIM.md` kalibrasyon tablosuna yazıldı
- ☐ LED'ler önden görünüyor, LDR başları bölme tabanında
- ☐ Hasta LCD'si penceresine oturmuş, yazı önden okunuyor, kart ara katın altında
- ☐ Ön kontrol paneli ve istasyon butonları etiketli
- ☐ Servo plakası (H) ve istasyon üst kapağı **bantla** tutturulmuş, sökülebilir
- ☐ Rapor için fotoğraflar ortak klasörde: bitmiş kutu (kapaklar kapalı ve biri açık), servo kolunun kapağı tuttuğu yakın çekim, servo plakası açıkken kutunun içi (`05_RAPOR.md` Bölüm 5)

## Sık sorunlar

| Sorun | Çözüm |
|---|---|
| Kesim kenarı yırtık, köpük ezik | Bıçak ucunu kırın. Daha hafif ve daha çok geçiş yapın |
| Silikon köpüğü eritiyor | Tabanca çok sıcak. Fişten çekip bekleyin, silikonu kağıt yüzeye sürün |
| Parça eğik yapıştı | Silikon donmadan (30 sn) düzeltin. Donduysa bıçakla kesip ayırın, yeniden yapıştırın |
| Kapak kapanmıyor, sıkışıyor | Kapağın kenarlarını 1 mm zımparalayın. Menteşe bandını gevşek yapıştırın |
| Servo kolu kapağı tutmuyor | Horn'u bir diş ileri/geri takın ya da kilit açısını kodda değiştirin (`04_YAZILIM.md`) |
| Servo yuvası büyük kaldı | Servoyu silikonla sabitleyin, kenar boşluğunu silikonla doldurun |
| Levha bitti / büyük hata | Levha 2'nin istasyondan kalan kısmı yedek |
