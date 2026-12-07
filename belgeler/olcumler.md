# LAB PSU — Kumpasla ölçülen parça ölçüleri

Birim: mm. Izgara sayımı: ön panel önde, SMPS'in sağındaki ana ızgara S1–S6 (soldan sağa) × R1–R10 (önden arkaya); SMPS'in arkasındaki küçük ızgara A1–A3 (sağdan sola, R9 ve R10 hizasında).

## 1. SMPS – Mervesan MT-200-24 ✓ tavaya takıldı

Datasheet: 24 V 8,3 A, 199,2 W, ayar 21,6–26,4 V, verim %88, giriş 176–264 VAC, kalkış akımı 60 A, aşırı yükte (%110–150) kapanır → AC kes-aç. Çalışma −10…+40 °C. 159 × 97 × 30.

- Klemensler kasada ARKAYA bakar (IEC tarafı). Havalandırmalı yüzü sol duvara → 15 mm boşluk.
- Alt yüz 4 × M3 (diş derinliği 5 mm), delik deseni 78 × 32; klemens kenarından 23,5 / 101,5, SMPS'in sağ kenarından 32 / 64.
- Montaj: alttan 4 × M3×10, Ø10 × 2 ped.
- Firmware: toplam çekiş ≈190 W ile sınırlı.

## 2. CH1 – 300 W 20 A buck ✓ takıldı

PCB 59 × 44,3, 4 × Ø3,6 (merkez kenarlardan 3,1 → 52,8 × 38,1), yükseklik 26,3, soğutucular uzun kenarlardan 3 mm taşar.
Kasada PCB X 52…111, Y 178,6…222,9; çıkış + potlar −X, giriş +X. Plaka S4/S6 × R8/R9.

## 3. CH2 – LM2577 + LM2596 CC/CV (XW036FR4) ✓ takıldı (M2 plaka)

PCB 48,5 × 36,5, 2 × Ø1,9 (M2 geçiyor), delik 1: girişten 7,4 / pot kenarından 6,1; delik 2: girişten 31,5 / karşı kenardan ≈1,4. Yükseklik 13.
3 pot: CV, şarj-bitti eşiği, CC. Kartın CC potu EN YÜKSEĞE.
Kasada PCB X 0…36,5, Y 180…228,5; çıkış öne. Plaka S2-R8 + S1-R9.

## 4. MP1584 × 2 (5 V lojik + 12 V fan)

PCB 22 × 17 × 1, delik yok, yükseklik 4. Cep plakası, köpük bant. 5 V: S6-R4/R5, 12 V: S6-R6/R7. 5 V çıkış 5,1 V'a ayarlı.

## 5. GND – pirinç bara

83,5 × 5,9 × 11,5, 12 vida (hepsi ortak), tek Ø4,2 delik. Plaka A1-R10 + A3-R10, bara A2-R10'a M3×20.

## 6. +24 V – sultan klemens

12'li 95 × 16,4 × 13,4 → 10'luya kısaltılır; adım 7,7, aralarda Ø3 delik. S1 sütunu R4–R7, köprüler SMPS'e, çıkışlar ortaya. Plaka S1-R4 + S1-R7 (M3×6), klemens yarığa M3×10–12 + kayar somun.

## 7. Arka panel

IEC PNF201-GFS (vidalı): kesim 30 × 49 R3, 2 × M3 40 mm aralık. CH1 CB1 (ST-1): D delik Ø10,6 / düz 10. USB-C uzatma: kesim 16 × 10, vida yarığı 26…31 mm. Fan 6015, 50 mm delik aralığı.

## 8. Ön panel (ölçü bekleniyor)

USB-PD UCC-316: çerçeve 89 × 41 × 5, gövde 59 × 30,4 × 16, 2 × vida 72,9 aralıklı (çizimden). Bekleyen: Nextion, acil stop, EC11, OUT butonu, banana jak, toggle, INMP441, IC-224 LED soketi.
