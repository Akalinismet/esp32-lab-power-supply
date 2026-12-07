# LAB PSU — Nextion NX4832K035 kurulumu (bileşensiz, ~15 dk)

Ekrandaki tüm yazıları, butonları ve çubukları **ESP32 çizer** (`xstr` / `fill`), dokunmaları koordinat olarak alır (`sendxy=1`).
Editörde bileşen yerleştirmezsin — yalnız sayfa, resim, font ve **tek bir dalga formu**.

## 1. Proje
**File › New** → cihaz **NX4832K035_011**, yön **0° yatay** (480×320), **Character encoding: iso-8859-9**.

## 2. Fontlar — Tools › Font Generator (kodlama iso-8859-9), bu sırayla ekle
Inter ücretsiz (Google Fonts), Consolas Windows'ta hazır.

| id | yazı tipi | yükseklik | kalınlık |
|---|---|---|---|
| 0 | Inter | 12 | Regular |
| 1 | Inter | 16 | Bold |
| 2 | Consolas | 16 | Bold |
| 3 | Consolas | 24 | Bold |
| 4 | Consolas | 32 | Bold |
| 5 | Consolas | 48 | Bold |

## 3. Resimler
Picture panelinde **+** → `arkaplan/` klasöründeki 8 PNG'yi **0'dan 7'ye sırayla** ekle.

## 4. Sayfalar
8 sayfa oluştur (sağ tık › Add / Rename). Her sayfada `sta = image`, `pic = sayfa no`. Başka hiçbir şey ekleme.

| no | ad | arka plan |
|---|---|---|
| 0 | `main` | pic 0 |
| 1 | `kanal` | pic 1 |
| 2 | `grafik` | pic 2 |
| 3 | `koruma` | pic 3 |
| 4 | `sistem` | pic 4 |
| 5 | `kp` | pic 5 |
| 6 | `ses` | pic 6 |
| 7 | `estop` | pic 7 |

## 5. Grafik sayfasındaki tek bileşen
`grafik` sayfasına **Waveform** ekle (id 1 olur, adı `s0` kalsın):
`x = 35, y = 49, w = 408, h = 178, ch = 3, bco = 4292, gdc = 6438, gdw = 68, gdh = 59, pco0 = 20062, pco1 = 59262, pco2 = 64744`

## 6. Program.s
`page 0` satırından **önce** iki satır ekle:
```
baud=115200
sendxy=1
```
**Compile** → **File › TFT file output** → `.tft`'yi FAT32 microSD köküne kopyala, ekrana takıp enerji ver
(yükleme bitince kartı çıkar). Ya da USB-TTL ile **Upload**.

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

## Değiştirmek istersen
`spec.py`'yi düzenle → `python3 build.py` (resimler) + `python3 gen_layout.py` (`nx_layout.h`) → yeni resimleri editöre,
`nx_layout.h`'yi firmware'in `main/` klasörüne koy. `alanlar.md` ESP'nin çizdiği tüm alanların listesidir (bilgi amaçlı).
