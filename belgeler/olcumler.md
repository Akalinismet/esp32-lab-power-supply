# LAB PSU — Kumpasla ölçülen parça ölçüleri

Tavadaki delik ve konumlar bu ölçülerle güncellenecek. Birim: mm.

**Durum (08.12.2026, şema Rev H):** tava, kapak, arka panel, ön panel, sap, ayaklar basıldı · SMPS, CH1, CH2 (M2 plaka), MP1584 ×2, GND bara, +24 V klemens tavaya takıldı · **ön panel basıldı, eldeki parçalar takıldı ✓ (08.12)** (INMP441 internetten, modül gelince doğrulanacak) · kontrol kartı ara katı tasarlandı (`plaka_kontrol`, **100 × 100 pertinaks** x 16…116 / y 77…177 / alt yüz z 60; 42 mm metal aralayıcı ×4, S3/S5 × R4/R7; pertinaksa 6 × Ø3.2: köşeler 4 mm içeride + ön/arka kenar ortası). **İki katlı istif:** 2. kat 100 × 100 pertinaks, köşelerde 4 × M3 erkek-dişi 25 mm aralayıcı (plakanın 4 köşe boss'unda M3 insert; 2. kat z 86.6…88.2, üstünde ≈ 33 mm). Alt kat analog/güç (MCP4725 ×3, LM358 ×2, Q1–Q5, CH2 ölçümü, modül çıkışları), üst kat dijital (ESP32, AHT10, ön panel konnektörleri, I2C → U5/U7/U8); katlar arası 3 × JST-XH 7 pin (J20A/B/C: 5V, 3V3, GND ×5, SDA0/SCL0, SDA1/SCL1, ISET2/3, RLY1–3, FAN, BUZZER, ESTOP_SNS, ALERT2; acil stop konnektörü + R56 + D5 alt katta). Ayrıntılı yerleşim ve tel listesi: `belgeler/kontrol_karti_tel_listesi.md` (09.12). Izgara sayımı: ön panel önde, SMPS'in sağındaki ana ızgara S1–S6 (soldan sağa) × R1–R10 (önden arkaya); SMPS'in arkasındaki küçük ızgara A1–A3 (sağdan sola, R9 ve R10 hizasında). Yerleşim resmi: `adaptor_plakalari/tava_plaka_yerlesimi.png`.

## 1. SMPS – Mervesan MT-200-24 (03.12.2026, İsmet) ✓ kesin, datasheet ile doğrulandı · ✓ tavaya takıldı (04.12.2026)

**Datasheet (MT-200-xx Series, Mervesan Teknoloji):** 24 V 8,3 A, 199,2 W. Ayar aralığı 21,6–26,4 V, verim %88, giriş 176–264 VAC (115 V desteklemez). Kalkış akımı 60 A/230 VAC. Aşırı yükte (%110–150) **kapanır, yeniden başlatmak için AC kesilip açılmalı**. Çalışma sıcaklığı −10…+40 °C. Boyut 159 × 97 × 30.

- Gövde: kumpas 160 × 97,7 × 30, datasheet 159 × 97 × 30.
- **Ön = klemenslerin olduğu kısa kenar.** Vida klemensleri, ayar potu ve LED bu kenarda, hepsi gövde ölçüsünün içinde. Klemens köşesinde Ø3,5 ek delik var (köşeden 4,5 × 5,5).
- Alt yüz: 4 × M3 dişli delik, **diş derinliği 5 mm** (datasheet; çekme diş, gövdenin içine doğru uzanıyor). Ölçüm, SMPS düz dururken (klemensler önde, üstten bakar gibi) sağ ön köşeye göre yapıldı:

| Delik | Ön kenara | Sağ kenara | Sol kenara (hesap) |
|---|---|---|---|
| 1 | 23 | 31,7 | 66,0 |
| 2 | 23 | 63,5 | 34,2 |
| 3 | 101 | 63,5 | 34,2 |
| 4 | 101 | 31,7 | 66,0 |

| | Kumpas | Datasheet | Tasarımda kullanılacak |
|---|---|---|---|
| Delik aralığı boyuna | 78 | 78 | 78 |
| Delik aralığı enine | 31,8 | 32 | 32 |
| Ön (klemens) kenara | 23 | ≈24 | 23,5 |
| Sağ kenara | 31,7 | 32 | 32 |
| Sol kenara | 34,2 | 33 | (gövde cebi boşluklu) |
| Arka kenara | 59 | ≈57 | — |

  → Delik deseni 78 × 32 olarak alınır. Gövde konumundaki ±1 mm fark, cebe her yandan 1 mm boşluk verilerek karşılanır. Tava delikleri Ø3,6. Montajda delikler sorunsuz denk geldi.
- Sol yan yüz: 3 × M3 delik, diş derinliği 5 (kullanılmıyor).

| Delik | Konum | Yukarı (kumpas) | Datasheet |
|---|---|---|---|
| 1 | öne 20,8 | 13,3 | öne 22, üstten 15 |
| 2 | arkaya 18,5 | 4,2 | arkaya ≈20, iki delik arası 17,5 |
| 3 | arkaya 18,5 | 22,3 | üstten 6 |

- Fan yok. Havalandırma üst ve sağ yan yüzde. Kasada SMPS 180° dönük durduğu için (klemensler arkaya) sağ yan kasanın sol duvarına bakar → duvardan ≥15 mm boşluk ve duvarda havalandırma yarıkları.
- **Montaj (uygulanan):** alttan 4 × **M3×10**, tabanda Ø10 × 2 mm ped (taban 3 + ped 2 = 5 mm plastik → SMPS'e ≈ 5 mm girer). M3×8 denendi, çekme dişte az kalıyordu. M3×10 diş derinliği sınırında; vida ucunun içeride bir parçaya değmediği kontrol edilmeli, gerekirse başın altına M3 pul (≈0,5 mm pay).
- Firmware notu: SMPS aşırı yükte kilitlenir. CH1 + CH2 + CH3 toplam çekişi ≈190 W ile sınırlanmalı, yoksa cihaz kapanır ve ancak şebeke anahtarıyla geri gelir.

## 2. CH1 – 300 W 20 A buck (CC/CV) (04.12.2026, İsmet + 3 fotoğraf) ✓ plaka basıldı, ölçüler tuttu, tavaya takıldı

| # | Ölçü |
|---|---|
| 2.1 PCB | 59 × 44,3 (uzun × kısa kenar) |
| 2.2 Delik | 4 × Ø3,6 |
| 2.3 Delik konumu | Her biri köşeye yakın, delik kenarı PCB kenarlarına 1,3 → merkez kenarlardan 3,1. Desen 52,8 × 38,1 (fotoğraftan ölçekle ≈ 2,9 doğrulandı) |
| 2.4 Toplam yükseklik | 26,3 (PCB altı → soğutucu tepesi) |
| 2.5 Alt çıkıntı | bacaklar 1,3; altta soğutucu vida başları ve R004 (4 mΩ) shunt da var |
| 2.6 Klemensler | Bir kısa kenarda giriş (IN+ / IN−) + ON/OFF anahtarı + LED; diğer kısa kenarda çıkış klemensi + CV/CC potları |
| 2.7 Potlar | 2 adet (CV, CC), çıkış klemensinin yanında, **üstten** çevriliyor; çalışma LED'i giriş tarafında |
| 2.8 Taşma | İki uzun kenarda soğutucular PCB dışına 3 mm taşıyor (toplam en 50,3) |
| 2.9 Fan | yok |

- Soğutucu kanatçıkları uzun kenara dik plakalar → hava kanalları kısa kenar yönünde. Kasada uzun kenar X'e yatırıldı, kanallar arka fana bakar.
- Kasadaki yeri: PCB X 52…111, Y 178,6…222,9; tepe z ≈ 43. Çıkış + potlar −X (ortaya), giriş + anahtar +X (sağ duvara). Plaka vidaları S4/S6 × R8/R9.
- Plaka: `plaka_ch1` (61 × 46 × 9, 4 × 6 mm distans). Plaka → ızgara 4 × M3×8, modül → plaka 4 × M3×8 (üstten, distansın Ø2,6 kılavuzuna; somun yok).
- Modüldeki ON/OFF anahtarı hep açık kalır (kesme ön paneldeki toggle ile).

## 3. CH2 – LM2577 + LM2596 CC/CV kartı, XW036FR4 (04.12.2026, İsmet + 10 fotoğraf) ✓ M2 vidalı plakayla takıldı

Ölçüm yönü: giriş pedleri solda, potların olduğu uzun kenar üstte.

| # | Ölçü |
|---|---|
| 3.1 PCB | 48,5 × 36,5 |
| 3.2 Delik | 2 × Ø1,9 ölçüldü; M2 vida geçiyor (05.12 denendi) |
| 3.3 Delik konumu (merkez) | 1: soldan 7,4 / üstten 6,1 · 2: soldan 31,5 / alttan 1,2 (fotoğraftan ≈1,6 → tasarımda 1,4) |
| 3.4 Yükseklik | 13 |
| 3.5 Alt bacak | 0,7 |
| 3.6 Pedler | giriş (IN+ / IN−) solda, çıkış (OUT+ / OUT−) sağda; klemens yok, kablo pede lehimlenir |
| 3.7 Potlar | 3 adet, üst kenarda, üstten çevriliyor. Girişten çıkışa: **CV** (sabit gerilim, W103), şarj-bitti LED eşiği (W104), **CC** (akım sınırı, W103) |
| 3.8 Taşma | yok |
| 3.9 Diğer | ekran / soğutucu yok; 3 SMD LED (CC kırmızı, şarj kırmızı, güç yeşil) çıkış pedleri arasında. Entegreler: LM2577 (yükseltme), LM2596 (düşürme), U2 SO-8 op-amp (kartın kendi CC devresi) |

- Kasadaki yeri: PCB X 0…36,5, Y 180…228,5 (uzun kenar Y'de). Çıkış öne (kontrol kartındaki RS2 shunt'ına), giriş arkaya, potlar +X'e (CH1 ile arasındaki 15 mm boşluğa). Plaka vidaları S2–R8 ve S1–R9.
- Plaka: **`plaka_ch2_m2` — kullanılan.** Ø1,6 kılavuz boydan boya (05.12 güncellemesi); modül → plaka 2 × M2×6 (M2×8 de dibe vurmaz). Pimli `plaka_ch2`'nin Ø1,6 pimleri kırıldı (PETG'de bu çap zayıf). Plaka → ızgara 2 × M3×8.
- Elektrik notu: Kartın kendi CC'si var. Bizim CC (INA139 + U20A → 1N4148 → FB) ile çakışmasın diye kart üstündeki CC potu en yükseğe alınır (≈ 3 A üstü donanım yedeği). DAC enjeksiyonu (Rinj) CV potunun bağlı olduğu LM2596 FB düğümüne gider.

## 4. MP1584 × 2 – 5 V lojik (LM2596 yerine, 04.12) + 12 V fan (05.12.2026, İsmet + 3 fotoğraf) ✓ takıldı

| # | Ölçü |
|---|---|
| 5.1 PCB | 22 × 17 × 1 |
| 5.2 Delik | yok |
| 5.3 Pedler | IN pedleri bir kısa kenarda, OUT pedleri diğerinde; ikisi de kenara bitişik |
| 5.4 Yükseklik | 4 |
| 5.5 Alt yüz | boş |
| 5.6 Trimpot | Vin kenarından 15, üst kenardan 13,8; üstten çevriliyor |
| 5.7 Kenar boşluğu | yok (her kenarda parça/ped kenara bitişik) |

- Plaka: `plaka_mp1584` (2 adet). Cep, uzun kenarlarda 1,5 mm duvarlı; kısa kenarlar açık (ped lehimi). Kart cebe çift taraflı köpük bantla. Plaka → ızgara 2 × M3×6 (baş cebi kartın altında; önce plakayı vidala).
- Yeri: 5 V S6-R4/R5, 12 V S6-R6/R7 (sağ kenar). Vin arkaya, Vout öne.
- 5 V'luk: girişi en fazla 28 V → SMPS ≤ 26 V. Bağlamadan önce çıkışı 5,1 V'a ayarla, trimpotu ojeyle sabitle; çıkışa C50 470 µF + 100 nF.

## 5. GND barası – pirinç nötr/toprak barası (05.12.2026, İsmet + 2 fotoğraf) ✓ takıldı

| # | Ölçü |
|---|---|
| 6.1 Gövde | 83,5 × 5,9 × 11,5 |
| 6.2 Montaj deliği | 1 × Ø4,2, gövdenin içinden geçiyor |
| 6.4 Delik konumu | uzun kenarların ortasında; kenardan kenara mesafeler 23,5 ve 56,2 → merkez uçlardan ≈ 25,5 ve 58 |
| 6.5 Vidalar | 12 adet, 5 mm adım |

- **Bütün vidalar aynı pirinç gövdede → elektriksel olarak ortak.** Yalnız GND yıldız noktası olarak kullanılır.
- Plaka: `plaka_bara` (yalıtım + 2,5 mm yan kenarlar dönmeyi önler). Plaka → A1-R10 ve A3-R10 (2 × M3×8, bara altında). Bara → A2-R10 boss'una M3×20.
- Yeri: SMPS klemenslerinin arkasında, X −96,6…−13,1, Y ≈ 229; SMPS V− klemensine en kısa yol.
- **+24 V dağıtımı:** 12'li sultan klemens 10'a kesildi (≈80 mm, köprülü, besleme ortadan 12 AWG), `plaka_klemens` ile S1 R4–R7'de. ✓ takıldı.

## 6. Ön panel parçaları (08.12.2026, İsmet + fotoğraflar) → `on_panel_baski/on_panel.stl` (250 × 130, 4 mm; ön yüz tablada) · ✓ basıldı, parçalar sorunsuz oturdu (08.12)

Koordinat: önden bakış, x panel ortası 0 (sol −), z panel altı 0.

| Parça | Ölçü | Panelde |
|---|---|---|
| **Nextion NX4832K035** | PCB 100,5 × 55 × 1,5. Görünür alan 76,4 × 52 (kart kenarına sol 14,2 / sağ 9,9 / üst-alt 1,5). Cam önü → PCB önü 3,6. 4 × Ø3,3 köşe deliği, kenar boşluğu 1,3 → merkezler 94,6 × 49,1. Arkada en yüksek parça 5,3 (konnektör, sağ kısa kenarın ortası; önden bakınca sağda). Rezistif dokunmatik. | Kart merkezi x −70, z 80 (sol duvara 1,75 pay). Pencere 76,4 × 52, kart merkezinin 2,15 sağında, önde pah. 4 × Ø7 distans **3,9** (cama baskı olmasın), Ø2,6 kör kılavuz (önde 1,2 et), M3×6. Kablo fişten hemen arkaya kıvrılır. |
| **Acil stop Drn958** | M16×1 diş, dişli boy 9,5; kafa Ø33 × 14 (önde); panel arkası 29,5 ± 0,5; çentik yok | Ø16,3, x −4, z 95 (sütun Nextion konnektörüne pay için −6 → −4) |
| **Enkoder KY-040 (EC11)** | Kart 26,7 × 19 × 1,3; 2 × Ø3,1 delik (sağ kenar; boşluk sağa 1, üste 3,8 / alta 3). Mil merkezi: sola 8, sağa 10,3, alta ≈11 (10 + 14,7 = 24,7 ölçüldü, fark paylaştırıldı). Kart önü → boyun ucu 13; boyun Ø6,6 × 6,8 (M7); gövde 11,8 × 11,5 × 6,2; mil 27 (kart önünden), D tipi; dönme tırnağı yok; header 90° üst kenarda, 5 pin | Ø7,2, x −4, z 52. Arkada **12,3 × 12,0 × 1,5 kare cep** = dönme engeli, panel 2,5'e iner → önde 4,3 diş. Kart vidasız (somun tutar). Header'a dupont takılmaz (acil stop somununa değer) → kablo pine lehim + makaron, arkaya kıvır. Kart z 41…68. |
| **Topuz** (tasarlandı) | Ø28 × 18, tırtıllı, etekli (Ø15 × 4), D delik Ø6,0 / düz 4,5 / D boyu 7, pay 0,15 | `topuz_baski/topuz.stl`; önce `topuz_test.stl` ile milin oturması denenir |
| **OUT – DC180 ışıklı yaylı buton** (Direnc.net) | Gövde Ø15,4, diş 12; ön çerçeve Ø17,5, basılmamış 6 yükseklik, basma yüzü Ø12,8; panel arkası 23,5; somun Ø18,1; çentik yok; LED'li 4 bacak. LED **dirençsiz** (diyot modunda yandı) | Ø15,9, x 5, z 18; "OUT" yazısı z 5,5. Faston yerine lehim. LED: IO48 → 220 Ω → LED+ (v1.1 kartta 38). İşlev: bas aç (ayarla → INA226 doğrula → röle/Q11) / bas kapat; LED sönük=kapalı, sürekli=açık, yavaş=doğrulanıyor, hızlı=hata |
| **Born jak 4 mm büyük boy** ×6 (Direnc.net kırmızı/siyah) | M4 saplama (Ø3,8), diş 14,4; başlık Ø15 × 15,6; somun 7,5; arkada 20,2; çentik yok; lehim uçlu. Akım değeri sayfada yok (tipik 10–15 A) | Ø4,4; x 34 / 69 / 104; + z 80, − z 54. **CH1: 12 AWG halka pabuç iki somun arasına**, lehim ucu kullanılmaz; 10 A üstü ilk denemede sıcaklık kontrolü |
| **Toggle** ×3 (DC153 benzeri, vidalı uçlar) | Boyun Ø11,5 × 9 (M12); gövde 28,8 × 15,3 (uzun kenar dikey varsayıldı, kol yukarı/aşağı); panel arkası 28,2 (+ pabuç ≈ 38–40); kol 16,8; çentik yok | Ø12,2, z **32** (27'den; gövde z 17,6…46,4, LED somununa 2, banana − somununa 4 pay). CH3 plakası panelden ≥ 42 geride kalmalı |
| **IC-224 LED soketi** ×3 | Diş Ø7,5 × 6,6; yaka Ø9; somun 11; arkada 14,5 (bacaklar dahil) | Ø7,9, z 10 (toggle altı). Arkada **Ø12,5 × 1 cep** → somuna 3,6 diş. Devre: toggle modül tarafı → 3,3 kΩ → LED → GND |
| **INMP441** (internetten, modül gelmedi) | Yaygın kart Ø14 yuvarlak (iki yanı 12'ye düz) ya da 14 × 14 kare, ≈1,6 kalınlık; 2 × 3 pin (2,54 adım, sıralar arası 7,62); alt portlu → ses deliği kartın ortasında, çipin karşı yüzünde | Ø2,5 delik x −16, z 30; arkada 14,5 kare yuva × 3 (Ø14 ve 14 × 14 ikisi de oturur). Delikli yüz panele, header pinleri arkaya; araya köpük conta. Gelince ölçü doğrulanacak |
| **USB-PD UCC-316** (07.12) | Çerçeve 89 × 41 × 5, gövde 59 × 30,4 × 16 | Kesim 59,6 × 31 R2, 2 × M3 72,9 aralık, x −72, z 33 |

## Bekleyenler

- INMP441 gelince ölçü doğrulaması (yuva 14,5 kare).
- Topuz test baskısı → mil payı (0,15) ve D ölçüsü teyidi.
- Toggle kol yönünün teyidi (uzun kenar dikey mi).
- Röle kartı (≈44 × 55) ölçüleri ve plakası. Kontrol kartı için 4 ek M3 insert + 4 × 25 mm erkek-dişi aralayıcı.
- CH3 boost gelince plaka (ön sağ; toggle arkası ≈40 → plaka Y ≥ 42).
