# Lab Güç Kaynağı – 3D Baskı Kasa (OpenSCAD, parametrik)

## Dosyalar

| Dosya | Ne işe yarar |
|---|---|
| `lab_psu_kasa.scad` | Tek kaynak dosya. Tüm ölçüler en üstteki değişkenlerde. |
| `stl/` | Baskıya hazır parçalar, baskı yönünde (tablaya oturan yüz Z=0). |
| `montaj/` | Aynı parçalar montaj koordinatlarında (başka CAD'e aktarıp kontrol etmek için). |
| `onizleme/` | Montaj, patlatılmış, iç yerleşim ve baskı parçaları görüntüleri. |

## Nasıl düzenlenir

1. `lab_psu_kasa.scad` dosyasını OpenSCAD'de aç (2021.01 veya üstü).
2. **Window › Customizer** panelini aç: parametreler gruplar hâlinde orada (Ana ölçüler, Ön panel delikleri, Arka panel, Sap…).
3. `PARCA` seçiminden parçayı seç → **F6** (Render) → **File › Export › STL**.
4. `PARCA = montaj` ile her şeyi birlikte görürsün; `PATLAT = 60` parçaları ayırır, `KUKLA_GOSTER` modül kuklalarını açar/kapatır.
5. Modül montaj delikleri `MODULLER` tablosunda: `[ad, [x0,y0], [en,boy], [[delik dx,dy]…], distans yüksekliği]`. Bir modülü taşımak için sadece `[x0,y0]`'ı değiştir.

> Koordinatlar: X = genişlik (önden bakınca sol −, sağ +), Y = derinlik (0 = gövde ön yüzü), Z = yükseklik.

## Parçalar ve baskı ayarları

| Parça | Adet | Boyut (mm) | Malzeme | Not |
|---|---|---|---|---|
| test_parcasi | 1 | 84 × 46 × 20 | PETG | **Tavadan önce bas** (≈15 dk). İnsert, Ø2.6 kılavuz, SMPS pedi + Ø3.6 delik, ayak yuvası, yarık köprüsü. |
| plaka_ch1 | 1 | 61 × 46 × 9 | PETG | CH1 adaptör plakası. Taban tablada, destek yok. Ok işareti (<) çıkış klemensi/pot kenarını gösterir. |
| plaka_ch2 / plaka_ch2_m2 | 1 | 37 × 41 × 10 | PETG | CH2 adaptör plakası; ikisinden birini bas (pimli ya da M2 vidalı). Ok (<) çıkış pedlerini (öne) gösterir. |
| plaka_mp1584 | 2 | 20 × 28 × 5.7 | PETG | 5 V ve 12 V MP1584 için aynı plaka. Kart cebe köpük bantla. |
| plaka_bara | 1 | 90 × 10 × 5.5 | PETG | Pirinç GND barası için yalıtım + dönmeyi önleyen kenar. |
| plaka_klemens | 1 | 24 × 83 × 4.5 | PETG | +24 V sultan klemensi (10'luya kısaltılmış). Orta yarık + altta kayar somun kanalı. |
| plaka_kontrol | 1 | 100 × 100 × 10 | PETG | 08.12: kontrol kartı taşıyıcısı (10×10 cm delikli plaket, 2 kat). Alt yüz tablada, destek yok. 4 köşe boss'una insert. |
| kablo_tek / kablo_cift / kablo_yapiskan | 6 / 4 / 6 | 24×10×4.6 / 30×10×4.6 / 20×20×4.6 | PETG | 09.12: kablo bağı (≤ 4.8 mm) tutucuları. Tek: bir ızgara boss'una M3×8, döndürülebilir. Çift: iki komşu boss'a 2 × M3×8. Yapışkan: çapraz iki tünel, çift taraflı bant. Hepsi alt yüz tablada, desteksiz. |
| topuz | 1 | Ø28 × 18 | PETG | 08.12: EC11 D mil (Ø6 / 4.5) topuzu, üst yüz tablada. Önce `topuz_test` (Ø12 × 8) ile mil oturuşunu dene; pay `TOPUZ_PAY` 0.15. |
| tava | 1 | 250 × 246 × 32 | PETG / ASA | Taban tablada. Skirt/brim kapalı (tabla 256); köşe kalkmasına karşı slicer'da köşelere "mouse ear" disk ekle. |
| kapak | 1 | 252.4 × 246 × 111.5 | PETG / ASA | Üst yüz tablada, destek gerekmez. |
| on_panel | 1 | 250 × 130 × 7.9 | PETG / ASA | Ön yüz tablada; oyma yazılar tablaya bakar. 08.12: bütün parça ölçüleriyle, ✓ basıldı ve takıldı. |
| arka_panel | 1 | 250 × 130 × 4 | PETG / ASA | Dış yüz tablada. |
| sap_kolu | 2 | 138 × 34 × 7.2 | PETG, %60 dolgu | Dişler yukarıda. |
| sap_boru_a | 1 | 157 × 20 × 15 | PETG, 6 duvar, %80–100 dolgu | Erkek geçmeli yarı. Düz yüz tablada, uzunlamasına yatık bas. |
| sap_boru_b | 1 | 132 × 20 × 15 | PETG, 6 duvar, %80–100 dolgu | Dişi yuvalı yarı. Aynı ayarlar. |
| ayak | 4 | Ø20 × 8 | PLA (+ yapışkanlı keçe) ya da TPU 95A | PLA: %100 dolgu, alt yüze keçe; yuvaya CA ile yapıştır. TPU: kontak yapıştırıcı. |

Öneri: 0.2 mm katman, 4 duvar, üst/alt 5 katman, %20–25 gyroid. **PLA kullanma** (SMPS ve CH1 soğutucusu 60–70 °C).

## Ölçü durumu (08.12.2026)

| Parametre | Değer | Durum |
|---|---|---|
| `SMPS_OLCU`, `SMPS_DELIKLER` | 97.7 × 160 × 30, 78 × 32 | ✓ datasheet + kumpas, takıldı |
| `NEXTION_PCB`, `NEXTION_DELIK` | 100.5 × 55, Ø3.3 merkezler 94.6 × 49.1 | ✓ ölçüldü |
| `EKRAN_PENCERE`, `EKRAN_PENCERE_OFS` | 76.4 × 52, kart merkezinin 2.15 sağı | ✓ ölçüldü |
| `ACIL_D` | 16.3 (M16×1) | ✓ datasheet |
| `ENKODER_D`, `ENK_CEP` | 7.2, arkada 12.3 × 12.0 × 1.5 kare cep | ✓ KY-040 ölçüldü |
| `OUT_D` | 15.9 (DC180) | ✓ |
| `BANANA_D` | 4.4 (born jak, M4 saplama) | ✓ |
| `TOGGLE_D`, `TOGGLE_Z` | 12.2, z 32 | ✓ (kol yönü dikey varsayıldı) |
| `LED_D`, `LED_CEP` | 7.9, arkada Ø12.5 × 1 cep (IC-224) | ✓ |
| `MIC_CERCEVE` | 14.5 kare yuva | internetten (Ø14 / 14 × 14 kart), modül gelince doğrula |
| `USB_KESIM`, `USB_VIDA_ARALIK` | 59.6 × 31, 72.9 (UCC-316) | ✓ |
| `IEC_*`, `SIGORTA_*` | PNF201-GFS, ST-1 D delik | ✓ datasheet, arka panel basıldı |
| CH3 boost | 77 × 48 varsayım | modül gelince ölç |
| Röle kartı | ≈ 44 × 55 varsayım | ölçülecek |

## Tava (03.12.2026 güncellemesi)

- **SMPS (MT-200-24, 160 × 97.7 × 30):** sol tarafta, klemensler arkada (IEC tarafı). Konum X −107…−9.3, Y 42…202. Havalandırmalı yüzü sol duvara bakar → 15 mm hava boşluğu, tabanda 2 yarık, sol rayda 2 sıra yatay yarık, kapakta SMPS'in üstünde ve sol yanında yarıklar. Tabana 4 × Ø10 × 2 mm ped, Ø3.6 delik; SMPS'in yeri tabana 0.4 mm çerçeve olarak işlendi.
- **Montaj ızgarası:** 20.32 mm adım (8 × 2.54 → delikli plaket delikleri tam denk gelir), Ø7 × 5 mm boss, Ø2.6 kılavuz. Sağ bölgede 6 × 10 = 60, SMPS klemenslerinin arkasında 6 boss (5 V / 12 V buck ve bariyer klemens için). Modül plakaları z = 8'de oturur.
- **Kaburgalar:** 2 × 3 mm; ızgarayı ağ gibi bağlar, önde (Y 30) ve arkada (Y 240) boydan boya, SMPS'in sağında ve iki rayın dibinde boyuna. SMPS'in altında kaburga yok (SMPS'in kendisi tabanı vidalarla sertleştirir).
- **Yerleşim planı (08.12 güncel):** CH1 sağ arka (fanın önü), CH2 sol arka, CH3 sağ ön, röle + Q11 kartı sol ön, kontrol kartı MP1584'lerin üstünde iki katlı ara kat (aşağıda), 5 V / 12 V MP1584 sağ kenarda (S6), +24 V klemens S1 sütununda, GND pirinç bara SMPS klemenslerinin arkasında.
- **Arka panel:** USB-C programlama portu CH2'nin üstünde kalsın diye Z 45 → 60'a çıktı.

### CH1 adaptör plakası (04.12.2026)

- Modül ölçüleri: PCB 59 × 44.3, 4 × Ø3.6 delik (merkezler kenarlardan 3.1 → desen 52.8 × 38.1), toplam yükseklik 26.3, soğutucular uzun kenarlardan 3 mm taşar, alt bacaklar 1.3 mm.
- Konum: PCB X 52…111, Y 178.6…222.9; uzun kenar X yönünde → soğutucu kanatçıkları arasındaki kanallar arka fana bakar. Modül tepesi z ≈ 43 (fan z 20…80, doğrudan soğutucuya üfler).
- Çıkış klemensi + CV/CC potları **−X** (kasanın ortasına, ön paneldeki CH1 jakına doğru), giriş + ON/OFF + LED **+X** (sağ duvar) tarafında. Potlar üstten çevrilir.
- Plaka → ızgara: 4 × M3×8 (ızgara noktaları i = 3,5 / j = 7,8). Modül → plaka: 4 × M3×8, 6 mm basılı distanslara (Ø2.6 kılavuz). Önce plakayı tavaya, sonra modülü plakaya vidala.

### CH2 adaptör plakası (04.12.2026)

- Modül: LM2577 + LM2596 CC/CV kartı (XW036FR4). PCB 48.5 × 36.5, 2 × Ø1.9 delik, yükseklik 13, alt bacak 0.7. Giriş pedleri bir kısa kenarda, çıkış pedleri + 3 SMD LED diğerinde, 3 pot (CV, şarj-bitti eşiği, CC) uzun kenarda, üstten.
- Konum: PCB X 0…36.5, Y 180…228.5; çıkış öne (kontrol kartındaki RS2 shunt'ına), giriş arkaya, potlar +X'e (CH1 ile arasındaki 15 mm boşluğa).
- **Kullanılan: `plaka_ch2_m2`** (05.12: pimli sürümün pimleri kırıldı). M2 vida PCB deliğinden geçiyor (denendi). Ø1.6 kılavuz boydan boya; M2×6 önerilir, M2×8 de dibe vurmaz. `plaka_ch2` (pimli) yedek olarak duruyor.
- Plaka → ızgara: 2 × M3×8.

### MP1584 ve GND bara plakaları (05.12.2026)

- MP1584: PCB 22 × 17 × 1, delik yok, pedler kısa kenarlara bitişik, alt yüz boş, yükseklik 4. Cep uzun kenarlarda 1.5 mm duvarlı, kısa kenarlar açık (ped lehimi). Kart cebe çift taraflı köpük bantla tutturulur. Plaka → ızgara 2 × M3×6 (baş cebi kartın altında; önce plakayı vidala). 5 V: S6-R4/R5, 12 V: S6-R6/R7. Vin arkaya, Vout öne (ok).
- GND barası: pirinç nötr/toprak barası 83.5 × 5.9 × 11.5, 12 vida, tek Ø4.2 delik (uçlardan 25.5 / 58). **Bütün vidalar ortak → yalnız GND yıldız noktası.** SMPS klemenslerinin arkasında, X boyunca. Plaka → A1-R10 ve A3-R10 (2 × M3×8, bara altında); bara → A2-R10 boss'una M3×20.

### Kapak (05.12.2026, basılan tavaya göre kontrol)

- Basılan tava ile çakışma kontrolü (mesh kesişimi): 0 (yalnız yüzey teması). Modül kuklalarıyla çakışma yok.
- Tırnak boşluğu: tırnak hacmi + 0.4 mm kapaktan çıkarıldı. Önceki sürümde tırnaklar duvar iç yüzüne sıfır boşlukla değiyordu, sol ön tırnak (Y 30) sap pivotunun iç somun boss'una 2 mm giriyordu.
- Yan havalandırma yarıkları dikey yapıldı (ters baskıda yatay 80 mm yarık = 80 mm köprü). SMPS yanındaki alçak yarıklar da dikey (3.6 × 11).
- 6 insert: ön ve arka üst panel boss'ları.

### Arka panel (05.12.2026)

- **IEC soket:** yüklenen datasheet AERODEV PNF201-GFS (S tipi: vidalı flanş, sigorta + anahtar, EMI filtreli). Kesim 30 × 49 R3, 2 × M3 delik 40 mm aralık (datasheet Ø4.5 → M3×12 + pul + somun), flanş 49 × 58 dışta, gövde 29.5 × 48.5 × 44 içeride (SMPS'in üstünde, z 56…104). Soket geçmeli (vidasız) çıkarsa `IEC_TIP = "gecmeli"`.
- **CH1 devre kesici (ST-1):** D delik Ø10.6, düz kenar 10 (üstte). M10 boyun, Ø18.5 tırtıllı somun, gövde 28 × 13 × 34.
- **USB-C uzatma:** ölçü yok → kesim 16 × 10 R2, vida delikleri 26…31 mm aralığa uyan yarık (M3×8 + somun).
- **Fan:** Marxlow 6015 12 V 3 telli, 50 mm delik aralığı, içeri üfler (etiket içe). 3. tel (takometre) şimdilik boşta.
- Tava, kapak ve modül kuklalarıyla kesişim 0.

### +24 V dağıtım ve GND (06.12.2026)

- Görev değişimi: **pirinç bara = GND** (tek parça, yıldız noktası), **sultan klemens = +24 V** (köprülü, besleme ortadan 12 AWG kırmızı). GND'de seri temas dirençleri DAC enjeksiyonunda k kat büyüdüğü için (CH3'te 40 mV → 0.36 V) bara GND'ye ayrıldı.
- Klemens: 12'li, 95 × 16.4 × 13.4, adım 7.7, aralarda Ø3 delikler. Yer için **10'luya kısaltılır** (her uçtan bir klemens; besleme ortada kalsın). S1 sütununda R4–R7 boyunca, köprü halkaları SMPS'e, çıkışlar ortaya bakar.
- Plaka: ızgaraya S1-R4 ve S1-R7'den 2 × M3×6; klemens orta yarığa M3×10–12 + kanala kaydırılan somunlarla (2–3 adet yeter).
- Kontrol kartı MP1584'lerin üstünde ara kata alındı (aşağıda).

### Ön panel (08.12.2026) — ✓ basıldı, parçalar takıldı

- **Nextion NX4832K035:** kart 100.5 × 55 × 1.5, merkezi x −70 / z 80 (sol duvara 1.75 pay). Pencere 76.4 × 52, görünür alan kart merkezinin 2.15 mm sağında (konnektör sağda). 4 × Ø7 distans **3.9 mm** (cam 3.6 + 0.3 pay; rezistif dokunmatiğe baskı olmasın), Ø2.6 kör kılavuz (önde 1.2 et), M3 × 6. Kabloyu fişten hemen arkaya kıvır.
- **Acil stop Drn958:** Ø16.3 (M16×1), x −4 / z 95; kafa Ø33 × 14, arkada 29.5. Sütun Nextion konnektörüne pay için −6 → −4.
- **Enkoder (KY-040 kartlı EC11):** Ø7.2, x −4 / z 52. Arkada 12.3 × 12.0 × 1.5 kare cep = dönme engeli; panel orada 2.5 mm → somuna 4.3 mm diş. Kart vidasız, somun tutar. Header'a dupont takma (acil stop somununa değer): kabloyu pine lehimle, makaron, arkaya kıvır.
- **Topuz:** `topuz.stl` Ø28 × 18, tırtıllı, etek Ø15 × 4 (somun + pul içine girer, panelle 1.8 mm boşluk).
- **OUT (DC180 ışıklı yaylı):** Ø15.9, x 5 / z 18; LED dirençsiz → ESP IO48 → 220 Ω (şema Rev H).
- **Born jak 4 mm büyük boy ×6:** Ø4.4 (M4 saplama), x 34 / 69 / 104, + z 80, − z 54. CH1: 12 AWG halka pabuç iki somun arasına.
- **Toggle ×3:** Ø12.2, z 32 (gövde 28.8 dikey, z 17.6…46.4). **IC-224 LED ×3:** Ø7.9, z 10, arkada Ø12.5 × 1 cep.
- **INMP441:** Ø2.5 delik x −16 / z 30, arkada 14.5 kare yuva × 3 (delikli yüz panele, köpük conta).
- **USB-PD UCC-316:** kesim 59.6 × 31 R2, 2 × M3 72.9 aralık, x −72 / z 33.

### Kontrol kartı ara katı (08.12.2026)

- Yerleşim resmi: `kasa/onizleme/tava_kontrol_karti_yeri.png`.
- **2 × 10×10 cm delikli plaket**, MP1584'ler ve +24 V klemensin üstünde: x 16…116, y 77…177 (CH1 y 178.6'dan önce biter, klemens vidaları ~4 mm solda açıkta).
- **Taşıyıcı plaka `plaka_kontrol`:** 100 × 100 × 10 (3 mm kafes + 4 mm kaburga + 7 mm boss). Tava ızgarasında **S3/S5 × R4/R7** noktalarına 4 × **42 mm** metal aralayıcı (S2 klemens plakasına değdiği için S3). Plaka aralayıcılara üstten M3 × 6.
- **1. kat** pertinaks alt yüzü z 60; kaburga ile pertinaks arası 3 mm (alt lehimler değmez). 6 delik Ø3.2: köşeler (4, 4) / (96, 4) / (4, 96) / (96, 96) + ön ve arka kenar ortası (50, 4) / (50, 96).
- **2. kat:** 4 köşede **25 mm M3 erkek-dişi** aralayıcı; erkek uç 1. kat deliğinden plakadaki **pirinç insert'e** (köşe boss'ları Ø8.5, insert Ø4.0 × 6). 2. kat z 86.6…88.2, üstünde ≈ 33 mm (kapak kaburgası z 121).
- **Bölüşüm:** alt kat analog / güç (3 × MCP4725, 2 × LM358, Q1–Q5, CH2 ölçümü RS2 + U6 + U13, modül çıkışları); üst kat dijital (ESP32-S3, AHT10, ön panel konnektörleri, I2C → U5/U7/U8, NTC). Katlar arası 3 × JST-XH 7 pin (J20A/B/C, düz kablo): 5V, 3V3, GND ×5, SDA0/SCL0, SDA1/SCL1, ISET2/3, RLY1–3, FAN, BUZZER, ESTOP_SNS, ALERT2 (acil stop konnektörü, R56, D5 alt katta). Ayrıntı: `belgeler/kontrol_karti_tel_listesi.md`.
- Montaj: klemens ve MP1584 kablolarını bağla + MP1584'leri ayarla → aralayıcılar → plaka → 1. kat → 25 mm aralayıcılar → 2. kat. Kabloları kartı kaldıracak kadar uzun bırak.

## Bağlantı elemanları

| Parça | Adet | Nerede |
|---|---|---|
| M3×4.5 pirinç insert (Robo90, Ø4.0 delik, 6 mm derin) | 22 | tava tırnakları 6, panel bossları 12, kontrol kartı plakası köşeleri 4 — havya ile göm (≈220 °C) |
| M3 metal aralayıcı 42 mm + 25 mm erkek-dişi | 4 + 4 | kontrol kartı: tava → plaka, 1. kat → 2. kat |
| M3 × 6 YSB vida | 4 + 4 + 4 | Nextion → distans, plaka → aralayıcı, 2. kat → aralayıcı |
| M3 × 8 YSB vida + M3 somun (USB-C) | 20 + 2 | paneller (12) + kapak yanları (6) insertlere; sap pimi (2) |
| M3 × 10 YSB vida (+ isteğe bağlı M3 pul) | 4 | SMPS, alttan pedlerden. 5 mm plastikten sonra ≈5 mm girer (datasheet diş derinliği 5 mm). M3×8 çekme dişte az kalıyor (montajda denendi). |
| M3 × 8 YSB vida | ≈ 30 | adaptör plakaları → ızgara boss'ları (Ø2.6 kılavuz, doğrudan plastiğe) |
| M3 × 6 YSB vida + somun | ≈ 30 | modüller → adaptör plakaları |
| M3 × 12 YSB vida + M3 somun | 4 | fan |
| M5 × 25 cıvata + 2 × M5 somun (kontra) | 2 | sap pivotu (bir somun kapak içindeki altıgen yuvaya, ikincisi kontra) |
| M3 × 20 YSB vida + M3 somun | 1 | basılı borunun iki yarısını birleştirir (somun B parçasının altındaki altıgen yuvaya; taşan ucu kes) |

## Montaj sırası

1. 22 insert'i havya ile göm: ucu insert'e oturt, kendi ağırlığıyla yüzeyle aynı seviyeye inene kadar bekle (düz bastırma, eğme). Modül distanslarındaki Ø2.6 delikleri M3 vidayla bir kez açıp kapatarak diş aç.
2. SMPS'yi klemensleri arkaya bakacak şekilde tabandaki çerçeve izine oturt, alttan 4 × M3×10 ile vidala. Modülleri adaptör plakalarına, plakaları ızgaraya vidala.
3. Ön panel: Nextion (3.9 mm distanslara M3 × 6, cama baskı yok), Drn958 acil stop, INMP441 (arka yuvaya köpük + modül), KY-040 enkoder (kare cebe, M7 somun), topuz, DC180 OUT, born jaklar, toggle'lar, IC-224 LED soketleri; USB-PD soketi önden kesime, 2 × M3.
4. Arka panel: IEC soket (tırnaklar 1.8 mm'ye inceltilmiş cebe oturur), fan, CH1 devre kesici, USB-C programlama portu (flanş dışta, 2 × M3×8 + somun içte).
5. Panelleri tavaya vidala, kablolamayı bitir.
6. Kapağı üstten geçir; yanlardan tava tırnaklarına, önden/arkadan panellere vidala.
7. Borunun iki yarısını geçir, ortadan M3 × 20 ile sık (taşan ucu kes).
8. Kolları boru uçlarına tak (D kesitli pim: kollar ve boru birlikte döner), M3 × 8 ile sabitle.
9. Kolları M5 × 25 ile kapağa tak; yaylı pul dişleri baskılı tutar.

**Sap konumları:** Yıldız dişleri 24 adet → 15° adımlarla kilitlenir. Üstte yatık (~112°), taşıma (90°) ve eğim ayağı (~10° ve ~20° kasa eğimi için kol yaklaşık −30° / −45°) konumlarına en yakın dişe oturur.

## Basılı sap borusu

- `SAP_BORU = "baski"` (varsayılan): 2 parçalı basılı boru. `"aluminyum"` seçersen kollar Ø12.3 yuvarlak delikle hazır boruya döner (boru boyu 264 mm).
- Kesit Ø20, altı düz (D): düz yüz hem tablaya oturur hem de borunun dönmesini engeller; boru üstte yatarken bu yüz kapağa bakar.
- Orta birleşim Ø14 × 25 mm geçme + M3 vida. 5 kg yük ortadan asıldığında geçmedeki gerilme ~12 MPa (PETG için yaklaşık 3 kat emniyet), çünkü parça uzunlamasına basıldığında katmanlar yük yönünde.
- Geçme sıkı gelirse `GECME_BOSLUK` (0.25) değerini 0.35'e çıkar; boşluklu gelirse 0.15'e indir.

## Rev F değişiklikleri (02.12.2026)

- **USB braketi kaldırıldı.** Ön panelde, ekranın altında tek parça **USB-PD soketi** (PD3.0 Type-C + 2×USB-A, çerçeve 91×43) için yuvarlatılmış kesim var (`USB_X/USB_Z/USB_KESIM`). Soket arkadan geçme tırnaklarıyla tutar; panel kesim çevresinde içten 2 mm'ye inceltildi.
- **Ekran 8 mm yukarı** (`EKRAN_Z = 80`). "LAB PSU" yazısı sol üste taşındı, MIC deliği x −16 / z 30'a kaydı, sol alt panel vidası x −119'a, orta alt vida x −22'ye kaydı.
- **CH3 modülü:** XL6009 yerine 400 W boost (77×48×20), ön sağ bölgede `[41, 36]` konumunda (CH3 klemenslerine yakın). Delik deseni köşelerden 3.5 mm varsayıldı, **kumpasla ölç**.
- **Röle kartı** sol öne alındı (28×58, dik): K1, K2 ve CH3'ün Q11 MOSFET'i + RS3 shunt'ı bu kartta (J3−'ye kısa).
- Ön panel CH3 etiketi: `24-55V 3A`.
- Insert sayısı 20 → 18 (elindeki 30 adetten).

## Rev F güncellemesi (03.12.2026)

- **Arka panele USB-C programlama portu** (`USBC_X = 30`, `USBC_Z = 45`): 16 × 10 kesim + 28 mm aralıklı 2 × Ø3.4 delik, altında "USB PROG" yazısı. 30 cm panel uzatma kablosu ESP32-S3-DevKitC-1'in USB portuna gider; kasayı açmadan firmware yüklenir. Fan, CH2 modülü ve alt boss ile çakışmayacak yere konuldu. **Kablo gelince gövde ve delik aralığını ölç.**
- CH1 güç yolu artık 12 AWG (şema Rev F, 03.12).
