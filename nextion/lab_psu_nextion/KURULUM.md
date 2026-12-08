# LAB PSU — Nextion NX4832K035 kurulumu (nxwright ile, 09.12.2026)

Ekrandaki tüm yazıları, butonları ve çubukları **ESP32 çizer** (`xstr` / `fill`), dokunmaları koordinat olarak alır (`sendxy=1`).
HMI projesi artık **metin dosyalarından** üretiliyor ([nxwright](https://github.com/nixiewright/nxwright), Apache 2.0):
editörde elle sayfa / font / resim eklemek gerekmiyor.

## Dosyalar
| Yol | İçerik |
|---|---|
| `nextion/hmi/` | nxwright kaynak klasörü: `app.toml` (ekran, sayfa/resim/font sırası), `program.nx` (Program.s), `pages/*.page.toml` + `*.nx`, `fonts/*.zi`, `pictures/` |
| `nextion/lab_psu.HMI` | Bu klasörden üretilmiş proje dosyası (Nextion Editor'de açılır) |
| `nextion/lab_psu_nextion/` | `spec.py` (ekran tasarımı) → `build.py` (arka plan resimleri) + `gen_layout.py` (`nx_layout.h`) |

İçerik (eskiden elle yapılan adımların hepsi):
- Ekran **NX4832K035**, yön **90°** (480 × 320 yatay), kodlama **iso-8859-9**.
- 6 font, bu sırayla (id 0–5): `S12` Inter 13 piksel (12'de büyük harf noktaları/şapkaları kırpılıyordu; ad ve id aynı), `B16` Inter Bold 16, `M16 / M24 / M32 / M48` DejaVu Sans Mono Bold (Consolas yerine; aynı genişlikte tek aralıklı).
- 8 resim (id 0–7) ve 8 sayfa: `main, kanal, grafik, koruma, sistem, kp, ses, estop`; her sayfa `sta = 2`, `pic` = kendi arka planı.
- `grafik` sayfasında tek bileşen: Waveform `s0` (id 1), x 35 y 49 w 408 h 178, 3 kanal.
- `program.nx`: `baud=115200`, `sendxy=1`, `page 0`.

## TFT üretme
**A) Nextion Editor ile (en kolay):** `lab_psu.HMI`'yi Nextion Editor'de aç → **Compile** → **File › TFT file output**.
`.tft`'yi FAT32 microSD köküne kopyala, ekrana takıp enerji ver (yükleme bitince kartı çıkar) ya da USB-TTL ile **Upload**.

**B) nxwright ile (Windows, Python 3.11+):**
```
git clone https://github.com/nixiewright/nxwright
cd nxwright
pip install .
cd <repo>/nextion
nxwright compile hmi lab_psu.tft --download
nxwright upload lab_psu.tft --port COM5        (isteğe bağlı, USB-TTL ile)
```
Derleme Nextion Editor **1.68.2**'nin firmware'ini kullanır: bilgisayarda kuruluysa oradan alır, yoksa `--download` ile Nextion'ın sitesinden indirir (~50 MB).
Test edilen nxwright sürümü: commit `9b32ed2` (08.12.2026).

## Değiştirmek istersen
- Ekran tasarımı: `lab_psu_nextion/spec.py` → `python3 build.py` + `python3 gen_layout.py` → yeni PNG'leri
  `nxwright replace hmi picture <ad> <dosya>` ile koy, `nx_layout.h`'yi firmware'in `main/` klasörüne kopyala.
- Proje: `hmi/` içindeki metinleri düzenle → `nxwright check hmi` → `nxwright build hmi lab_psu.HMI` (ya da doğrudan `compile`).
- **Görüntü ters çıkarsa** (ekranın bağlantı ucu öbür tarafta): `nxwright device hmi --rotation 270` → yeniden derle.

## Nextion Editor Debug'da sekmeler neden değişmiyor?
HMI bileşensiz: sekmeler yalnız arka plan resmi. Dokunma koordinatı ESP'ye gider (`sendxy=1`, `67 00 xx 00 yy 01 FF FF FF`),
sayfayı ESP değiştirir (`ui.c` → `on_release` → `go()` → `page N`). ESP bağlı değilken sayfa değişmez — bu normal.
Debug'da denemek için: **Instruction Input** kutusuna `page 0` … `page 7` yaz, ya da DEMO_MODEL'li ESP'yi USB-TTL ile bağlayıp
**User MCU Input** ile o COM portunu seç.

## Test
`main.c`'de `DEMO_MODEL 1`: güç kartları olmadan benzetilmiş değerlerle çalışır. Menü, V-SET/I-LİM tuş takımı,
±0.1/±1, grafik, koruma, ses penceresi ve acil stop denenebilir.

Seri monitörde şu uyarılar kurulum hatası demektir:
| uyarı | sebep |
|---|---|
| `geçersiz font id` | 6 font eksik ya da sırası farklı |
| `geçersiz resim id` | 8 resim 0–7 sırasıyla eklenmemiş |
| `geçersiz sayfa id` | 8 sayfa yok |
| `geçersiz bileşen id` / `geçersiz değişken` | grafik sayfasında Waveform yok ya da id'si 1 değil |
