# LAB PSU — 3 Kanallı Ayarlı Laboratuvar Güç Kaynağı

ESP32-S3 (N16R8) tabanlı, 3 kanallı, ~200 W, 3D baskı kasalı laboratuvar güç kaynağı.
İsmet · IKCU AsisLab · şema Rev G (07.12.2026)

| Kanal | Modül | Aralık | Akım sınırı |
|---|---|---|---|
| CH1 | 300 W 20 A buck (CC/CV) | 1.25–22 V / 20 A | modül CC potu + yazılım OCP |
| CH2 | LM2577 + LM2596 (XW036FR4) | 1.25–30 V / 3 A | INA139 + LM358 |
| CH3 | 400 W 15 A boost | 24–55 V / 3 A | alt taraf şönt + LM358 ×48 |

Gerilim: modül potu + MCP4725 DAC'ın FB noktasına enjeksiyonu (Rinj). Ölçüm: INA226 ×4.
Arayüz: Nextion NX4832K035, EC11 enkoder, OUT butonu, INMP441 + ESP-SR (İngilizce sesli komut).
Besleme: Mervesan MT-200-24 (24 V 8.3 A), IEC EMI filtreli soket (T3A), +24 V sultan klemens dağıtım, pirinç bara GND yıldız noktası.

## Güvenlik kuralları (değişmez)
- DAC 0 V = en YÜKSEK gerilim → MCP4725 EEPROM = 4095.
- Çıkış sırası: ayarla → INA226 ile doğrula → röleyi çek / Q11'i aç.
- Çıkışı sesle açan komut yok.
- CH3'te J3− başka kanalın eksisine bağlanmaz (şönt ve Q11 eksi hatta).

## Klasörler
| Klasör | İçerik |
|---|---|
| `donanim/sema/` | Elektrik şeması Rev G (PDF, 6 sayfa) |
| `kasa/openscad/` | Parametrik kasa kaynağı (`lab_psu_kasa.scad`) + kasa README |
| `kasa/stl/` | Baskı dosyaları (baskı yönünde) |
| `kasa/step/` | Aynı parçaların STEP'leri |
| `kasa/onizleme/` | Yerleşim, insert yerleri, ön panel önizlemesi |
| `firmware/` | ESP-IDF firmware (esp-sr 2.x) |
| `nextion/` | Nextion HMI kaynak / üreteç |
| `bom/` | Malzeme listesi (HTML) + durum dosyası |
| `belgeler/` | Proje özeti, kumpas ölçüleri |

## Durum (07.12.2026)
Basıldı: tava, kapak, arka panel, sap, ayaklar, adaptör plakaları (CH1, CH2-M2, MP1584 ×2, GND bara, +24 V klemens).
Bekleyen: ön panel (parça ölçüleri), röle kartı, kontrol kartı, CH3 modülü, firmware sürücüleri ve kalibrasyon, KiCad PCB.
