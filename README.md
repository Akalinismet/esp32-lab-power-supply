# LAB PSU — 3 Kanallı Ayarlı Laboratuvar Güç Kaynağı

ESP32-S3 (N16R8) tabanlı, 3 kanallı, ~200 W, 3D baskı kasalı laboratuvar güç kaynağı.
İsmet Akalın · IKCU AsisLab · şema Rev H (08.12.2026)

![Ön gösterim](kasa/onizleme/lab_psu_on_gosterim.png)

| Kanal | Modül | Aralık | Akım sınırı |
|---|---|---|---|
| CH1 | 300 W 20 A buck (CC/CV) | 1.25–22 V / 20 A | modül CC potu + yazılım OCP |
| CH2 | LM2577 + LM2596 (XW036FR4) | 1.25–30 V / 3 A | INA139 + LM358 |
| CH3 | 400 W 15 A boost | 24–55 V / 3 A | alt taraf şönt + LM358 ×48 |

Gerilim: modül potu + MCP4725 DAC'ın FB noktasına enjeksiyonu (Rinj). Ölçüm: INA226 ×4.
Arayüz: Nextion NX4832K035, EC11 enkoder (3D baskı topuz), ışıklı OUT butonu (DC180), INMP441 + ESP-SR (İngilizce sesli komut).
Besleme: Mervesan MT-200-24 (24 V 8.3 A), IEC EMI filtreli soket (T3A), +24 V sultan klemens dağıtım, pirinç bara GND yıldız noktası.
Kontrol kartı: iki katlı 10×10 cm delikli plaket (alt kat analog/güç, üst kat ESP32 + ön panel bağlantıları).

## Güvenlik kuralları (değişmez)
- DAC 0 V = en YÜKSEK gerilim → MCP4725 EEPROM = 4095.
- Çıkış sırası: ayarla → INA226 ile doğrula → röleyi çek / Q11'i aç.
- Çıkışı sesle açan komut yok (çıkış yalnız OUT butonuyla açılır).
- CH3'te J3− başka kanalın eksisine bağlanmaz (şönt ve Q11 eksi hatta).

## Klasörler
| Klasör | İçerik |
|---|---|
| `donanim/sema/` | Elektrik şeması Rev H (PDF, 6 sayfa) |
| `kasa/openscad/` | Parametrik kasa kaynağı (`lab_psu_kasa.scad`) + kasa README (ölçüler, montaj, bağlantı elemanları) |
| `kasa/stl/` | Baskı dosyaları (baskı yönünde) |
| `kasa/step/` | Aynı parçaların STEP'leri |
| `kasa/onizleme/` | Ön gösterim, yerleşim, kontrol kartı istifi, insert yerleri, ön panel |
| `firmware/` | ESP-IDF firmware (esp-sr 2.x) |
| `nextion/` | Nextion HMI: `hmi/` metin kaynağı ([nxwright](https://github.com/nixiewright/nxwright)), `lab_psu.HMI`, derlenmiş `lab_psu.tft` (SD karta kopyala), tasarım üreteci `lab_psu_nextion/` |
| `bom/` | Malzeme listesi (HTML) + durum dosyası |
| `belgeler/` | Proje özeti, kumpas ölçüleri |

## Durum (08.12.2026)
Basıldı ve takıldı: tava, U kapak, ön panel (bütün parçalar), arka panel, sap, ayaklar, adaptör plakaları (CH1, CH2-M2, MP1584 ×2, GND bara, +24 V klemens).
Hazır, basılacak: kontrol kartı taşıyıcı plakası (`plaka_kontrol`), topuz.
Nextion: HMI metinden üretiliyor, TFT derlendi ve doğrulandı (09.12).
Bekleyen: kontrol kartı ve röle kartı lehimi, CH3 modülü, INMP441, firmware sürücüleri (MCP4725, INA226, OUT/röle sırası) ve kalibrasyon, KiCad PCB.
