# LAB PSU — Proje Özeti (Rev F · 03.12.2026, tava güncellemesi)

Projenin verilen kararlarının özeti. Yeni sohbetlerde başlangıç noktası olarak kullanılır.

## Kanallar
| Kanal | Modül | Aralık | Shunt / INA226 | Röle | Koruma | CC |
|---|---|---|---|---|---|---|
| CH1 | 300 W 20 A buck (Robocombo), güç yolu 12 AWG | 1.25–22 V / 20 A | 3×5 mΩ ∥ ≈1.67 mΩ / 0x40 | K1 JQX-15F 24 V 30 A | CB1 20 A (arka panel) + P6KE33A | modülün CC potu ≈20 A + yazılım OCP (INA226 ALERT) |
| CH2 | LM2577 + LM2596 buck-boost | 1.25–30 V / 3 A | 20 mΩ / 0x41 | K2 HJR-3FF 5 V 10 A | F2 5 A + P6KE39CA | U13 INA139 (RL 47k) + U20A LM358 |
| CH3 | 400 W 15 A boost (10–60 V giriş, Voltaj.net) | 24–55 V / 3 A (giriş ≈ 7.5 A) | 20 mΩ **eksi hatta** / 0x44, VBUS R34/R35 100k bölücü + 39 V zener | **Q11 IRF540 (N'siz, 77 mΩ ≈ 0.7 W → TO-220 soğutucu)**, kapı U23 PC817 (LED RLY_GND üzerinden) | F3 5 A + 1.5KE68A | U22A LM358 ×48 (0.96 V/A) + U20B |
| Giriş | Mervesan MT-200-24 SMPS 24 V 8.3 A (199 W; aşırı yükte kilitlenir → AC kes-aç) | — | 2×5 mΩ ∥ = 2.5 mΩ / 0x45 | — | F1 10 A, IEC C14 sigortalı+anahtarlı (**T3A gecikmeli seramik**, kalkış akımı 60 A), RT1 NTC 20 Ω | — |

Yardımcı: U15 MP1584 12 V (fan), U16 LM2596 5 V ray, **U17 USB-PD soketi** (PD3.0 Type-C + 2×USB-A, 12–24 V giriş, 18 W) +24 V barasından F4 2 A sigortayla. Eski LM2596S çift USB + QC3.0 modülleri çıkarıldı.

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
MIC_BCLK 45 · MIC_WS 46 · MIC_SD 38 (v1.1 kartta 48). Boş: IO48 (ya da IO38).

I2C0: INA226 0x40/41/44/45, MCP4725 0x60/0x61, AHT10 0x38. I2C1: MCP4725 0x60 (CH3).
INA226: CONFIG 0x4527, CAL CH1 3072 / CH2 2560 / CH3 2560 / giriş 2048. U7 VBUS = VO3+ × ½ (vbus_gain ≈ 2.12, kalibrasyonda düzeltilir).
INA modülleri: R100 sökülür, fazla pull-up'lar sökülür, giriş filtresi yok, modül shunt'ın yanına (Kelvin ≤ 5 cm).

## Sürücüler ve güvenlik
- Q1–Q5 BC337-40, taban 1 kΩ + 10 kΩ B-E; flyback 1N5819; D4 1N5819 (ESP 5 V).
- Röle bobinleri RLY_GND üzerinden Drn958 (NC, bas-kilitle) ile GND'ye döner; R56 10k RLY_GND→3V3; D5 1N4148 → IO3.
- Röle sırası: **DAC ile ayarla → INA226 ile doğrula (±%5) → röleyi çek** (CH3'te Q11'i iletime sok).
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
Kaynak: `lab_psu_nextion/spec.py` → `build.py` (resimler) + `gen_layout.py` (`nx_layout.h`). `main.c`'de `DEMO_MODEL 1` ile donanımsız denenebilir.

## Mekanik
OpenSCAD parametrik kasa, 256×256 tabla, PETG (~1.1 kg).
- Gövde birleşimleri: **18 × M3×4.5 pirinç insert** (Robo90; `INSERT_D = 4.0`, 6 mm derin) — tava tırnakları 6, panel bossları 12. Panel/kapak vidaları M3×8.
- **Rev F kasa:** USB braketi kalktı; ön panelde ekranın altında USB-PD soketi kesimi (çerçeve 91×43, kesim `USB_KESIM` 83×35 — ölçülecek, içten 2 mm'ye inceltilmiş geçme cebi). Ekran 8 mm yukarı (`EKRAN_Z = 80`), LAB PSU yazısı sol üste, MIC x −16 / z 30, alt vidalar x −119 / −22 / 85.
- **Tava (03.12):** SMPS 160×97.7×30 solda, klemensler arkada; X −107…−9.3, Y 42…202. Alttan 4×M3×10 (montajda denendi: M3×8 SMPS'in çekme dişinde az kalıyor; M3×10 ≈5 mm girer = datasheet diş derinliği sınırı, istenirse başın altına M3 pul), Ø10×2 ped, delik deseni 78×32. ✓ Takıldı (04.12). Havalandırmalı yüzü sol duvara bakar → 15 mm boşluk + taban, ray ve kapak yarıkları.
- Modüller **adaptör plakalarıyla montaj ızgarasına** bağlanır: 20.32 mm adım (8×2.54), Ø7×5 boss, Ø2.6 kılavuz, 66 boss. Kaburgalar 2×3 mm. Plakalar modül ölçüleri gelince basılacak; tava şimdi basılabilir (önce `test_parcasi`).
- Yerleşim: CH1 sağ arka (fanın önü), CH2 sol arka, CH3 sağ ön, röle + Q11 sol ön, kontrol kartı ortada (**en fazla 90×70**), 5 V / 12 V buck sağ kenar, bariyer klemens SMPS klemenslerinin arkası.
- Arka panelde **USB-C programlama portu** (`USBC_X = 30`, `USBC_Z = 60`, kesim 16×10, M3 delikleri 28 mm aralıklı; ölçülecek): 30 cm panel uzatma kablosu ESP32-S3'ün USB'sine. Arka panel etiketi "230V AC T3A".
- Sap pivotu M5×25 + 2 somun (+ M5 pul). Acil stop deliği Ø16 (Drn958). Ön panelde MIC deliği Ø2.5 + arka yuva.

## BOM — sepetlere göre (03.12.2026)
Elde olan 31 kalem "Var"; kalan kalemlerin siparişi verildi (Direnc.net, Robotistan, Voltaj.net; üçünde de kargo ücretsiz). Durum dosyası: `lab_psu_bom_durum.json`.
Sepetlere eklenenler: CH1 için 12 AWG silikon (2 çift), M5 pul, arka panel USB-C uzatma kablosu, Q11 TO-220 soğutucu, AC giriş için T3A gecikmeli seramik sigorta ×2, yedekler (INMP441, 20 mΩ, MCP4725, IRF540 ×4, PC817, 1.5KE68A, sigortalar…).
INA139 SOT-23-5: adaptör stokta yok → ince telle plakete lehim.

## Dosyalar
lab_psu_sema_revF.pdf · lab_psu_bom.html · lab_psu_fw (ESP-IDF) · lab_psu_nextion · lab_psu_kasa (OpenSCAD + STL) · 3d_onizleme_etkilesimli.html
Çevrimiçi: 3B ön izleme https://claude.ai/artifact/S7obEwzM5RpAH8fY76Jg9U · tuval https://claude.ai/artifact/5NTnt4oQKzjYvHSEDJ9aMd

## Açık işler
1. Nextion HMI'yi kurup DEMO_MODEL ile test etmek
2. MCP4725 / INA226 sürücüleri, kapalı döngü gerilim düzeltmesi
3. Röle sırası, enkoder, koruma mantığı (OVP / KES gecikmesi / genel sınırlar, toplam ≈190 W), kalibrasyon ve NVS kaydı
4. PCB'ye (KiCad) geçiş
5. Kasa: USB-PD soketi gövdesi (`USB_KESIM`) ölçümü; modül ölçüleri gelince adaptör plakaları (CH1, CH2, CH3, buck'lar, bariyer klemens)
