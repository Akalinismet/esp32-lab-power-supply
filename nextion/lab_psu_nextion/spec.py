# LAB PSU — Nextion NX4832K035 (480x320) HMI spesifikasyonu (tek kaynak)
# Bu dosyadan: arka plan PNG'leri, bileşen tablosu, nx_ids.h ve olay kodları üretilir.

C = dict(bg='#0B0F14', card='#141A22', bor='#263040', mut='#8B98A8', ink='#E6EDF3', dim='#5A6676',
         c1='#FFC53D', c2='#4CC9F0', c3='#C77DFF', ok='#3DDC84', warn='#FF9F43', bad='#FF6B6B', dimv='#4A5565')
CH = {1: C['c1'], 2: C['c2'], 3: C['c3']}

# Nextion fontları (Font Generator, kodlama iso-8859-9). id = listedeki sıra.
FONTS = [('S12', 'Inter', 12, False), ('B16', 'Inter', 16, True), ('M16', 'Consolas', 16, True),
         ('M24', 'Consolas', 24, True), ('M32', 'Consolas', 32, True), ('M48', 'Consolas', 48, True)]
FID = {f[0]: i for i, f in enumerate(FONTS)}

PAGES = ['main', 'kanal', 'grafik', 'koruma', 'sistem', 'kp', 'ses', 'estop']
NAV = [('GENEL', 'main'), ('KANAL', 'kanal'), ('GRAFİK', 'grafik'), ('KORUMA', 'koruma'), ('SİSTEM', 'sistem')]

# ---- statik çizim öğeleri (arka plana gömülür) ----
def R(x, y, w, h, fill=None, bd=None, r=0): return ('rect', x, y, w, h, fill, bd, r)
def T(x, y, s, f='S12', col='mut', w=None, al='l'): return ('text', x, y, s, f, col, w, al)
def L(x, y, w, col='bor'): return ('rect', x, y, w, 1, C[col] if col in C else col, None, 0)

# ---- bileşenler (Nextion'a eklenecek; sıra = id) ----
# (objname, tip, x, y, w, h, font, pco, bco, sta, xcen, txt, dokunma)
#  tip: t metin, b buton, j ilerleme çubuğu, s dalga formu, m hotspot
#  sta: 'crop' = arka plandan kırp (şeffaf görünür), 'solid' = düz renk
#  dokunma: None | 'id' (Send Component ID) | Nextion kodu
def t(n, x, y, w, h, f='S12', pco='ink', bco='card', sta='crop', xc=0, txt='', touch=None): return (n, 't', x, y, w, h, f, pco, bco, sta, xc, txt, touch)
def b(n, x, y, w, h, f='B16', pco='ink', bco='bor', txt='', touch='id', bco2='dim'): return (n, 'b', x, y, w, h, f, pco, bco, 'solid', 1, txt, touch, bco2)
def j(n, x, y, w, h, pco='ok', bco='bor', val=0): return (n, 'j', x, y, w, h, None, pco, bco, 'solid', 0, str(val), None)
def m(n, x, y, w, h, code): return (n, 'm', x, y, w, h, None, None, None, None, None, '', code)

def statusbar():
    st = [R(0, 0, 480, 22, C['bg']), L(0, 22, 480), T(5, 4, 'LAB PSU', 'B16', 'ink'),
          T(76, 5, 'GİRİŞ'), T(186, 5, 'YÜK'), T(282, 5, 'ISI')]
    comps = [t('tIn', 108, 4, 76, 15, bco='bg', txt='24.1V 4.62A'), t('tLoad', 210, 4, 34, 15, bco='bg', txt='89W'),
             j('jLoad', 246, 8, 32, 6, val=45), t('tTmp', 302, 4, 52, 15, bco='bg', txt='47°/39°'),
             t('tEs', 358, 3, 70, 16, f='S12', pco='ok', bco='bg', sta='solid', xc=1, txt='E-STOP OK'),
             t('tMic', 431, 3, 46, 16, f='S12', pco='bg', bco='ok', sta='solid', xc=1, txt='SES')]
    return st, comps

def navbar(active):
    st = [L(0, 289, 480)]
    comps = []
    for i, (n, pg) in enumerate(NAV):
        x = i * 96
        if pg == active: st.append(R(x, 290, 96, 30, C['ink']))
        st.append(T(x, 297, n, 'B16', 'bg' if pg == active else 'mut', 96, 'c'))
        if pg != active: comps.append(m(f'mNav{i}', x, 290, 96, 30, f'page {pg}'))
    return st, comps

P = {}   # page -> (static list, comps list, notes)

# ================= 0 main =================
st, co = statusbar()
for i, ch in enumerate((1, 2, 3)):
    x = 6 + i * 158; w = 152
    sub = ['300 W BUCK', 'LM2577+2596', 'XL6009'][i]
    rng = ['1.25–22 V · 20 A', '1.25–30 V · 3 A', '24–33 V · 1.5 A'][i]
    st += [R(x, 27, w, 236, C['card'], C['bor'], 6), R(x + 6, 31, 34, 18, CH[ch], None, 3), T(x + 6, 33, f'CH{ch}', 'B16', 'bg', 34, 'c'),
           T(x + 44, 35, sub), T(x + 6, 53, rng), L(x + 6, 172, w - 12), T(x + 6, 179, 'V-SET'), T(x + 6, 199, 'I-LİM')]
    S = [dict(on='ON', onb='ok', md='CV', mdc='ok', v='12.00 V', a='6.842 A', ac='ink', w='82.1 W', vs='12.00 V', il='10.0 A', rl='K1 kapalı · DAC 1966', bt='ÇIKIŞI KAPAT', btb='bor', btp='ink', vc=f'c{ch}'),
         dict(on='ON', onb='ok', md='CC sınırda', mdc='warn', v='4.37 V', a='1.500 A', ac='warn', w='6.6 W', vs='5.00 V', il='1.50 A', rl='K2 kapalı · DAC 3634', bt='ÇIKIŞI KAPAT', btb='bor', btp='ink', vc=f'c{ch}'),
         dict(on='OFF', onb='bor', md='RÖLE AÇIK', mdc='mut', v='28.00 V', a='0.000 A', ac='dimv', w='0.0 W', vs='28.00 V', il='0.80 A', rl='K3 açık · DAC 2277', bt='ÇIKIŞI AÇ', btb='ok', btp='bg', vc='dimv')][i]
    co += [t(f'tOn{ch}', x + w - 40, 31, 34, 18, f='S12', pco='bg' if S['on'] == 'ON' else 'mut', bco=S['onb'], sta='solid', xc=1, txt=S['on']),
           t(f'tMd{ch}', x + 6, 69, 120, 16, pco=S['mdc'], txt=S['md']),
           t(f'tV{ch}', x + 6, 88, w - 12, 34, f='M32', pco=S['vc'], txt=S['v']),
           t(f'tA{ch}', x + 6, 124, w - 12, 26, f='M24', pco=S['ac'], txt=S['a']),
           t(f'tW{ch}', x + 6, 151, w - 12, 18, f='M16', pco='mut', txt=S['w']),
           t(f'tVs{ch}', x + 52, 177, w - 58, 18, f='M16', xc=2, txt=S['vs'], touch='id'),
           t(f'tIl{ch}', x + 52, 197, w - 58, 18, f='M16', xc=2, txt=S['il'], touch='id'),
           t(f'tRl{ch}', x + 6, 218, w - 12, 15, pco='mut', txt=S['rl']),
           b(f'bOut{ch}', x + 6, 237, w - 12, 22, f='B16', pco=S['btp'], bco=S['btb'], txt=S['bt'])]
st += [T(6, 270, '"Hi ESP" → "channel two voltage" → "twelve point five" → "confirm"', 'S12', 'mut', 468)]
n_st, n_co = navbar('main'); st += n_st; co += n_co
P['main'] = (st, co)

# ================= 1 kanal =================
st, co = statusbar()
st += [R(6, 50, 256, 236, C['card'], C['bor'], 6), R(268, 50, 206, 236, C['card'], C['bor'], 6),
       T(152, 84, 'V', 'B16', 'mut'), T(14, 162, 'V-SET ince ayar'),
       T(276, 56, 'SON AYAR — GÜVENLİ SIRA', 'S12', 'mut'),
       T(312, 77, 'DAC ayarı', 'S12', 'ink'), T(312, 97, 'INA226 doğrula', 'S12', 'ink'), T(312, 117, 'Röle', 'S12', 'ink'), L(276, 138, 190)]
for k, lab in enumerate(['INA226 VBUS', 'Shunt gerilimi', 'INA139 çıkış', 'ISET PWM', 'DAC EEPROM', 'Vtaban / k']):
    st.append(T(276, 146 + k * 22, lab))
co += [t('tT1', 8, 27, 40, 20, f='B16', pco='mut', bco='bg', sta='solid', xc=1, txt='CH1', touch='id'),
       t('tT2', 52, 27, 40, 20, f='B16', pco='bg', bco='c2', sta='solid', xc=1, txt='CH2', touch='id'),
       t('tT3', 96, 27, 40, 20, f='B16', pco='mut', bco='bg', sta='solid', xc=1, txt='CH3', touch='id'),
       t('tKon', 428, 27, 46, 20, f='B16', pco='bg', bco='ok', sta='solid', xc=1, txt='ON'),
       t('tKv', 12, 56, 138, 50, f='M48', pco='c2', txt='12.50'),
       t('tKa', 12, 108, 160, 26, f='M24', txt='1.204 A'),
       t('tKmd', 12, 138, 40, 16, pco='ok', txt='CV'),
       t('tKw', 56, 138, 200, 16, pco='mut', txt='15.05 W · 0.84 Wh'),
       b('bM1', 12, 178, 58, 30, f='M16', txt='-1'), b('bM01', 74, 178, 58, 30, f='M16', txt='-0.1'),
       b('bP01', 136, 178, 58, 30, f='M16', txt='+0.1'), b('bP1', 198, 178, 58, 30, f='M16', txt='+1'),
       t('tKvs', 12, 214, 118, 32, f='M24', pco='ink', bco='bg', sta='solid', xc=1, txt='12.50 V', touch='id'),
       t('tKil', 138, 214, 118, 32, f='M24', pco='ink', bco='bg', sta='solid', xc=1, txt='2.00 A', touch='id'),
       t('tKr', 12, 254, 244, 15, pco='mut', txt='Aralık 1.25–30 V · maks. 3 A')]
for k in (1, 2, 3):
    co += [t(f'tQ{k}', 276, 55 + k * 20, 30, 16, f='S12', pco='bg', bco='ok', sta='solid', xc=1, txt='OK'),
           t(f'tQd{k}', 396, 55 + k * 20, 72, 16, pco='mut', xc=2, txt=['kod 2525', '-0.2 %', 'kapalı'][k - 1])]
for k in range(6):
    co.append(t(f'tK{k + 1}', 372, 146 + k * 22, 96, 16, xc=2, txt=['12.48 V', '24.1 mV', '1.13 V', '%57', '4095', '19.2 / 8.39'][k]))
n_st, n_co = navbar('kanal'); st += n_st; co += n_co
P['kanal'] = (st, co)

# ================= 2 grafik =================
st, co = statusbar()
st += [R(34, 48, 410, 180, None, C['bor'], 0), T(186, 30, 'V', 'B16', 'c2'), R(200, 37, 14, 3, C['c2']),
       T(220, 30, 'A', 'B16', 'ink'), R(234, 37, 14, 3, C['ink']), T(254, 31, 'LİMİT', 'S12', 'warn'), R(288, 37, 10, 2, C['warn'])]
for k, (n, w) in enumerate([('CH1', 40), ('CH2', 40), ('CH3', 40), ('HEPSİ', 50)]):
    x = 6 + sum([40, 40, 40, 50][:k]) + 4 * k
    co.append(t(f'tG{k + 1}', x, 27, w, 18, f='S12', pco='bg' if k == 1 else 'mut', bco='c2' if k == 1 else 'bg', sta='solid', xc=1, txt=n, touch='id'))
for k, n in enumerate(['10 sn', '60 sn', '5 dk', '30 dk']):
    co.append(t(f'tR{k + 1}', 304 + k * 43, 27, 41, 18, f='S12', pco='bg' if k == 1 else 'mut', bco='ink' if k == 1 else 'bg', sta='solid', xc=1, txt=n, touch='id'))
co.append(('s0', 's', 35, 49, 408, 178, None, None, 'card', 'solid', None, '3 kanal: 0=V 1=A 2=limit', None))
for k in range(4):
    co.append(t(f'tY{k + 1}', 2, 48 + k * 56, 30, 15, pco='c2', bco='bg', xc=2, txt=['30V', '20V', '10V', '0V'][k]))
    co.append(t(f'tY{k + 5}', 447, 48 + k * 56, 31, 15, pco='ink', bco='bg', xc=0, txt=['3A', '2A', '1A', '0A'][k]))
co += [t('tX1', 34, 231, 60, 15, pco='mut', bco='bg', txt='-60 s'), t('tX2', 209, 231, 60, 15, pco='mut', bco='bg', xc=1, txt='-30 s'),
       t('tX3', 384, 231, 60, 15, pco='mut', bco='bg', xc=2, txt='şimdi'),
       t('tEv1', 6, 249, 232, 15, pco='ok', bco='bg', txt='-37 s ses: 12.5 V'), t('tEv2', 242, 249, 232, 15, pco='warn', bco='bg', txt='-10 s CC 2.0 A')]
for k in range(5):
    st.append(R(6 + k * 94, 267, 90, 19, C['card'], None, 3))
    co.append(t(f'tSt{k + 1}', 9 + k * 94, 269, 84, 15, xc=1, txt=['Ort 9.98 V', 'Ort 1.46 A', 'Tepe 2.00 A', '0.26 Wh', 'CC 10 s'][k]))
n_st, n_co = navbar('grafik'); st += n_st; co += n_co
P['grafik'] = (st, co)

# ================= 3 koruma =================
st, co = statusbar()
fixed = {1: ['Maks 22.0 V · 20 A', 'CB1 20 A', 'TVS P6KE33A'], 2: ['Maks 30.0 V · 3 A', 'F2 5 A', 'TVS P6KE39CA'], 3: ['24–33 V · 1.5 A', 'F3 2 A', 'TVS P6KE39CA']}
for i, ch in enumerate((1, 2, 3)):
    x = 6 + i * 158; w = 152
    st += [R(x, 27, w, 208, C['card'], C['bor'], 6), R(x + 6, 31, 34, 18, CH[ch], None, 3), T(x + 6, 33, f'CH{ch}', 'B16', 'bg', 34, 'c'),
           T(x + 6, 56, 'OVP', 'B16', 'ink'), T(x + 6, 110, 'Akım aşımında'), T(x + 6, 152, 'KES gecikme'), L(x + 6, 172, w - 12),
           T(x + 6, 177, 'SABİT (kodda)', 'S12', 'dim')] + [T(x + 6, 192 + k * 14, fixed[ch][k], 'S12', 'dim') for k in range(3)]
    co += [b(f'bOv{ch}', x + w - 66, 54, 60, 22, f='S12', pco='bg' if ch == 1 else 'mut', bco='ok' if ch == 1 else 'bor', txt='AÇIK' if ch == 1 else 'KAPALI'),
           t(f'tOv{ch}', x + 6, 80, w - 12, 26, f='M24', pco='ink' if ch == 1 else 'dimv', bco='bg', sta='solid', xc=1, txt='13.00 V' if ch == 1 else '—', touch='id'),
           b(f'bCc{ch}', x + 6, 126, 68, 22, f='S12', pco='bg' if ch != 2 else 'mut', bco=f'c{ch}' if ch != 2 else 'bor', txt='SINIRLA'),
           b(f'bKs{ch}', x + 78, 126, 68, 22, f='S12', pco='bg' if ch == 2 else 'mut', bco=f'c{ch}' if ch == 2 else 'bor', txt='KES'),
           t(f'tDl{ch}', x + 82, 150, 64, 18, f='M16', xc=2, txt='50 ms' if ch == 2 else '100 ms', touch='id')]
st += [R(6, 240, 230, 46, C['card'], None, 6), T(12, 244, 'GENEL (sabit): 200 W · 75 °C kes', 'S12', 'mut'), T(12, 262, 'Giriş 15 A · fan tam devir 60 °C', 'S12', 'mut'),
       R(242, 240, 232, 46, C['card'], None, 6)]
co += [t('tE1', 248, 244, 222, 15, pco='warn', txt='14:21 CH2 KES 3.0 A'), t('tE2', 248, 264, 222, 15, pco='bad', txt='13:58 CH1 OVP 13.21 V')]
n_st, n_co = navbar('koruma'); st += n_st; co += n_co
P['koruma'] = (st, co)

# ================= 4 sistem =================
st, co = statusbar()
i2c = ['0x40 INA226 CH1', '0x41 INA226 CH2', '0x44 INA226 CH3', '0x45 INA226 giriş', '0x60 MCP4725 CH1', '0x61 MCP4725 CH2', '0x38 AHT10', 'I2C1 0x60 DAC CH3']
st += [R(6, 27, 152, 259, C['card'], None, 6), T(12, 32, 'I2C CİHAZLARI', 'S12', 'mut')]
for k, n in enumerate(i2c):
    st.append(T(28, 52 + k * 27, n, 'S12', 'ink'))
    co.append(t(f'tD{k + 1}', 12, 54 + k * 27, 10, 10, bco='ok', sta='solid', txt=''))
labs = ['NTC1 CH1', 'NTC2 SMPS', 'AHT10', 'Fan', 'Giriş', 'Toplam']
vals = ['47.2 °C', '39.8 °C', '33.1 °C %38', '%55', '24.1V 4.62A', '89 / 200 W']
st += [R(164, 27, 152, 259, C['card'], None, 6), T(170, 32, 'ISI · FAN · GÜÇ', 'S12', 'mut')]
for k in range(6):
    st.append(T(170, 52 + k * 36, labs[k], 'S12', 'mut'))
    co.append(t(f'tS{k + 1}', 170, 67 + k * 36, 140, 18, f='M16', txt=vals[k]))
st += [R(322, 27, 152, 259, C['card'], None, 6), T(328, 32, 'SESLİ KOMUT', 'S12', 'mut'),
       T(328, 56, 'Sesli komut', 'S12', 'ink'), T(328, 84, 'Bip', 'S12', 'ink'), T(328, 112, '±0.1 V onaysız', 'S12', 'ink'),
       T(328, 142, 'Uyandırma: "Hi ESP"'), T(328, 160, 'Model: MultiNet7 EN'), T(328, 178, 'Dinleme: 6 s'), T(328, 202, 'Mikrofon seviyesi')]
for k in range(3):
    co.append(b(f'bV{k + 1}', 420, 52 + k * 28, 48, 22, f='S12', pco='bg', bco='ok', txt='AÇIK'))
co += [j('jMic', 328, 222, 140, 8, val=22), t('tFw', 328, 262, 140, 15, pco='mut', txt='FW 0.3.0 · esp-sr 2.6')]
n_st, n_co = navbar('sistem'); st += n_st; co += n_co
P['sistem'] = (st, co)

# ================= 5 kp (tuş takımı) =================
st = [R(0, 0, 480, 320, C['bg'])]
co = [t('tKt', 10, 6, 460, 20, f='B16', bco='bg', txt='CH2 · V-SET'),
      t('tKd', 10, 30, 300, 50, f='M48', pco='c2', bco='card', sta='solid', xc=2, txt='12.5'),
      t('tKr', 318, 34, 152, 40, pco='mut', bco='bg', txt='1.25–30 V')]
keys = [['7', '8', '9', 'SİL'], ['4', '5', '6', 'TEMİZLE'], ['1', '2', '3', 'İPTAL'], ['0', '.', '00', 'TAMAM']]
code = {'SİL': 'tKd.txt-=1', 'TEMİZLE': 'tKd.txt=""', 'İPTAL': 'id', 'TAMAM': 'id'}
names = {'SİL': 'bDel', 'TEMİZLE': 'bClr', 'İPTAL': 'bEsc', 'TAMAM': 'bOk', '.': 'bDot', '00': 'b00'}
for r, row in enumerate(keys):
    for c, k in enumerate(row):
        n = names.get(k, f'b{k}')
        bc = 'ok' if k == 'TAMAM' else ('bor' if c < 3 else 'card')
        pc = 'bg' if k == 'TAMAM' else 'ink'
        co.append(b(n, 10 + c * 116, 86 + r * 58, 112, 54, f='M24' if c < 3 else 'B16', pco=pc, bco=bc, txt=k,
                    touch=code.get(k, f'tKd.txt+="{k}"')))
P['kp'] = (st, co)

# ================= 6 ses (sesli komut penceresi) =================
st = [('bgpage', 'main'), R(0, 0, 480, 320, 'rgba(11,15,20,0.82)'), R(50, 26, 380, 266, C['card'], C['warn'], 10)]
co = [t('tH', 66, 34, 348, 22, f='B16', txt='Dinliyorum…'),
      t('tP1', 66, 62, 112, 18, f='S12', pco='bg', bco='warn', sta='solid', xc=1, txt='1 Kanal'),
      t('tP2', 184, 62, 112, 18, f='S12', pco='mut', bco='bor', sta='solid', xc=1, txt='2 Değer'),
      t('tP3', 302, 62, 112, 18, f='S12', pco='mut', bco='bor', sta='solid', xc=1, txt='3 Onay'),
      t('tL1', 66, 90, 348, 18, pco='mut', txt='Kanalı ve büyüklüğü söyleyin:'),
      t('tL2', 66, 112, 348, 34, f='M24', pco='c2', xc=1, txt='"channel two voltage"'),
      t('tL3', 66, 152, 348, 18, pco='mut', txt='"channel one current" · "all outputs off"'),
      t('tL4', 66, 174, 348, 18, pco='mut', txt='"cancel" her adımda geçerli'),
      j('jT', 66, 204, 348, 6, pco='warn', val=62),
      b('bNo', 66, 222, 168, 40, f='B16', txt='İPTAL'), b('bYes', 246, 222, 168, 40, f='B16', pco='bg', bco='ok', txt='ONAYLA', bco2='dim')]
P['ses'] = (st, co)

# ================= 7 estop =================
co = []
st = [R(0, 0, 480, 320, C['bg']), R(6, 8, 468, 120, '#2A1215', C['bad'], 8),
      T(20, 18, 'ACİL STOP BASILI', 'M32', 'bad'),
      T(20, 58, 'Röle bobinleri donanımla kesildi (RLY_GND açık).', 'S12', 'ink'),
      T(20, 76, 'DAC\'lar en düşük gerilime çekildi. Ayar komutları kilitli.', 'S12', 'ink'),
      T(20, 100, 'Devam: kırmızı butonu çevirerek açın, sonra OUT ile çıkışları açın.', 'S12', 'mut')]
for i, ch in enumerate((1, 2, 3)):
    x = 6 + i * 158
    st += [R(x, 136, 152, 92, C['card'], C['bor'], 6), R(x + 6, 140, 34, 18, CH[ch], None, 3), T(x + 6, 142, f'CH{ch}', 'B16', 'bg', 34, 'c'),
           R(x + 92, 140, 54, 18, C['bad'], None, 3), T(x + 92, 143, 'KESİLDİ', 'S12', 'bg', 54, 'c'), T(x + 6, 166, '0.00 V', 'M32', 'dimv')]
    co.append(t(f'tEsv{ch}', x + 6, 206, 140, 16, pco='mut', txt='V-SET 12.00 V korunur'))
st += [R(6, 236, 468, 48, C['card'], None, 6), T(12, 242, '"all outputs off" yine çalışır · IO3 ESTOP_SNS = HIGH', 'S12', 'mut')]
co.append(t('tElog', 12, 262, 456, 16, pco='mut', txt='14:32:07 acil stop · CH1 6.84 A, CH2 1.50 A yük altındaydı'))
P['estop'] = (st, co)
