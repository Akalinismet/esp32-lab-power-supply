"""spec.py -> nx_layout.h (ESP'nin xstr ile çizdiği alanlar + dokunma bölgeleri) ve alanlar.md"""
import re
from spec import *

def col(c): return C.get(c, c) if c else None
def c565(h):
    h = h.lstrip('#'); r, g, b = int(h[:2], 16), int(h[2:4], 16), int(h[4:], 16)
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)

fields, zones, wave = [], [], None
for pi, pname in enumerate(PAGES):
    for c in P[pname][1]:
        n, tp, x, y, w, h = c[:6]
        f, pco, bco, sta, xc, txt, touch = c[6:13]
        P_ = pname.upper()
        if tp == 's':
            wave = (pi, n, x, y, w, h); continue
        if tp == 'm':
            tgt = PAGES.index(touch.split()[1])
            zones.append(dict(page=pi, name=f'{P_}_{n}', x=x, y=y, w=w, h=h, field=None, nav=tgt, key=0)); continue
        kind = {'t': 0, 'b': 1, 'j': 2}[tp]
        if kind == 2:
            fd = dict(page=pi, name=f'{P_}_{n}', kind=2, x=x, y=y, w=w, h=h, font=0, xcen=0, sta=1,
                      pco=c565(col(pco)), bco=c565(col(bco)), bco2=0, txt=txt)
        else:
            solid = (tp == 'b') or sta == 'solid'
            fd = dict(page=pi, name=f'{P_}_{n}', kind=kind, x=x, y=y, w=w, h=h, font=FID[f], xcen=xc, sta=1 if solid else 0,
                      pco=c565(col(pco)), bco=c565(col(bco)) if solid else pi, bco2=c565(col(c[13])) if tp == 'b' else 0, txt=txt)
        fields.append(fd)
        if touch:
            key = 0
            if pname == 'kp' and touch != 'id':
                key = {'tKd.txt-=1': 8, 'tKd.txt=""': 127}.get(touch, None)
                if key is None: key = ord(txt) if len(txt) == 1 else ord('0') + 100   # '00' -> özel
            zones.append(dict(page=pi, name=f'{P_}_{n}', x=x, y=y, w=w, h=h, field=len(fields) - 1, nav=-1, key=key))

h = ['// OTOMATİK ÜRETİLDİ: lab_psu_nextion/gen_layout.py (spec.py) — elle düzenleme.',
     '// ESP, ekrandaki tüm değişken yazıları xstr ile bu alanlara çizer; dokunmalar (sendxy=1) bu bölgelerle eşlenir.',
     '#pragma once', '#include <stdint.h>', '',
     'typedef enum {'] + [f'    NXP_{n.upper()} = {i},' for i, n in enumerate(PAGES)] + ['    NXP_COUNT', '} nx_page_t;', '',
     'static const char *const NX_PAGE_NAME[NXP_COUNT] = {' + ', '.join(f'"{n}"' for n in PAGES) + '};', '',
     'typedef struct { uint8_t page, kind, font, xcen, sta; uint16_t x, y, w, h, pco, bco, bco2; } nx_field_t;  // kind 0 metin, 1 buton, 2 çubuk; sta 0 = kırp (bco = resim id), 1 = düz renk',
     'typedef struct { uint8_t page; uint16_t x, y, w, h; int16_t field; int8_t nav; uint8_t key; } nx_zone_t;   // nav: hedef sayfa (-1 yok), key: tuş takımı karakteri', '']
for i, f in enumerate(fields): h.append(f'#define NXF_{f["name"]:<16s} {i}')
h.append(f'#define NXF_COUNT {len(fields)}\n')
for i, z in enumerate(zones): h.append(f'#define NXZ_{z["name"]:<16s} {i}')
h.append(f'#define NXZ_COUNT {len(zones)}\n')
# numaralı gruplar -> diziler (indeks = numara)
for kind, items, pre in (('F', fields, 'NXF'), ('Z', zones, 'NXZ')):
    groups = {}
    for i, it in enumerate(items):
        m = re.match(r'(.+?)(\d+)$', it['name'])
        if m and not it['name'].startswith('KP_'): groups.setdefault(m.group(1), {})[int(m.group(2))] = i
    for base, d in groups.items():
        if len(d) < 2: continue
        arr = [str(d.get(k, -1)) for k in range(max(d) + 1)]
        h.append(f'static const int16_t {pre}_{base}_[{len(arr)}] = {{{", ".join(arr)}}};')
h.append('')
# durum çubuğu alanları: sayfa 0..4 için [tIn, tLoad, jLoad, tTmp, tEs, tMic]
st = ['tIn', 'tLoad', 'jLoad', 'tTmp', 'tEs', 'tMic']
idx = {f['name']: i for i, f in enumerate(fields)}
h.append('static const int16_t NXF_STATUS[5][6] = {')
for p in PAGES[:5]: h.append('    {' + ', '.join(str(idx[f'{p.upper()}_{s}']) for s in st) + '},')
h.append('};\n')
h.append('static const nx_field_t NX_FIELDS[NXF_COUNT] = {')
for f in fields:
    h.append(f'    {{{f["page"]}, {f["kind"]}, {f["font"]}, {f["xcen"]}, {f["sta"]}, {f["x"]}, {f["y"]}, {f["w"]}, {f["h"]}, {f["pco"]}, {f["bco"]}, {f["bco2"]}}},  // {f["name"]}')
h.append('};\n')
h.append('static const nx_zone_t NX_ZONES[NXZ_COUNT] = {')
for z in zones:
    fld = z['field'] if z['field'] is not None else -1
    h.append(f'    {{{z["page"]}, {z["x"]}, {z["y"]}, {z["w"]}, {z["h"]}, {fld}, {z["nav"]}, {z["key"]}}},  // {z["name"]}')
h.append('};\n')
wp, wn, wx, wy, ww, wh = wave
h.append(f'// Nextion\'da elle eklenen TEK bileşen: grafik sayfasında dalga formu "{wn}" (id 1), {ww}x{wh} @ {wx},{wy}')
h.append(f'#define NX_WAVE_ID 1\n#define NX_WAVE_W {ww - 0}\n#define NX_WAVE_H {wh}')
open('out/nx_layout.h', 'w').write('\n'.join(h) + '\n')

md = ['# ESP\'nin çizdiği alanlar (bilgi amaçlı — editörde eklenmez)\n',
      'Ekranda Nextion bileşeni yoktur (grafik sayfasındaki dalga formu hariç). ESP32 bu alanlara `xstr` ile yazı, `fill` ile çubuk çizer; '
      'dokunmaları (`sendxy=1`) aşağıdaki bölgelerle eşler. Kaynak: `spec.py` → `python3 build.py && python3 gen_layout.py`.\n']
for pi, pname in enumerate(PAGES):
    md.append(f'\n## {pi} · {pname}\n\n| alan | tür | x | y | w | h | font | dokunma |\n|---|---|---|---|---|---|---|---|')
    zf = {z['field'] for z in zones if z['page'] == pi}
    for i, f in enumerate(fields):
        if f['page'] != pi: continue
        md.append(f'| `{f["name"].split("_", 1)[1]}` | {["metin", "buton", "çubuk"][f["kind"]]} | {f["x"]} | {f["y"]} | {f["w"]} | {f["h"]} | {f["font"]} | {"✓" if i in zf else ""} |')
    for z in zones:
        if z['page'] == pi and z['nav'] >= 0:
            md.append(f'| `{z["name"].split("_", 1)[1]}` | menü → {PAGES[z["nav"]]} | {z["x"]} | {z["y"]} | {z["w"]} | {z["h"]} | | ✓ |')
open('out/alanlar.md', 'w').write('\n'.join(md) + '\n')
print(len(fields), 'alan,', len(zones), 'dokunma bölgesi, dalga:', wave)
