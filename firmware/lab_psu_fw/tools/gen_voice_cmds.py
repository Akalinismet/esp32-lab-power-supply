#!/usr/bin/env python3
"""ESP-SR MultiNet7 (English) komut tablolarını üretir -> main/voice_cmds.c

MultiNet en fazla ~200 komut destekler. Virgüllü değerler için iki adımlı diyalog
kullanılır ve aktif komut listesi çalışırken değiştirilir:

  ANA liste  : "channel two voltage"  -> DEĞER listesi (CH2, V) yüklenir
  DEĞER listesi: "twelve point five"  -> ekranda onay -> ANA liste geri yüklenir
  ANA liste  : "confirm" / "cancel"

Kanal aralıkları değişirse burayı düzenleyip çalıştır:  python3 tools/gen_voice_cmds.py
"""
import os

ONES = ['zero', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten',
        'eleven', 'twelve', 'thirteen', 'fourteen', 'fifteen', 'sixteen', 'seventeen', 'eighteen', 'nineteen']
TENS = {20: 'twenty', 30: 'thirty', 40: 'forty', 50: 'fifty'}
CHW = {1: 'one', 2: 'two', 3: 'three'}

def num(n):
    if n < 20: return ONES[n]
    t, o = (n // 10) * 10, n % 10
    return TENS[t] + ('' if o == 0 else ' ' + ONES[o])

def words(x):                       # 12.5 -> "twelve point five", 0.3 -> "zero point three"
    t = int(round(x * 10)); i, d = divmod(t, 10)
    return num(i) + ('' if d == 0 else ' point ' + ONES[d])

def frange(a, b, s):                # kapalı aralık, 0.1 hassasiyet
    out, k = [], int(round(a * 10))
    while k <= int(round(b * 10)) + 0:
        out.append(k / 10); k += int(round(s * 10))
    return out

# ---------------- DEĞER listeleri (kanal, büyüklük) ----------------
# Gerilim: 10 V altı 0.1 V, üstü 0.5 V adım (CH3 24–55 V: 0.5 V). Kalan hassasiyet: "up/down a little" (±0.1 V).
# Akım  : CH1 0.5 A, CH2/CH3 0.1 A adım.
VALUES = {
    (1, 'V'): frange(1.5, 9.9, 0.1) + frange(10.0, 22.0, 0.5),
    (2, 'V'): frange(1.5, 9.9, 0.1) + frange(10.0, 30.0, 0.5),
    (3, 'V'): frange(24.0, 55.0, 0.5),
    (1, 'I'): frange(0.5, 20.0, 0.5),
    (2, 'I'): frange(0.1, 3.0, 0.1),
    (3, 'I'): frange(0.1, 3.0, 0.1),
}
# yaygın değerler 0.5 V ızgarasında yoksa ekle (Li-ion / kurşun asit)
EXTRA_V = [11.1, 12.6, 13.8, 14.4, 14.8, 16.8, 25.2, 29.4]
for ch in (1, 2):
    vmax = 22.0 if ch == 1 else 30.0
    for v in EXTRA_V:
        if v <= vmax and v not in VALUES[(ch, 'V')]: VALUES[(ch, 'V')].append(v)
    VALUES[(ch, 'V')].sort()

# ---------------- ANA liste ----------------
MAIN = []  # (action, ch, value, phrase)
for ch in (1, 2, 3):
    MAIN += [('VC_SELECT_V', ch, 0.0, f'channel {CHW[ch]} voltage'),
             ('VC_SELECT_I', ch, 0.0, f'channel {CHW[ch]} current'),
             ('VC_NUDGE', ch, +0.1, f'channel {CHW[ch]} up a little'),
             ('VC_NUDGE', ch, -0.1, f'channel {CHW[ch]} down a little'),
             ('VC_NUDGE', ch, +1.0, f'channel {CHW[ch]} up one volt'),
             ('VC_NUDGE', ch, -1.0, f'channel {CHW[ch]} down one volt'),
             ('VC_OFF', ch, 0.0, f'channel {CHW[ch]} off')]
MAIN += [('VC_ALL_OFF', 0, 0.0, 'all outputs off'), ('VC_ALL_OFF', 0, 0.0, 'everything off'),
         ('VC_CONFIRM', 0, 0.0, 'confirm'), ('VC_CONFIRM', 0, 0.0, 'yes confirm'),
         ('VC_CANCEL', 0, 0.0, 'cancel'), ('VC_CANCEL', 0, 0.0, 'never mind'),
         ('VC_SHOW_STATUS', 0, 0.0, 'show status'), ('VC_SHOW_GRAPH', 0, 0.0, 'show graph'),
         ('VC_SHOW_MAIN', 0, 0.0, 'main screen')]

# değer listelerine her zaman eklenen güvenlik komutları (ANA tablodaki ID'leri ile)
SAFETY = [i + 1 for i, m in enumerate(MAIN) if m[0] in ('VC_ALL_OFF', 'VC_CANCEL')]

assert len({m[3] for m in MAIN}) == len(MAIN)
for k, v in VALUES.items():
    assert len(v) + len(SAFETY) <= 190, (k, len(v))
    assert len({words(x) for x in v}) == len(v)

out = os.path.join(os.path.dirname(__file__), '..', 'main', 'voice_cmds.c')
with open(out, 'w') as f:
    f.write('// OTOMATİK ÜRETİLDİ: tools/gen_voice_cmds.py — elle düzenleme.\n#include "voice_cmds.h"\n\n')
    f.write('const voice_cmd_t VOICE_MAIN[] = {\n')
    for i, (a, ch, v, p) in enumerate(MAIN, start=1):
        f.write(f'    {{{i:3d}, {a:<15s}, {ch}, {v:5.1f}f, "{p}"}},\n')
    f.write('};\nconst size_t VOICE_MAIN_N = sizeof(VOICE_MAIN) / sizeof(VOICE_MAIN[0]);\n\n')
    f.write('const int16_t VOICE_SAFETY_IDS[] = {' + ', '.join(map(str, SAFETY)) + '};\n')
    f.write('const size_t VOICE_SAFETY_N = sizeof(VOICE_SAFETY_IDS) / sizeof(VOICE_SAFETY_IDS[0]);\n\n')
    names = []
    for (ch, q), vals in VALUES.items():
        nm = f'VAL_CH{ch}_{q}'; names.append((nm, ch, q, len(vals)))
        f.write(f'static const voice_val_t {nm}[] = {{\n')
        for v in vals: f.write(f'    {{{v:5.1f}f, "{words(v)}"}},\n')
        f.write('};\n')
    f.write('\nconst voice_val_list_t VOICE_VALUE_LISTS[] = {\n')
    for nm, ch, q, n in names:
        f.write(f'    {{{ch}, {"VQ_VOLT" if q == "V" else "VQ_AMP"}, {n}, {nm}}},\n')
    f.write('};\nconst size_t VOICE_VALUE_LISTS_N = sizeof(VOICE_VALUE_LISTS) / sizeof(VOICE_VALUE_LISTS[0]);\n\n')
    f.write('const voice_cmd_t *voice_main_find(int id)\n{\n'
            '    if (id < 1 || id > (int)VOICE_MAIN_N) return NULL;\n    return &VOICE_MAIN[id - 1];\n}\n\n'
            'const voice_val_list_t *voice_value_list(uint8_t ch, uint8_t qty)\n{\n'
            '    for (size_t i = 0; i < VOICE_VALUE_LISTS_N; i++)\n'
            '        if (VOICE_VALUE_LISTS[i].ch == ch && VOICE_VALUE_LISTS[i].qty == qty) return &VOICE_VALUE_LISTS[i];\n'
            '    return NULL;\n}\n')
print(f'ANA liste: {len(MAIN)} komut')
for (ch, q), v in VALUES.items():
    print(f'  CH{ch} {q}: {len(v):3d} değer ({v[0]}…{v[-1]}) + {len(SAFETY)} güvenlik')
