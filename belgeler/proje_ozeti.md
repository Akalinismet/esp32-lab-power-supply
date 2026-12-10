# LAB PSU — Proje Özeti (şema Rev H · 08.12.2026)

Projenin verilen kararlarının özeti. Yeni sohbetlerde başlangıç noktası olarak kullanılır.
Kaynak dosyalar GitHub'da: https://github.com/Akalinismet/esp32-lab-power-supply

## Kanallar
| Kanal | Modül | Aralık | Shunt / INA226 | Röle | Koruma | CC |
|---|---|---|---|---|---|---|
| CH1 | 300 W 20 A buck (Robocombo), güç yolu 12 AWG | 1.25–22 V / 20 A | 3×5 mΩ ∥ ≈1.67 mΩ / 0x40 | K1 JQX-15F 24 V 30 A | CB1 20 A (arka panel) + P6KE33A | modülün CC potu ≈20 A + yazılım OCP (INA226 ALERT) |
| CH2 | LM2577 + LM2596 buck-boost (XW036FR4; kendi CC potu en yüksekte) | 1.25–30 V / 3 A | 20 mΩ / 0x41 | K2 HJR-3FF 5 V 10 A | F2 5 A + P6KE39CA | U13 INA139 (RL 47k) + U20A LM358 |
| CH3 | 400 W 15 A boost (10–60 V giriş, Voltaj.net) | 24–55 V / 3 A (giriş ≈ 7.5 A) | 20 mΩ **eksi hatta** / 0x44, VBUS R34/R35 100k bölücü + 39 V zener | **Q11 IRF540 (N'siz, 77 mΩ ≈ 0.7 W → TO-220 soğutucu)**, kapı U23 PC817 (LED RLY_GND üzerinden) | F3 5 A + 1.5KE68A | U22A LM358 ×48 (0.96 V/A) + U20B |
| Giriş | Mervesan MT-200-24 SMPS 24 V 8.3 A (199 W; aşırı yükte kilitlenir → AC kes-aç) | — | 2×5 mΩ ∥ = 2.5 mΩ / 0x45 | — | F1 10 A, IEC PNF201-GFS (EMI filtre + sigorta + anahtar, vidalı; **T3A gecikmeli seramik**, kalkış akımı 60 A), RT1 NTC 20 Ω | — |

Yardımcı: U15 MP1584 12 V (fan, LM358), **U16 MP1584 5.1 V** lojik ray, **U17 USB-PD soketi UCC-316** (PD3.0 + 2×USB-A, 12–24 V) F4 2 A sigortayla.
**+24 V dağıtım:** 10'lu sultan klemens (köprülü, besleme ortadan 12 AWG). **GND:** 12 vidalı pirinç bara = yıldız noktası (kontrol GND tek kabloyla).
**Kanal LED'leri:** toggle'ın modül tarafı → 3.3 kΩ → 5 mm LED (IC-224 metal soket, toggle altında) → GND.

Kanal başına modül girişinde ağır hizmet toggle (SPDT ON-ON, ON-OFF olarak) → denetleyiciden bağımsız kesme.
**CH3 alt taraf:** 55 V'ta INA226/INA139/HJR-3FF sınır dışı ve 60 V yüksek taraf ölçüm entegresi TR stoklarında yok → shunt + çıkış anahtarı eksi hatta. J3− başka kanalın eksisine bağlanmaz.
Ters akım diyotları D1–D2 takılmıyor (VBUS diyottan önce = IN− ölçülür).

## Gerilim ayarı (pot + Rinj yöntemi)
`Vout = Vtaban + (Vref − Vdac)·k`, `k = R1/Rinj`, `Vtaban = Vref·(1+R1/R2)` (pot ile).
- DAC = 0 V → EN YÜKSEK gerilim. **MCP4725 EEPROM = 4095 (min)**.
- Hedef: CH1 k 6.29 / Vtaban 14.1 V · CH2 k 8.71 / 19.2 V · CH3 k 9.39 / 31.5 V / Rinj ≈ 5.0k (R1 47k ise; Vref 2.5 V varsayımı — UC3843 tipi, FB'de ölçülecek).
- R1, iki DAC noktasında ölçülen k ile bulunur (R1 = k_ölçülen × Rinj_deneme); Rinj = R1/k_hedef.
- Rinj doğrudan FB pedine; DAC ucuna 100 nF; FB'ye kondansatör yok.
- CH2: LM2577 kademesi ≈33–34 V sabit, enjeksiyon LM2596 FB'sine. CH1: CC potu ≈20 A'de kalır.
- Yazılım: 2 nokta kalibrasyon + INA226 ile yavaş kapalı döngü (MCP4725 referansı VDD olduğu için).

## ESP32-S3 pinleri (DevKitC-1 N16R8)
SDA0 8 · SCL0 9 · SDA1 10 · SCL1 11 · NX_TX 17 · NX_RX 18 · ENC_A 4 · ENC_B 5 · ENC_SW 6 · OUT_BTN 7 · ESTOP_SNS 3 ·
ALERT1/2/3 12/13/14 · ISET1/2/3 16/39/15 · RLY1/2/3 21/40/41 · FAN_PWM 42 · BUZZER 47 · NTC1/2 1/2 ·
MIC_BCLK 45 · MIC_WS 46 · MIC_SD 38 · **OUT_LED 48** (Rev H; v1.1 kartta MIC_SD 48 / OUT_LED 38). Boş GPIO kalmadı (IO43/44 debug).

I2C0: INA226 0x40/41/44/45, MCP4725 0x60/0x61, AHT10 0x38. I2C1: MCP4725 0x60 (CH3).
INA226: CONFIG 0x4527, CAL CH1 3072 / CH2 2560 / CH3 2560 / giriş 2048. U7 VBUS = VO3+ × ½ (vbus_gain ≈ 2.12, kalibrasyonda düzeltilir).
INA modülleri: R100 sökülür, fazla pull-up'lar sökülür, giriş filtresi yok, modül shunt'ın yanına (Kelvin ≤ 5 cm).

## Sürücüler ve güvenlik
- Q1–Q5 BC337-40, taban 1 kΩ + 10 kΩ B-E; flyback 1N5819; D4 1N5819 (ESP 5 V).
- Röle bobinleri RLY_GND üzerinden Drn958 (NC, bas-kilitle) ile GND'ye döner; R56 10k RLY_GND→3V3; D5 1N4148 → IO3.
- Röle sırası: **DAC ile ayarla → INA226 ile doğrula (±%5) → röleyi çek** (CH3'te Q11'i iletime sok).
- **OUT butonu (DC180 ışıklı yaylı):** her basış aç / kapa; açarken yukarıdaki sıra, kapatırken hemen keser; acil stop basılıyken açmaz. LED (IO48 → 220 Ω, dirençsiz LED): sönük = kapalı, sürekli = açık (röle çekildikten sonra), yavaş = doğrulanıyor, hızlı = hata + buzzer.
- Acil stop basılıyken sesli/ekran ayar komutları kilitli, kapatma komutları çalışır.
- Kodda sabit sınırlar: kanal V/I aralıkları, toplam ≈190 W (SMPS %110 üstünde kilitlenir, ancak şebeke anahtarıyla geri gelir), 75 °C'de kes, giriş 15 A, fan tam devir 60 °C.

## Sesli komut (ESP-SR 2.x, WakeNet "Hi ESP" + MultiNet7 EN)
İki adımlı: "Hi ESP" → "channel two voltage" → "twelve point five" → "confirm".
Değer listeleri çalışırken yüklenir (MultiNet ≤ ~200 komut). Gerilim: 10 V altı 0.1 V, üstü 0.5 V; CH3 0.5 V (24–55 V); akım CH2/CH3 0.1 A (0.1–3.0), CH1 0.5 A.
"up/down a little" ±0.1 V onaysız; "up/down one volt" onaylı. Kapatma komutları onaysız. **"output on" komutu yok.**

## Nextion arayüzü (NX4832K035_011, 480×320) — bileşensiz
Sayfalar: 0 main · 1 kanal · 2 grafik · 3 koruma · 4 sistem · 5 kp (tuş takımı) · 6 ses · 7 estop. Alt menü GENEL · KANAL · GRAFİK · KORUMA · SİSTEM.
HMI'de yalnız 8 sayfa + 8 arka plan resmi + 6 font (iso-8859-9; Inter 12/16, Consolas 16/24/32/48) + grafik sayfasında **tek dalga formu** (s0, id 1).
Program.s: `baud=115200`, `sendxy=1`. ESP tüm değişken yazıları `xstr`, çubukları `fill` ile çizer; dokunma koordinatları `nx_layout.h` bölgeleriyle eşlenir.
Kaynak: `nextion/lab_psu_nextion/spec.py` → `build.py` (resimler) + `gen_layout.py` (`nx_layout.h`). `main.c`'de `DEMO_MODEL 1` ile donanımsız denenebilir.
**09.12: HMI metinden üretiliyor (nxwright, Apache 2.0):** kaynak `nextion/hmi/` (app.toml, program.nx, pages/*.page.toml, fonts/*.zi, pictures/) → `nxwright build hmi lab_psu.HMI` / `nxwright compile hmi lab_psu.tft --download` (Nextion Editor 1.68.2 firmware'i; bulut ortamında nextion.tech'e erişim yok, TFT Windows'ta derlenir). Ekran yönü 90° (ters çıkarsa `nxwright device hmi --rotation 270`). S12 = Inter 13 px (12'de büyük Türkçe harflerin noktaları kırpılıyordu), M fontları DejaVu Sans Mono Bold (Consolas yerine). Simülatörde 8 sayfa + xstr / waveform doğrulandı (`nextion/hmi_onizleme.png`).

## Mekanik (OpenSCAD parametrik, 256×256 tabla, PETG ~1.1 kg)
- **Basılan ve takılan:** tava, U kapak, arka panel, **ön panel (08.12)**, sap (kollar + 2 parçalı boru), ayaklar (PLA + keçe), adaptör plakaları (CH1, CH2-M2, MP1584 ×2, GND bara, +24 V klemens).
- **Bağlantılar:** **22 × M3×4.5 pirinç insert** (tava tırnakları 6, panel bossları 12, kontrol kartı plakası 4; `INSERT_D = 4.0`, 6 mm). Panel/kapak vidaları M3×8. SMPS alttan 4 × M3×10.
- **Tava:** SMPS solda (X −107…−9.3, Y 42…202, klemensler arkada). Montaj ızgarası 20.32 mm adım (8 × 2.54), S1–S6 × R1–R10 + SMPS arkasında A1–A3; Ø7 × 5 boss, Ø2.6 kılavuz.
- **Yerleşim:** CH1 S4/S6 × R8/R9 (sağ arka), CH2 M2 plaka (S2-R8, S1-R9), MP1584 5 V S6-R4/R5 ve 12 V S6-R6/R7, GND bara A1–A3 R10, +24 V klemens S1 R4–R7. Bekleyen: röle + Q11 kartı (sol ön ≈ 44 × 55), CH3 (sağ ön).
- **Kontrol kartı (08.12):** 2 × 10×10 cm delikli plaket, iki katlı ara kat (x 16…116, y 77…177). `plaka_kontrol` S3/S5 × R4/R7'ye 4 × 42 mm metal aralayıcıyla; 1. kat z 60, 2. kat 4 × 25 mm erkek-dişi aralayıcıyla z 86.6 (köşe boss'larında insert). Alt kat analog/güç (MCP4725 ×3, LM358 ×2, Q1–Q5, CH2 ölçümü RS2 + U6 + U13), üst kat dijital (ESP32, AHT10, ön panel konnektörleri). Katlar arası 3 × JST-XH 7 pin (J20A güç + I2C0, J20B I2C1 + ISET + ALERT2 + ESTOP_SNS, J20C sürücüler; düz kablo, RLY_GND alt katta kalır). Lehim sırası: `belgeler/kontrol_karti_lehim_sirasi.md`. Ayrıntılı yerleşim + tel listesi: `belgeler/kontrol_karti_tel_listesi.md`, görseller `kasa/onizleme/kontrol_karti_alt_kat.png` / `_ust_kat.png` (09.12).
- **Ön panel (08.12, takıldı):** Nextion (kart merkezi x −70 / z 80, pencere 76.4 × 52, distans 3.9 mm — rezistif cama baskı yok), Drn958 acil stop (Ø16.3, x −4 / z 95), KY-040 enkoder (Ø7.2, arkada kare cep = dönme engeli, x −4 / z 52) + 3D baskı topuz Ø28 (D mil Ø6/4.5), DC180 OUT (Ø15.9, x 5 / z 18), 4 mm born jak büyük boy ×6 (Ø4.4; x 34/69/104, + z 80, − z 54; CH1'de 12 AWG halka pabuç), toggle ×3 (Ø12.2, z 32), IC-224 LED ×3 (Ø7.9, z 10, arkada Ø12.5 × 1 cep), INMP441 (Ø2.5, x −16 / z 30, 14.5 kare yuva), USB-PD UCC-316 (59.6 × 31, 2 × M3 72.9, x −72 / z 33).
- **Arka panel (basıldı):** IEC PNF201-GFS kesim 30 × 49 R3 + 2 × M3 40 mm, CB1 D delik Ø10.6 / 10, USB-C programlama portu (yarıklı vida delikleri, 30 cm uzatma → ESP USB), fan Marxlow 6015 12 V (içeri üfler). Etiket "230V AC T3A".
- Sap pivotu M5×25 + 2 somun (+ M5 pul), 24 dişli yıldız kilit (15° adım).

## Kablo kesitleri
- 12 AWG: CH1 çıkış + dönüş, SMPS → +24 V klemens / GND bara. 16 AWG: AC, modül girişleri, CH2/CH3 çıkış.
- 24 AWG: sinyaller, bobinler, 5 V dalları; +5 V ana hat 24 AWG ×2. 0.7 mm dış çaplı ince tel 24 V güç için kullanılmaz (3V3 / 5 V dalları için olur).

## BOM — durum (08.12.2026)
Siparişler verildi (Direnc.net, Robotistan, Voltaj.net). Bekleyen: CH3 modülü, INMP441. Ön panel ve kontrol kartı için yeni alım yok (DC180, born jak, IC-224, 10×10 plaket, aralayıcılar, insertler elde). Durum: `bom/lab_psu_bom_durum.json`.
INA139 SOT-23-5: adaptör stokta yok → ince telle plakete lehim.

## Dosyalar
**GitHub:** https://github.com/Akalinismet/esp32-lab-power-supply · yerel kopya `Lab-PSU-Project\lab-psu-repo\repo`.
`donanim/sema/lab_psu_sema_revH.pdf` · `bom/lab_psu_bom.html` · `firmware/lab_psu_fw` (ESP-IDF) · `nextion/lab_psu_nextion` · `kasa/openscad/lab_psu_kasa.scad` + `kasa/stl` + `kasa/step` + `kasa/onizleme` · `belgeler/olcumler.md`.

## Açık işler
1. `lab_psu.HMI`'den TFT derleyip (Nextion Editor ya da `nxwright compile`) ekrana yüklemek, DEMO_MODEL ile test etmek
2. MCP4725 / INA226 sürücüleri, kapalı döngü gerilim düzeltmesi
3. OUT butonu + LED durum makinesi, röle sırası, enkoder, koruma mantığı (OVP / KES gecikmesi / genel sınırlar, toplam ≈190 W), kalibrasyon ve NVS kaydı
4. Kontrol kartını (2 kat) lehimlemek, röle kartı ölçüleri ve plakası
5. CH3 modülü gelince: ölçü + plaka, FB'de Vref ölçümü; INMP441 gelince yuva doğrulaması; topuz test baskısı
6. PCB'ye (KiCad) geçiş
