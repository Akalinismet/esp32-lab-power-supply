# Kontrol kartı — yerleşim ve tel listesi (Rev H, 09.12.2026)

İki adet 100 × 100 mm delikli plaket (39 × 39 delik, 2.54 mm). Koordinatlar **(sütun, satır)**, üstten bakış:

- Sütun 0 = sol (klemens / SMPS tarafı).
- Satır 0 = ön (ön panel tarafı).

Görseller:

- `kontrol_karti_alt_kat.png`: alt kat, analog ve güç.
- `kontrol_karti_ust_kat.png`: üst kat, dijital ve kullanıcı arayüzü.

Montaj delikleri Ø3.2 mm. Köşelerde (4,4), (96,4), (4,96), (96,96) mm, kenar ortalarında (50,4), (50,96) mm. Delikler dişi header ve konnektör konumlarına çakışmaz.

> Lehimden önce: ESP32-S3-DevKitC-1'in iki header'ı arasındaki mesafeyi kendi kartında ölç (çizimde 9 delik = 22.86 mm). INA226, MCP4725 ve AHT10 modüllerinin pin sırası satıcıya göre değişebilir; çizimdeki sırayı kendi modülünle karşılaştır.

---

## 1. Katlar arası bağlantı — J20A / J20B / J20C (3 × JST-XH 7 pin)

Üç adet 7 pinli JST-XH (2.50 mm adım) konnektör. Her iki katta **aynı konumda ve aynı yönde**:

| Konnektör | Konum (sütun, satır) | Not |
|---|---|---|
| J20A | sütun 1, satır 13–19 | güç + I2C0 |
| J20B | sütun 4, satır 13–19 | I2C1 + analog + giriş sinyalleri |
| J20C | sütun 1, satır 22–28 | sürücü çıkışları |

- Pin 1 önde (küçük satır numarası). Kilit duvarı sağa (sütun +) bakar.
- Kablo **düz**: 1→1, 2→2 … Her iki uçta XH dişi yuva, ~6 cm.
- XH adımı 2.50 mm, plaket 2.54 mm. 7 pinde fark 0.24 mm, bacaklar hafif zorlanarak girer. Lehimden önce plakete oturt, bacakları zorlamadan girene kadar konnektörü hafifçe sağa-sola yayarak yerleştir.

| Konnektör | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| **J20A** | +5V | GND | +3V3 | GND | SDA0 (IO8) | SCL0 (IO9) | GND |
| **J20B** | SDA1 (IO10) | SCL1 (IO11) | GND | ISET2 (IO39) | ISET3 (IO15) | ALERT2 (IO13 ← U6) | ESTOP_SNS (IO3 ← D5) |
| **J20C** | RLY1 (IO21) | RLY2 (IO40) | RLY3 (IO41) | FAN_PWM (IO42) | BUZZER (IO47) | GND | boş |

Neden bu dağılım:

- Her konnektörde en az bir GND var. Sinyallerin dönüş yolu kendi kablosunda kalır.
- I2C hatları GND'ye komşu.
- ISET PWM hatları (analog filtreye gidiyor) röle sinyallerinden ayrı konnektörde.

**Önceki 2×8 / 2×10 plandan farklar:**

- RLY_GND katlar arasından geçmiyor. Acil stop konnektörü, R56 ve D5 alt katta duruyor; üst kata yalnızca ESTOP_SNS gidiyor.
- Alt kattaki U6'nın ALERT çıkışı J20B-6 üzerinden geçiyor.

---|---|---|---|---|---|
| 1 | +5V | 5V (D4 öncesi) | 2 | GND | — |
| 3 | +3V3 | 3V3 | 4 | GND | — |
| 5 | SDA0 | IO8 | 6 | SCL0 | IO9 |
| 7 | SDA1 | IO10 | 8 | SCL1 | IO11 |
| 9 | ISET2 | IO39 | 10 | ISET3 | IO15 |
| 11 | RLY1 | IO21 | 12 | RLY2 | IO40 |
| 13 | RLY3 | IO41 | 14 | FAN_PWM | IO42 |
| 15 | BUZZER | IO47 | 16 | ESTOP_SNS | IO3 (← D5) |
| 17 | ALERT2 | IO13 (← U6) | 18 | GND | — |
| 19 | boş | — | 20 | boş | — |

**Önceki 2×8 plandan farklar:**

- RLY_GND artık J20'den geçmiyor. Acil stop konnektörü, R56 ve D5 alt katta duruyor; üst kata yalnızca ESTOP_SNS gidiyor.
- Alt kattaki U6'nın ALERT çıkışı J20 üzerinden geçiyor.

---

## 2. Alt kat — analog / güç

### Parça listesi ve konumlar

| Ref | Değer | Konum (sütun, satır) | Not |
|---|---|---|---|
| J_PWR | 3 pin vidalı klemens | 37, 19–21 | 1 +12V · 2 +5V · 3 GND (bara) |
| C52 | 100 µF 25 V | 33, 21 | +12V girişi |
| RS2 | 20 mΩ 2512 | 4–11, 34–35 | CH2 shunt, kablolar doğrudan uçlarına |
| U6 | INA226 modülü (0x41) | 3–10, 26–31 | dişi header; IN+/IN− (5–6, 32) RS2'ye Kelvin |
| U13 | INA139 (SOT-23-5 adaptörle) | 12–14, 29–32 | V+ ve IN+ = RS2+ |
| RL | 47 kΩ | 12, 27 | U13 OUT → GND |
| U9 | MCP4725 (0x60, I2C0) | 7–12, 21–24 | VDAC1 → J_CH1 |
| U10 | MCP4725 (0x61, I2C0) | 15–20, 21–24 | VDAC2 → J_CH2 |
| U11 | MCP4725 (0x60, I2C1) | 23–28, 21–24 | VDAC3 → J_CH3 |
| R32, R33 | 4.7 kΩ | 29, 23 | I2C1 pull-up → +3V3 |
| C (×3) | 100 nF | her DAC OUT pininin yanında | OUT → GND |
| U20 | LM358 (DIP-8 soket) | 27–30, 13–16 | A = CH2 CC, B = CH3 CC |
| U22 | LM358 (DIP-8 soket) | 33–36, 13–16 | A = CH3 ×48, B kullanılmıyor |
| C53, C54 | 100 nF | U20 / U22 pin 8 yanında | +12V dekuplaj |
| R41, R42, R43, C41, C42 | 10k, 10k, 10k, 1 µF, 1 µF | 21, 11 sırası | ISET2 RC filtresi |
| R41′, R42′, R43′, C41′, C42′ | aynı değerler | 21, 9 sırası | ISET3 RC filtresi |
| R40, C43, D6, R44 | 10k, 10 nF, 1N4148, 1k | 21, 14–16 | CH2 CC |
| R40′, C43′, D7, R44′ | aynı değerler | 32, 11–12 | CH3 CC |
| R45, R46, R47 | 1k, 1k, 47k | 31, 18 | U22A ×48 |
| Q1 … Q5 | BC337-40 | 6 / 10 / 14 / 22 / 26, satır 4–6 | sürücüler |
| R50/R51, R52/R53, R54/R55 | 1k taban / 10k B–E | Q1, Q2, Q3 üstünde (satır 7) | röle sürücüleri |
| R57/R58, R59/R60 | 1k / 10k | Q4, Q5 üstünde | fan, buzzer |
| R56, D5 | 10k, 1N4148 | 12, 2–3 | acil stop algılama |
| D11 | 1N5819 | 22–23, 35 | fan freewheel (J_FAN 1–2 arası) |
| BZ1, D12 | 5 V aktif buzzer, 1N4148 | 31–35, 3–7 | D12 buzzer'a ters paralel |
| J_RÖLE | 3 pin | 4–6, 1 | 1 K1 bobin− · 2 K2 bobin− · 3 U23 katot |
| J_ESTOP | 2 pin | 9–10, 1 | 1 RLY_GND · 2 GND (Drn958 NC kontak) |
| J_CH3 | 4 pin | 23–26, 1 | 1 VDAC3 · 2 CC_FB3 · 3 RS3+ · 4 GND |
| J_CH2 | 3 pin | 13–15, 37 | 1 VDAC2 · 2 CC_FB2 · 3 GND |
| J_FAN | 2 pin | 23–24, 37 | 1 +12V · 2 FAN− |
| J_CH1 | 2 pin | 29–30, 37 | 1 VDAC1 · 2 GND |

D8 ve D9 (röle bobin diyotları), U23 (PC817) ve R61 (330 Ω) **röle kartında** durur. Bu kart yalnızca bobinin eksi ucunu ve U23 LED katodunu anahtarlar.

### Alt kat bağlantıları (lehim tarafı yolları)

**Güç**

1. J_PWR-1 (+12V) → C52+ → U20-8, U22-8 → J_FAN-1.
2. J_PWR-2 (+5V) → J20A-1 ve BZ1+ (BZ1− Q5 kolektörüne gider).
3. J_PWR-3 (GND) için iki ayrı yol bu pinde birleşir:
   - **Analog GND:** U9, U10, U11 GND; U6 GND; U13 GND; RL; U20-4; U22-4; C41/C42/C41′/C42′; R46; DAC çıkış kondansatörleri; J_CH1/2/3 GND pinleri.
   - **Sürücü GND:** Q4 ve Q5 emiterleri, J_ESTOP-2, C52−.
4. J20A-3 (+3V3, üst kattan gelir) → U9, U10, U11 VCC; U6 VCC; R32/R33 üst uçları; R56 üst ucu.
5. J20A-2, J20A-4, J20A-7, J20B-3, J20C-6 → analog GND.

**I2C**

6. J20A-5 SDA0 → U9 SDA, U10 SDA, U6 SDA.
7. J20A-6 SCL0 → U9 SCL, U10 SCL, U6 SCL.
8. J20B-1 SDA1 → U11 SDA ve R32. J20B-2 SCL1 → U11 SCL ve R33.
9. U10'un A0 köprüsü 1'e (0x61). U9 ve U11'in A0 köprüsü 0'da (0x60), ama bu ikisi ayrı hatlarda.
10. U6 adres köprüsü: A0 = VS, A1 = GND → 0x41. U6 ALE → J20B-6.

**DAC çıkışları**

11. U9 OUT → J_CH1-1.
12. U10 OUT → J_CH2-1.
13. U11 OUT → J_CH3-1.

**CH2 ölçümü**

14. RS2 üst ucu (CH2 modül OUT+ tarafı) → U13 V+ ve IN+ → U6 IN+.
15. RS2 alt ucu (K2'ye giden taraf) → U13 IN− → U6 IN−.
16. U13 OUT → RL (47k) → GND. Aynı düğüm R40 üzerinden U20-3'e (U20A +) gider.

**CH2 akım sınırı (U20A)**

17. J20B-4 ISET2 → R41 → düğüm A (C41 → GND) → R42 → düğüm B (C42 → GND) → R43 → U20-2 (−).
18. C43 (10 nF): U20-2 ↔ U20-1.
19. U20-1 → D6 anot. D6 katot → R44 → J_CH2-2 (CC_FB2).

**CH3 akım sınırı (U22A + U20B)**

20. J_CH3-3 (RS3+) → R45 → U22-3 (+).
21. U22-2 (−) → R46 → GND. U22-2 → R47 → U22-1.
22. U22-1 → R40′ → U20-5 (U20B +).
23. J20B-5 ISET3 → R41′ → C41′ → R42′ → C42′ → R43′ → U20-6 (−).
24. C43′: U20-6 ↔ U20-7.
25. U20-7 → D7 → R44′ → J_CH3-2 (CC_FB3).
26. U22B kullanılmıyor: U22-5 → GND, U22-6 ↔ U22-7 (gerilim izleyici, salınmasın).

**Sürücüler**

27. J20C-1 RLY1 → R50 → Q1 B. R51: B–E. Q1 C → J_RÖLE-1. Q1 E → **RLY_GND**.
28. J20C-2 RLY2 → R52 → Q2 B. R53: B–E. Q2 C → J_RÖLE-2. Q2 E → **RLY_GND**.
29. J20C-3 RLY3 → R54 → Q3 B. R55: B–E. Q3 C → J_RÖLE-3. Q3 E → **RLY_GND**.
30. RLY_GND hattı: Q1/Q2/Q3 emiterleri, R56 alt ucu, D5 katodu ve J_ESTOP-1. Bu hatta başka hiçbir şey bağlanmaz.
31. J20C-4 FAN_PWM → R57 → Q4 B. R58: B–E. Q4 C → J_FAN-2. D11 katot J_FAN-1'e, anot J_FAN-2'ye.
32. J20C-5 BUZZER → R59 → Q5 B. R60: B–E. Q5 C → BZ1−. D12 BZ1'e ters paralel.

**Acil stop algılama**

33. J20B-7 ESTOP_SNS → D5 anot. D5 katot → RLY_GND.

Zincirin davranışı:

- Drn958 kapalıyken RLY_GND = 0 V olur; IO3 iç pull-up'a rağmen D5 üzerinden LOW okur.
- Basılınca kontak açılır, R56 RLY_GND'yi +3V3'e çeker:
  - IO3 HIGH olur.
  - Q1–Q3'ün Vbe değeri ≤ 0 olur.
  - K1 ve K2 bırakır, Q11 kapanır.

---

## 3. Üst kat — dijital / kullanıcı

### Parça listesi ve konumlar

| Ref | Değer | Konum | Not |
|---|---|---|---|
| U0 | ESP32-S3-DevKitC-1 N16R8 | J2 sütun 8, J1 sütun 17, satır 12–33 | 2 × 1×22 dişi header, USB arkaya, altına parça konmaz |
| D4 | 1N5819 | 21, 12 | +5V (J20A-1) → ESP 5V pini (J1-21) |
| C (5V) | 100 µF + 100 nF | 21, 10 | +5V girişi |
| U12 | AHT10 modülü (0x38) | 31–36, 30–35 | 1 VIN · 2 GND · 3 SCL · 4 SDA |
| R30, R31 | 4.7 kΩ | 21, 27 | I2C0 pull-up → +3V3 |
| R12, R13, R14 | 10 kΩ | 21, 25 | ALERT1/2/3 pull-up → +3V3 |
| R10, R11 | 10 kΩ %1 | 25, 15–16 | NTC bölücü üst direnci |
| C (NTC) | 2 × 100 nF | R10/R11 yanında | NTC düğümü → GND |
| R20, R21, R22 | 10 kΩ | 21, 5–6 | enkoder pull-up (SW, DT, CLK) |
| C (enkoder) | 3 × 10 nF | R20–R22 yanında | parazit filtresi |
| R23, C20 | 10 kΩ, 10 nF | 28, 3 | OUT butonu pull-up + filtre |
| R24 | 220 Ω | 28, 3 | IO48 → OUT LED+ |
| J_U8 | 4 pin | 4–7, 37 | giriş INA226 (0x45): 1 3V3 · 2 GND · 3 SDA0 · 4 SCL0 |
| J_U5 | 5 pin | 37, 24–28 | CH1 INA226 (0x40): 1 3V3 · 2 GND · 3 SDA0 · 4 SCL0 · 5 ALERT1 |
| J_NTC | 4 pin | 37, 14–17 | 1 NTC1 · 2 GND · 3 NTC2 · 4 GND |
| J_U7 | 5 pin | 1, 4–8 | CH3 INA226 (0x44): 1 3V3 · 2 GND · 3 SDA0 · 4 SCL0 · 5 ALERT3 |
| J_MIC | 6 pin | 3–8, 1 | 1 3V3 · 2 GND · 3 L/R (→ GND) · 4 WS · 5 SCK · 6 SD |
| J_NX | 4 pin | 10–13, 1 | 1 +5V · 2 GND · 3 TX → Nextion RX · 4 RX ← Nextion TX |
| J_ENC | 5 pin | 22–26, 1 | 1 GND · 2 +3V3 · 3 SW · 4 DT · 5 CLK |
| J_OUT | 4 pin | 29–32, 1 | 1 SW · 2 GND · 3 LED+ · 4 LED− |
| J20A/B/C | 3 × JST-XH 7p | (1,13–19), (4,13–19), (1,22–28) | alt kata, düz kablo |

### Üst kat bağlantıları

**Güç**

1. J20A-1 (+5V) → C 100 µF/100 nF → J_NX-1 (Nextion, D4 öncesi) → D4 anot. D4 katot → ESP J1-21 (5V).
   - D4 sayesinde ESP USB'den programlanırken +5V hattını geri beslemez.
2. ESP J1-1/J1-2 (3V3) → J20A-3 → R30, R31, R12–R14, R10, R11, R20–R22, R23 üst uçları; U12 VIN; J_U5/J_U7/J_U8/J_MIC/J_ENC 3V3 pinleri.
3. ESP GND (J2-1, J2-21, J2-22, J1-22) → J20A-2/A-4/A-7, J20B-3, J20C-6 → tüm konnektörlerin GND pinleri; J_MIC-3 (L/R).

**I2C0**

4. IO8 (J1-12) SDA0 → R30 → J20A-5, U12 SDA, J_U5-3, J_U7-3, J_U8-3.
5. IO9 (J1-15) SCL0 → R31 → J20A-6, U12 SCL, J_U5-4, J_U7-4, J_U8-4.

**I2C1**

6. IO10 (J1-16) → J20B-1.
7. IO11 (J1-17) → J20B-2. Pull-up'lar alt katta (R32/R33).

**ALERT hatları**

8. IO12 (J1-18) → R12 → J_U5-5 (ALERT1).
9. IO13 (J1-19) → R13 → J20B-6 (ALERT2).
10. IO14 (J1-20) → R14 → J_U7-5 (ALERT3).

**Alt kata giden diğer hatlar**

11. ISET2 IO39 → J20B-4; ISET3 IO15 → J20B-5.
12. RLY1 IO21 → J20C-1; RLY2 IO40 → J20C-2; RLY3 IO41 → J20C-3.
13. FAN_PWM IO42 → J20C-4; BUZZER IO47 → J20C-5.
14. ESTOP_SNS IO3 → J20B-7. Yazılımda iç pull-up açılır.

**NTC**

15. +3V3 → R10 → düğüm → J_NTC-1 ve IO1. NTC1 J_NTC-1 ile J_NTC-2 (GND) arasında. 100 nF düğümden GND'ye.
16. Aynı yapı R11 → IO2 → J_NTC-3 için de kurulur.

**Ön panel**

17. Nextion (J_NX):
    - IO17 (J1-10, TX) → J_NX-3.
    - IO18 (J1-11, RX) → J_NX-4.
18. Enkoder (J_ENC):
    - IO4 → J_ENC-5 (CLK) ve R22.
    - IO5 → J_ENC-4 (DT) ve R21.
    - IO6 → J_ENC-3 (SW) ve R20.
    - Her hatta 10 nF → GND.
    - KY-040 kartının kendi pull-up'ları varsa R20–R22 takılmayabilir.
19. OUT butonu (J_OUT):
    - IO7 → J_OUT-1 ve R23 (→ 3V3).
    - C20 IO7'den GND'ye.
    - J_OUT-2 → GND.
20. OUT LED (J_OUT):
    - IO48 (J2-16) → R24 220 Ω → J_OUT-3 (LED+).
    - J_OUT-4 → GND.
21. Mikrofon (J_MIC):
    - IO46 (J1-14) → J_MIC-4 (WS).
    - IO45 (J2-15) → J_MIC-5 (SCK).
    - IO38 (J2-10) → J_MIC-6 (SD).

---

## 4. Kablolar (kart dışı)

| Kablo | Kesit | Not |
|---|---|---|
| J_PWR ← SMPS +12V / MP1584 +5V / GND bara | 20 AWG | GND doğrudan bara |
| CH2 OUT+ → RS2 → K2 | 16 AWG | akım plaket yolundan geçmez, RS2 uçlarına lehim |
| J_CH1/2/3 → modül FB enjeksiyonu | 24 AWG, GND ile bükülü | kısa tut |
| J_CH3-3 RS3+ | 24 AWG | CH3 alt taraf shunt'un + ucu (Kelvin); J3−'e başka kanal eksisi bağlanmaz |
| J_RÖLE → röle kartı | 24 AWG | D8/D9, U23, R61 röle kartında |
| J_ESTOP → Drn958 NC | 22–24 AWG | bükülü çift |
| J_U5 / J_U7 / J_U8 → INA226 modülleri | 24–26 AWG, 4–5 damarlı | I2C hatlarını GND ile bük, < 30 cm |
| J_NX, J_ENC, J_OUT, J_MIC → ön panel | 24–26 AWG | J_MIC < 15 cm |

## 5. Lehim sırası ve test

1. Alt katta önce güç: J_PWR, C52, J20, ardından GND yolları. 12 V / 5 V verip J20A-1 ve U20/U22 soket pin 8'i ölç.
2. Ardından soketler ve modül header'ları (U6, U9–U11), RS2 ve U13 adaptörü, pasifler, Q1–Q5 ve konnektörler.
3. Üst katta ESP header'ları, D4, pull-up'lar ve konnektörler.
4. Katları birleştirmeden önce ESP'yi yalnızca USB ile çalıştırıp I2C taraması yap. Beklenen adresler:
   - Bağlıysa 0x38.
   - Katlar birleşince 0x40/41/44/45 ve 0x60/61, I2C1'de 0x60.
5. İlk enerji öncesi: üç DAC'ın EEPROM'una 4095 yazılmış olmalı (0 V = en yüksek gerilim), modüller FB'ye bağlanmadan önce.
6. Acil stop testi:
   - Basılıyken IO3 = 1 olmalı ve RLY1–3 HIGH olsa bile K1/K2 çekmemeli.
   - Bırakılınca IO3 = 0 olmalı.
