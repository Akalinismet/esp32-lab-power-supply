# Kontrol kartı — ayrıntılı lehim sırası (Rev H, 09.12.2026)

Bu belgeyi şu iki kaynakla birlikte kullan:

- `kontrol_karti_tel_listesi.md`: parça konumları ve bağlantılar.
- `kontrol_karti_alt_kat.png` / `kontrol_karti_ust_kat.png`: yerleşim çizimleri.

Koordinatlar **(sütun, satır)** ile verilir ve üstten bakışa göredir:

- Sütun 0 = sol (SMPS tarafı).
- Satır 0 = ön (ön panel tarafı).

Kural: **her aşamanın sonunda test yap, test geçmeden sonraki aşamaya geçme.**

---

## 0. Hazırlık

### Aletler

- Havya (330–350 °C), ince uç
- 0.5–0.8 mm lehim, flux
- Lehim pompası veya fitil
- Multimetre (diyot ve süreklilik modlu)
- Kumpas, yan keski, tel sıyırıcı
- Ø3.2 matkap ucu
- Isıyla daralan makaron, kapton bant

### Yol malzemesi

| Hat | Malzeme |
|---|---|
| +12V, +5V, GND ana yolları | 0.6–0.8 mm kalaylı çıplak bakır tel. 24 AWG'nin bir telinden değil, tek damarlı telden ya da kesilmiş direnç bacaklarından. |
| Sinyal hatları (alt yüz) | direnç bacakları ya da kısa çıplak tel |
| Kesişen hatlar ve uzun sinyaller | 24–28 AWG izoleli montaj teli, **üst yüzden** |

### Plaket hazırlığı (her iki plaket için)

1. Plaketleri `plaka_kontrol` ile hizala. Deliklerin yerleri: (4,4), (96,4), (4,96), (96,96), (50,4), (50,96) mm. Bu noktalarda hangi bakır pedlere denk geldiğini işaretle ve Ø3.2 delik aç.
2. İki plaketi üst üste koyup köşe deliklerinin çakıştığını kontrol et.
3. Kalem ile kenarlara ızgara numarası yaz:
   - Sütunlar 0–38, her 5'te bir.
   - Satırlar 0–38, her 5'te bir.
   - Ön kenara "ÖN" yaz.
4. Pedleri bulaşık süngeri ya da ince zımparayla parlat, ardından alkolle sil.

### Parçaların kontrolü

Lehimden önce her parçayı multimetreyle doğrula:

- **Dirençler:** her değeri ölçüp ayrı ayrı grupla. Kullanılan değerler: 10k, 1k, 4.7k, 47k, 220 Ω, 100 Ω, 330 Ω.
- **Diyotlar:** diyot modunda bak. Bant = katot.
  - 1N4148 ≈ 0.6 V.
  - 1N5819 ≈ 0.2–0.3 V.
- **BC337:** düz yüz sana bakarken bacak sırası soldan sağa **C – B – E**. Diyot modunda B→E ve B→C ≈ 0.65 V.
- **LM358 (DIP-8):** çentik solda, pin 1 sol alt. Pin görevleri:

  | Pin | Görev |
  |---|---|
  | 1 | OUT A |
  | 2 | A− |
  | 3 | A+ |
  | 4 | GND |
  | 5 | B+ |
  | 6 | B− |
  | 7 | OUT B |
  | 8 | V+ |

---

## A. ÜST KAT — dijital / kullanıcı

Bu katın önce yapılmasının sebebi: ESP ve USB ile tek başına test edilebilir. Alt katın +3V3 hattı da buradan gelir.

### A1 — ESP soketi ve 5 V girişi

1. **ESP header'ları:**
   - 2 adet 1×22 dişi header, sütun 8 (J2) ve sütun 17 (J1), satır 12–33. Pin 1 önde (satır 12).
   - 1×22 dişi header yoksa 10'lu dişi header'ları yan yana dizerek 22'ye tamamla.
   - **Önce ESP'yi header'lara takılı halde plakete otur.** Header'ları her sıranın uçlarından birer pinle puntala ve ESP'yi çıkar. Sonra kalan pinleri lehimle. Bu sayede aralık ESP'nin kendisiyle ayarlanmış olur.
2. **J20A, J20B, J20C (3 × JST-XH 7 pin erkek, dik):**
   - J20A sütun 1, satır 13–19. J20B sütun 4, satır 13–19. J20C sütun 1, satır 22–28.
   - Pin 1 önde (küçük satır). Kilit duvarı sağa bakar. **Alt katta da birebir aynı.**
   - XH adımı 2.50 mm, plaket 2.54 mm: önce konnektörü oturt, uçtaki iki pini puntala, oturuşu kontrol et, sonra kalanları lehimle.
3. **D4 1N5819 (21,12):** anot J20A-1 (+5V) hattına, katot (bant) ESP J1-21 (5V) pinine.
4. **5 V girişi (21,10):**
   - 100 µF elektrolitik: + bacak J20A-1 hattına, − bacak GND'ye.
   - 100 nF yanına.
5. **Güç yolları:**
   - +5V yolu: J20A-1 → C → D4 anot → J_NX-1 noktasına kadar. J_NX'i sonra takacaksın, ama yolu şimdi çek.
   - GND yolu: J20A-2, J20A-4, J20A-7, J20B-3, J20C-6 → ESP J2-1, J2-21, J2-22, J1-22. Kartın ön kenarı boyunca ve sağ kenar boyunca bir GND omurgası çek. Sonraki bütün GND'ler buna bağlanacak.
   - +3V3 yolu: ESP J1-1/J1-2 → J20A-3. Satır 11 boyunca sağa doğru bir +3V3 omurgası çek.

**Test A1 (ESP takılı değilken):**

- Süreklilik modu:
  - J20A-1 ile GND arasında kısa devre yok.
  - J20A-3 ile GND arasında kısa devre yok.
  - J20A-1 ile J20A-3 arasında kısa devre yok.
- Diyot modu: J20A-1 (+) → ESP 5V pini ≈ 0.2–0.3 V, ters yönde açık devre.
- J20A-1'e 5 V ver. MP1584 5 V çıkışı ya da USB'den kesilmiş bir kablo kullanılabilir, akım ≤ 0.5 A.
  - ESP 5V pininde ≈ 4.7 V ölçülmeli.
  - 3V3 pininde 0 V ölçülmeli, çünkü ESP takılı değil.
- 5 V'u kes, ESP'yi tak, yalnızca USB'den bağla. `idf.py flash monitor` ile basit bir "hello" yükle. Ardından J20A-3'te 3.3 V ölç.

### A2 — I2C0 ve AHT10

1. **Önce pull-up ölçümü:** AHT10, INA226 ve MCP4725 modüllerinin çoğunda kendi I2C pull-up'ları var (SMD direnç üstünde `472` = 4.7k, `103` = 10k). Enerji yokken bütün I2C0 modüllerini bağla, SDA ile 3V3 arasını ölç:
   - **> 4.7k:** R30/R31 4.7k tak.
   - **1.5k – 4.7k:** R30/R31 takma, hat zaten uygun.
   - **< 1.5k:** R30/R31 takma; bazı modüllerin pull-up dirençlerini (ya da köprü pedlerini) sök, 1.5–3.3k aralığına getir.
   Aynısını SCL için de yap. I2C1 (yalnız U11) için R32/R33'te de aynı kural.
2. R30, R31 4.7k (21,27), ölçüme göre: üst uçlar +3V3'e.
   - R30 alt ucu → IO8 (J1-12).
   - R31 alt ucu → IO9 (J1-15).
3. SDA0/SCL0 omurgaları: J1-12 ve J1-15'ten sağa doğru iki paralel hat. Ulaşacakları noktalar:
   - J20A-5 / J20A-6.
   - AHT10.
   - J_U5.
   - J_U7.
   - J_U8.

   Hatları birbirine paralel ve yakın tut.
4. U12 AHT10 için 4'lü dişi header (31–34, 30). Pin sırası: 1 VIN, 2 GND, 3 SCL, 4 SDA. **Kendi modülündeki yazıyla karşılaştır.**

**Test A2:** I2C taraması (IO8/IO9, 100 kHz) → **0x38** görünmeli. AHT10'dan sıcaklık okunabilmeli.

### A3 — Ön panel girişleri

1. **J_ENC (22–26, 1)**, 5 pin, pin sırası:

   | Pin | Bağlantı |
   |---|---|
   | 1 | GND |
   | 2 | +3V3 |
   | 3 | SW → IO6 |
   | 4 | DT → IO5 |
   | 5 | CLK → IO4 |

   - R20, R21, R22 (10k) pull-up'ları +3V3'e. Sırasıyla SW, DT, CLK hatlarına.
   - Her hattan GND'ye 10 nF.
   - KY-040 kartında zaten 10k pull-up'lar varsa R20–R22 takılmasa da olur. Takılırsa da zararı yok (5k eşdeğer).
2. **J_OUT (29–32, 1)**, 4 pin:
   - Pin 1 SW → IO7. R23 10k ile +3V3'e çekili, C20 10 nF ile GND'ye.
   - Pin 2 GND.
   - Pin 3 LED+ ← R24 220 Ω ← IO48 (J2-16).
   - Pin 4 LED− → GND.
3. **J_NX (10–13, 1)**, 4 pin:

   | Pin | Bağlantı |
   |---|---|
   | 1 | +5V (D4 öncesi hat) |
   | 2 | GND |
   | 3 | IO17 (J1-10) → Nextion RX |
   | 4 | IO18 (J1-11) ← Nextion TX |

**Test A3:**

- Enkoder: döndürünce sayaç artıp azalmalı, basınca SW = 0.
- OUT butonu: basınca IO7 = 0. IO48 HIGH yapınca DC180 LED'i yanmalı.
- Nextion: J20A-1'den 5 V ver (USB yeterli değil, Nextion ~250 mA çeker) ve `page 1` komutunu gönder. Ekran sayfa değiştirmeli, dokunuşlar ESP'ye gelmeli.

### A4 — NTC, ALERT hatları ve INA226 konnektörleri

1. **J_NTC (37, 14–17):**
   - R10 10k %1: +3V3 → düğüm1. Düğüm1 → IO1 ve J_NTC-1. 100 nF düğüm1'den GND'ye.
   - R11 aynı yapıda: düğüm2 → IO2 ve J_NTC-3.
   - J_NTC-2 ve J_NTC-4 → GND.
2. **ALERT pull-up'ları:** R12, R13, R14 (10k) +3V3'e.
   - R12 → IO12 (J1-18) → J_U5-5.
   - R13 → IO13 (J1-19) → J20B-6.
   - R14 → IO14 (J1-20) → J_U7-5.
3. **INA226 konnektörleri:**
   - J_U5 (37, 24–28) ve J_U7 (1, 4–8): 1 3V3, 2 GND, 3 SDA0, 4 SCL0, 5 ALERT.
   - J_U8 (4–7, 37): 1 3V3, 2 GND, 3 SDA0, 4 SCL0.
4. **J_MIC (3–8, 1):**

   | Pin | Bağlantı |
   |---|---|
   | 1 | 3V3 |
   | 2 | GND |
   | 3 | L/R → GND |
   | 4 | WS ← IO46 (J1-14) |
   | 5 | SCK ← IO45 (J2-15) |
   | 6 | SD → IO38 (J2-10) |

5. **J20A/B/C'ye giden kalan sinyaller.** Üst yüzden izoleli telle çek, ESP'nin altından geçmesin.

   | ESP pini | Konum | J20 pini |
   |---|---|---|
   | IO39 | J2-9 | B-4 |
   | IO15 | J1-8 | B-5 |
   | IO21 | J2-18 | C-1 |
   | IO40 | J2-8 | C-2 |
   | IO41 | J2-7 | C-3 |
   | IO42 | J2-6 | C-4 |
   | IO47 | J2-17 | C-5 |
   | IO3 | J1-13 | B-7 |
   | IO10 | J1-16 | B-1 |
   | IO11 | J1-17 | B-2 |

**Test A4:**

- NTC'ler takılıyken oda sıcaklığı ≈ ±2 °C içinde okunmalı. NTC takılı değilken ADC tam skala göstermeli.
- INA226 modüllerini kabloyla J_U5, J_U7, J_U8'e geçici bağla. Taramada 0x40, 0x44, 0x45 ve 0x38 görünmeli.
- Kısa devre kontrolü: J20A/B/C'de her pin ile komşusu arasında süreklilik olmamalı (aynı konnektördeki GND pinleri hariç: J20A-2/4/7 birbirine bağlı).

---

## B. ALT KAT — analog / güç

Bu aşamada ESP'yi üst kattan çıkar ya da J20A/B/C kablolarını takma. Önce yalnızca güç uygula.

### B1 — Güç girişi ve omurgalar

1. **J_PWR (37, 19–21):** 3 pinli vidalı klemens. KF2EDGV 5.08 mm, 2P + 2P yan yana, bir pini boş kalır. Pinler: 1 +12V, 2 +5V, 3 GND.
2. **C52 100 µF (33,21):** + bacak +12V'a.
3. **+12V yolu:** J_PWR-1 → C52 → U20 ve U22 soket pin 8 noktaları → J_FAN-1. Sağ kenardan ve satır 17 boyunca kalın tel.
4. **+5V yolu:** J_PWR-2 → J20A-1 ve BZ1'in yeri.
5. **GND iki ayrı kol olarak çekilir ve yalnızca J_PWR-3'te birleşir:**
   - **Analog GND kolu:** J_PWR-3'ten sola, satır 19–20 boyunca J20A-2/A-4/A-7, J20B-3 ve J20C-6'ya. Bu kol DAC'ların, U6'nın, U13'ün, LM358'lerin ve J_CH konnektörlerinin GND'sini toplar.
   - **Sürücü GND kolu:** J_PWR-3'ten aşağıya (öne), satır 2–3 boyunca. Bu kol Q4/Q5 emiterlerini, J_ESTOP-2'yi ve C52−'yi toplar.
6. **J20A, J20B, J20C:** üst kattakiyle aynı konum ve **aynı yön** (pin 1 önde, kilit duvarı sağa).
7. **+3V3 hattı:** J20A-3'ten sağa doğru satır 25 boyunca DAC VCC noktalarına.

**Test B1:**

- Süreklilik modu:
  - +12V ile GND arasında kısa devre yok.
  - +5V ile GND arasında kısa devre yok.
  - +12V ile +5V arasında kısa devre yok.
- MP1584'lerden 12 V ve 5 V ver:
  - Soket pin 8'lerde 12 V.
  - J20A-1'de 5 V.
  - J20A-3'te 0 V (normal, 3V3 üst kattan gelecek).

### B2 — Sürücüler ve acil stop (Q1–Q5, satır 4–6)

1. **Transistörler:** Q1 (6), Q2 (10), Q3 (14), Q4 (22), Q5 (26), BC337, satır 4–6. Düz yüz öne bakar. Bacaklar soldan sağa C, B, E. Gövde plakete 3 mm mesafede, yatırmadan.
2. **Taban dirençleri (satır 7, her Q'nun üstünde):**
   - R50, R52, R54, R57, R59 (1k): J20C-1…5 sinyal hattından B'ye.
   - R51, R53, R55, R58, R60 (10k): B ile E arası.
3. **RLY_GND hattı:**
   - Q1, Q2, Q3 emiterlerinden satır 3 boyunca J_ESTOP-1'e giden **ayrı** bir tel.
   - R56 (10k, (12,2)): RLY_GND → +3V3.
   - D5 1N4148: anot J20B-7 (ESTOP_SNS), katot (bant) RLY_GND.
   - **Bu hat hiçbir GND'ye değmemeli.**
4. **Q4 ve Q5 emiterleri** sürücü GND koluna.
5. **J_ESTOP (9–10, 1):** 1 RLY_GND, 2 GND.
6. **J_RÖLE (4–6, 1):**
   - Pin 1 ← Q1 C (K1 bobin −).
   - Pin 2 ← Q2 C (K2 bobin −).
   - Pin 3 ← Q3 C (U23 katot).
7. **J_FAN (23–24, 37):**
   - 1 +12V, 2 ← Q4 C.
   - D11 1N5819: katot pin 1'de, anot pin 2'de.
8. **BZ1 (31–35, 3–7):**
   - + bacak +5V'a, − bacak Q5 C'ye.
   - D12 1N4148: katot +5V'ta, anot Q5 C'de.
   - Aktif buzzer'ın uzun bacağı +'dır.
9. **J20 sinyalleri:** J20C-1, C-2, C-3, C-4, C-5 → sırasıyla R50, R52, R54, R57, R59.

**Test B2 (üst kat bağlı değil):**

- Süreklilik modu:
  - J_ESTOP-1 (RLY_GND) ile GND arasında **açık devre** olmalı.
  - Acil stop butonunu J_ESTOP'a bağla: butonu bırakınca kapalı devre, basınca açık devre.
- Her J_RÖLE pinine geçici yük bağla: +5V → 1k → LED → J_RÖLE-n.
- 12 V ve 5 V'u ver. J20C-1'e 1k üzerinden +3.3 V uygula. 3.3 V'u bir MP1584'ten ya da ESP'nin 3V3 pininden al, 5 V verme.
  - Acil stop bırakılmışken LED yanmalı.
  - Acil stop basılıyken LED sönmeli, çünkü RLY_GND kopar.
  - Aynı denemeyi J20C-2 ve J20C-3 için de yap.
- J20C-5'e 3.3 V uygula → buzzer ötmeli.
- Fanı J_FAN'a tak, J20C-4'e 3.3 V uygula → fan dönmeli.

### B3 — LM358 soketleri ve ISET filtreleri

1. **Soketler:**
   - U20 (27–30, 13–16) ve U22 (33–36, 13–16), DIP-8 soket.
   - Çentik sola bakar. Pin 1 sol-alt, yani (27,13) ve (33,13).
   - Pin 4'ü analog GND'ye, pin 8'i +12V'a bağla.
   - C53 ve C54 (100 nF): pin 8 ile pin 4 arası, soketin hemen dibinde.
2. **ISET2 filtresi (21,11 sırası):** J20B-4 → R41 10k → düğüm A → R42 10k → düğüm B → R43 10k → U20 pin 2.
   - C41 1 µF: düğüm A → GND.
   - C42 1 µF: düğüm B → GND.
3. **ISET3 filtresi (21,9 sırası):** aynı yapı. J20B-5 → R41′–R43′ → U20 pin 6. C41′ ve C42′ GND'ye.
4. **Kompanzasyon kondansatörleri:**
   - C43 10 nF: U20 pin 2 ↔ pin 1.
   - C43′ 10 nF: U20 pin 6 ↔ pin 7.
5. **Çıkışlar:**
   - U20 pin 1 → D6 (anot) → katot → R44 1k → J_CH2-2.
   - U20 pin 7 → D7 → R44′ 1k → J_CH3-2.
6. **U22A ×48 kazanç katı:**
   - R45 1k: J_CH3-3 (RS3+) → U22 pin 3.
   - R46 1k: U22 pin 2 → GND.
   - R47 47k: U22 pin 2 ↔ pin 1.
   - U22 pin 1 → R40′ 10k → U20 pin 5.
7. **U22B (kullanılmıyor):** pin 5 → GND, pin 6 ↔ pin 7 köprü.
8. **J_CH2 (13–15, 37):** 1 VDAC2, 2 CC_FB2, 3 GND.
9. **J_CH3 (23–26, 1):** 1 VDAC3, 2 CC_FB3, 3 RS3+, 4 GND.

**Test B3:**

- LM358'leri tak, 12 V ver.
- U20 pin 1 ve pin 7 ≈ 0 V olmalı. Girişler 0 V'tayken çıkış düşük kalır, en fazla ~0.1 V.
- J20B-4'e 3.3 V uygula (ISET2 tam). ≈ 1 s sonra U20 pin 2'de 3.3 V ölçülmeli.
- U20 pin 3'e küçük bir test gerilimi ver: pot ile 0–3.5 V. Pin 3 > pin 2 olunca pin 1 ≈ 10.5 V'a çıkmalı. J_CH2-2'de diyot ve direnç sonrasında gerilim görünmeli.
- U22 kazanç testi: J_CH3-3'e 50 mV uygula (5 V → 100k/1k bölücü). U22 pin 1 ≈ 2.4 V olmalı.

### B4 — CH2 ölçüm bloğu (RS2, U6, U13)

1. **RS2 (4–11, 34–35):** 2512 SMD.
   - Uçlarına kalın bakır tel lehimle, telleri plakete geçir. Ya da shunt'ı doğrudan plaketin üst yüzüne iki ped grubuna yatır.
   - **CH2 akım kabloları (16 AWG) doğrudan RS2 uçlarına** lehimlenir: üst uç CH2 modül OUT+, alt uç K2'ye. Plaket yolundan akım geçmez.
2. **U6 INA226:**
   - 5'li dişi header (4–8, 26). Pin sırası: VCC, GND, SCL, SDA, ALE.
   - Modülün IN+/IN− uçları (5–6, 32), RS2'nin iki ucuna **ayrı ve kısa** tellerle (Kelvin) bağlanır.
   - Adres pedleri: A0 = VS, A1 = GND → **0x41**.
   - ALE → J20B-6.
   - Modülün kendi shunt'ı (R100 vb.) varsa **sökülmeli**. Yoksa paralel kalır ve ölçüm bozulur.
3. **U13 INA139 (12–14, 29–32):** SOT-23-5, adaptörle ya da ince telle. Pin görevleri (datasheet'ten doğrula):

   | Pin | Görev | Bağlantı |
   |---|---|---|
   | 1 | OUT | düğüm: RL ve R40 |
   | 2 | GND | analog GND |
   | 3 | VIN+ | RS2 üst ucu |
   | 4 | VIN− | RS2 alt ucu |
   | 5 | V+ | RS2 üst ucu (VIN+ ile aynı) |

   - RL 47k: OUT → GND.
   - R40 10k: OUT → U20 pin 3.
   - **U13 henüz yoksa bu adımı atla.** U20 pin 3'ü 10k ile GND'ye bağla. CH2 CC devre dışı kalır, yazılım koruması çalışır.

**Test B4:**

- Bu test katlar birleşince yapılır (U6 için I2C gerekir). Taramada **0x41** görünmeli.
- CH2 çıkışına 10 Ω yük bağla, 1 A akıt. U6 ≈ 1.00 A okumalı. U13 OUT ≈ 0.94 V olmalı (0.94 V/A).

### B5 — DAC'lar (MCP4725 ×3) — yollar şimdi, header'lar modüller gelince

1. **Header'lar:**
   - U9 (7–12, 21–24), U10 (15–20, 21–24), U11 (23–28, 21–24).
   - Her biri için 4'lü dişi header (satır 20): 1 VCC, 2 GND, 3 SCL, 4 SDA.
   - OUT için tek pinli dişi header (satır 25, turuncu).
   - Modüllerin header sırası satıcıya göre farklı olabilir. Bu yüzden **I2C yollarını, R32/R33'ü, 100 nF'leri ve J_CH konnektörlerini şimdi** lehimle; **dişi header'ları modüller gelince**, pin sırasını karşılaştırdıktan sonra tak.
2. **I2C bağlantıları:**
   - U9 ve U10 → SDA0/SCL0 (J20A-5/A-6).
   - U11 → SDA1/SCL1 (J20B-1/B-2).
   - R32, R33 4.7k (29,23): SDA1 ve SCL1'den +3V3'e.
3. **Çıkışlar:** her OUT'tan GND'ye 100 nF.
   - U9 OUT → J_CH1-1.
   - U10 OUT → J_CH2-1.
   - U11 OUT → J_CH3-1.
4. **J_CH1 (29–30, 37):** 1 VDAC1, 2 GND.
5. **Adresler:** U10'un adres pedini VCC'ye köprüle → 0x61. U9 ve U11 0x60'ta kalır.

**Test B5 (modüller gelince):**

- Taramada I2C0'da 0x60 ve 0x61, I2C1'de 0x60 görünmeli.
- **Modülleri FB'ye bağlamadan önce** her DAC'a `EEPROM = 4095` yaz. Güç kesip açınca OUT ≈ 3.3 V kalmalı.
  - Bu kural değişmez: DAC'ın 0 V'u en yüksek gerilim demektir.

---

## C. Katları birleştirme

1. Katlar arası kablolar (JST-XH seti):
   - 3 adet 7 telli kablo, ~6 cm, iki ucunda XH 7p dişi yuva. **Düz bağlantı** (1→1 … 7→7). Hazır kablo yoksa 26 AWG tel + XH pin kıvır.
   - Takmadan önce süreklilik: her kablonun 1. pininin karşı ucun 1. pinine gittiğini ölç.
   - Eski seçenek olarak 18 adet 24 AWG tel, her biri ~5 cm. Uçları renk koduna göre makaronla.
2. Plaket 1'i `plaka_kontrol` üzerine 4 adet M3 ile tak. Köşelere 25 mm erkek-dişi aralayıcıları vidala (42 mm ve 25 mm aralayıcılar BOM'da yok, alınmalı). Plaket 2'yi üstüne M3 ile tak.
3. **Birleşik test:**
   - ESP'yi tak, 12 V ve 5 V ver.
   - J20A-3'te 3.3 V ölçülmeli.
   - Taramada I2C0'da 0x38 ve 0x41 (kablo bağlıysa ayrıca 0x40/0x44/0x45), I2C1'de 0x60 görünmeli.
   - Acil stop testi:
     - Basılı: IO3 = 1.
     - Bırakılmış: IO3 = 0.
     - RLY1 HIGH iken butona basınca J_RÖLE-1 yükü bırakmalı.
4. **Sigortalar:** ilk enerjide 12 V ve 5 V hatlarını sınırlı akımla ver (≤ 0.5 A). MP1584'ten önce bir cam sigorta (2 A) kullanılabilir.

---

## D. Son kontrol listesi

- [ ] Bütün diyotların bant yönü doğru: D4, D5, D6, D7, D11, D12.
- [ ] Elektrolitiklerin + bacakları doğru: C52 ve 5 V girişindeki 100 µF.
- [ ] LM358 çentikleri sola bakıyor.
- [ ] RLY_GND hiçbir GND'ye değmiyor (süreklilik açık devre).
- [ ] Analog ve sürücü GND yalnızca J_PWR-3'te birleşiyor.
- [ ] Alt yüzde lehim sıçraması ya da köprü yok. Büyüteçle bak, özellikle ESP header'ı ve J20A/B/C çevresinde.
- [ ] Alt yüz lehim tepeleri ≤ 3 mm. `plaka_kontrol` kaburgalarına değmemesi için.
- [ ] Alt yüzü kapton bantla kapla, ESP USB'sinin altı açık kalsın.
- [ ] DAC EEPROM = 4095 yazıldı (modüller gelince, FB bağlantısından önce).
