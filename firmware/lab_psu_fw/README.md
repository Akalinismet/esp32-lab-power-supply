# Lab PSU firmware — ESP-IDF (sesli komut iskeleti)

ESP32-S3-DevKitC-1 **N16R8** · ESP-IDF **v5.3+** (v5.4.1 ile derlendi) · esp-sr **2.6.x**

## İçerik
| Dosya | Görev |
|---|---|
| `main/pins.h` | Tüm pin atamaları (Şema Rev C, Sayfa 5 ile aynı) |
| `main/voice.c/.h` | INMP441 (I2S) → AFE → WakeNet "Hi ESP" → MultiNet7 (English) durum makinesi |
| `main/voice_cmds.c/.h` | ANA liste + 6 değer listesi (**otomatik üretilir**) |
| `tools/gen_voice_cmds.py` | Komut tablosunu üretir; kanal aralığı değişirse düzenle ve çalıştır |
| `main/ina226_cfg.h` | INA226 adres / shunt / CAL / CONFIG değerleri |
| `main/nextion.c/.h` | Nextion UART1 sürücüsü (115200, UTF-8 → ISO-8859-9): `xstr` / `fill` ile alan çizimi, önbellek, `sendxy` dokunma koordinatları |
| `main/ui.c/.h` | Ekran katmanı: model → 8 sayfa, dokunma bölgesi → istek, tuş takımı, grafik, ses penceresi, acil stop |
| `main/nx_layout.h` | Ekran alanları ve dokunma bölgeleri (**otomatik**: `lab_psu_nextion/gen_layout.py`) |
| `main/main.c` | Olayları işleyen örnek uygulama (psu_* fonksiyonları şimdilik log basar) |
| `partitions.csv` | 4 MB app + 5 MB `model` (esp-sr modelleri) + 1 MB storage |
| `sdkconfig.defaults` | Octal PSRAM, 16 MB flash, 240 MHz, wn9_hiesp + mn7_en |

## Derleme
```bash
. $IDF_PATH/export.sh
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor      # Windows: -p COM5
```
İlk derlemede component manager `espressif/esp-sr` ve bağımlılıklarını indirir (internet gerekir).
Modeller (`wn9_hiesp`, `mn7_en`) `model` bölümüne otomatik yazılır.

> Kartta iki USB var: **UART** (CP2102, IO43/44) programlama + log için kullanılır.

## Kullanım (virgüllü değerler)
MultiNet en fazla ~200 komut tanıdığı için değerler iki adımda söylenir; firmware aktif komut
listesini çalışırken değiştirir (ANA liste 30 komut, değer listeleri 15–134 değer).

```
"Hi ESP"                 → bip            (ANA liste, 6 s)
"channel two voltage"    → bip            (CH2 gerilim değer listesi yüklenir)
"twelve point five"      → çift bip       ekranda: CH2 -> 12.5 V ?  confirm / cancel
"confirm"                → uzun bip       uygulanır  (ya da enkodere bas)
```

| Değer listesi | Aralık | Adım |
|---|---|---|
| CH1 gerilim | 1.5–22 V | 10 V altı **0.1 V**, üstü 0.5 V (+ 11.1 / 12.6 / 13.8 / 14.4 / 14.8 / 16.8) |
| CH2 gerilim | 1.5–30 V | 10 V altı **0.1 V**, üstü 0.5 V (+ aynı pil değerleri, 25.2, 29.4) |
| CH3 gerilim | 24–55 V | 0.5 V |
| CH1 akım | 0.5–20 A | 0.5 A |
| CH2 akım | 0.1–3.0 A | 0.1 A |
| CH3 akım | 0.1–3.0 A | 0.1 A |

Söyleyiş: `twelve point five`, `three point three`, `zero point five` (akım), tam sayılar yalnız `twelve`.

**İnce ayar (ANA listede, değer söylemeden):**
`channel two up a little` / `down a little` → ±0.1 V, **onaysız**;
`channel two up one volt` / `down one volt` → ±1 V, onaylı. Böylece 10 V üstünde de 0.1 V hassasiyete inilir.

| Diğer komutlar | Onay |
|---|---|
| `channel three off`, `all outputs off`, `everything off` | **hayır, anında** (değer listesindeyken de çalışır) |
| `cancel`, `never mind` | — (her adımda) |
| `show status`, `show graph`, `main screen` | hayır |

**Güvenlik:** `output on` komutu bilerek yok (çıkış yalnız OUT butonuyla açılır). Acil stop basılıyken
(`ESTOP_SNS` HIGH) ayar ve ince ayar komutları kilitlenir, kapatma komutları çalışmaya devam eder.
Onay adımı "thirteen / thirty", "twelve point five / twenty point five" gibi karışmaları yakalar.

## Ayar ipuçları
- Ses çok düşük / tanıma zayıf → `voice.c` içinde `MIC_SHIFT` 14 → 13. Kırpılıyorsa 15.
- Fan çalışırken tanıma oranını mutlaka test et; gerekirse `AFE_MODE_HIGH_PERF`.
- `PIN_OUT_LED` = IO48 (DC180 OUT buton LED'i, 220 Ω). Kartın RGB LED'i IO38'deyse (v1.1) `PIN_MIC_SD` → 48, `PIN_OUT_LED` → 38 yap.
- OUT butonu: her basış aç / kapa. Açarken sıra: ayarla → INA226 ile doğrula → röle / Q11. LED: sönük = kapalı, sürekli = açık, yavaş = doğrulanıyor, hızlı = hata.
- Komut / aralık / adım değiştirmek: `tools/gen_voice_cmds.py` düzenle → `python3 tools/gen_voice_cmds.py`. Bir listeye en fazla ~190 değer.
- Liste değişimi (`esp_mn_commands_update`) birkaç yüz ms sürebilir; "channel two voltage" sonrası bipten sonra konuş.

## Sonraki adımlar (henüz yok)
MCP4725 / INA226 sürücüleri, kapalı döngü gerilim düzeltmesi,
röle sırası (ayarla → INA226 ile doğrula → röle), enkoder ve kalibrasyon kaydı (NVS).

## Nextion
HMI bileşensizdir (yalnız sayfa + arka plan + font + tek dalga formu); kurulum `lab_psu_nextion` içindeki `KURULUM.md`'de (~15 dk). `main.c`'de `DEMO_MODEL 1` ile güç donanımı
olmadan ekran ve sesli komut benzetilmiş değerlerle denenebilir.
