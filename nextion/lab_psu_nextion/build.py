import json, os, html, csv, asyncio
from spec import *
from playwright.sync_api import sync_playwright

OUT = 'out'
os.makedirs(f'{OUT}/arkaplan', exist_ok=True); os.makedirs(f'{OUT}/onizleme', exist_ok=True)

def col(c):
    if c is None: return None
    return C.get(c, c)
def rgb565(hx):
    hx = hx.lstrip('#'); r, g, b_ = int(hx[0:2], 16), int(hx[2:4], 16), int(hx[4:6], 16)
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b_ >> 3)

FONTCSS = {'S12': ("Inter", 12, 400), 'B16': ("Inter", 16, 700), 'M16': ("'DejaVu Sans Mono'", 16, 700),
           'M24': ("'DejaVu Sans Mono'", 24, 700), 'M32': ("'DejaVu Sans Mono'", 32, 700), 'M48': ("'DejaVu Sans Mono'", 48, 700)}
def fstyle(f):
    fam, h, wgt = FONTCSS[f]
    return f"font-family:{fam};font-size:{h*0.78:.1f}px;font-weight:{wgt};line-height:{h}px"

def static_html(items):
    out = []
    for it in items:
        if it[0] == 'bgpage':
            out.append(static_html(P[it[1]][0]) + comps_html(P[it[1]][1], ghost=True)); continue
        if it[0] == 'rect':
            _, x, y, w, h, fill, bd, r = it
            s = f'left:{x}px;top:{y}px;width:{w}px;height:{h}px;border-radius:{r}px;'
            if fill: s += f'background:{fill};'
            if bd: s += f'box-shadow:inset 0 0 0 1px {bd};'
            out.append(f'<div style="position:absolute;{s}"></div>')
        elif it[0] == 'text':
            _, x, y, s, f, c, w, al = it
            ww = f'width:{w}px;' if w else 'white-space:nowrap;'
            ta = {'l': 'left', 'c': 'center', 'r': 'right'}[al]
            out.append(f'<div style="position:absolute;left:{x}px;top:{y}px;{ww}text-align:{ta};color:{col(c)};{fstyle(f)}">{html.escape(s)}</div>')
    return ''.join(out)

def comps_html(comps, ghost=False):
    """önizleme: bileşenleri örnek değerleriyle çiz (ghost=True: yalnız hayalet, ses penceresi altı için)"""
    out = []
    for c in comps:
        n, tp, x, y, w, h = c[:6]
        if tp == 'm': continue
        f, pco, bco, sta, xc, txt = c[6:12]
        if tp == 's':
            out.append(f'<div style="position:absolute;left:{x}px;top:{y}px;width:{w}px;height:{h}px;background:{col(bco)}">'
                       f'<svg width="{w}" height="{h}" style="position:absolute;left:0;top:0">'
                       + ''.join(f'<line x1="{gx}" y1="0" x2="{gx}" y2="{h}" stroke="#1E2632"/>' for gx in range(68, w, 68))
                       + ''.join(f'<line x1="0" y1="{gy}" x2="{w}" y2="{gy}" stroke="#1E2632"/>' for gy in range(59, h, 59))
                       + f'<polyline fill="none" stroke="{C["warn"]}" stroke-dasharray="5 4" points="0,{h*0.5} 160,{h*0.5} 160,{h*0.333} 408,{h*0.333}"/>'
                       + f'<polyline fill="none" stroke="{C["c2"]}" stroke-width="2" points="0,{h*0.83} 150,{h*0.83} 160,{h*0.6} 175,{h*0.58} 345,{h*0.58} 352,{h*0.64} 408,{h*0.64}"/>'
                       + f'<polyline fill="none" stroke="{C["ink"]}" stroke-width="1.5" points="0,{h*0.5} 150,{h*0.5} 175,{h*0.6} 345,{h*0.58} 350,{h*0.33} 408,{h*0.33}"/></svg></div>')
            continue
        if tp == 'j':
            out.append(f'<div style="position:absolute;left:{x}px;top:{y}px;width:{w}px;height:{h}px;background:{col(bco)}"><div style="width:{txt}%;height:{h}px;background:{col(pco)}"></div></div>')
            continue
        bg = f'background:{col(bco)};' if sta == 'solid' else ''
        ta = ['left', 'center', 'right'][xc]
        op = 'opacity:.0;' if ghost else ''
        out.append(f'<div style="position:absolute;left:{x}px;top:{y}px;width:{w}px;height:{h}px;{bg}{op}color:{col(pco)};{fstyle(f)};'
                   f'display:flex;align-items:center;justify-content:{["flex-start","center","flex-end"][xc]};overflow:hidden;white-space:nowrap">{html.escape(txt)}</div>')
    return ''.join(out)

def doc(body):
    return f'<!doctype html><html><head><meta charset="utf-8"></head><body style="margin:0;background:{C["bg"]}"><div style="position:relative;width:480px;height:320px;overflow:hidden;background:{C["bg"]}">{body}</div></body></html>'

with sync_playwright() as p:
    br = p.chromium.launch()
    pg1 = br.new_page(viewport={'width': 480, 'height': 320}, device_scale_factor=1)
    pg2 = br.new_page(viewport={'width': 480, 'height': 320}, device_scale_factor=2)
    for i, name in enumerate(PAGES):
        st, co = P[name]
        pg1.set_content(doc(static_html(st))); pg1.wait_for_timeout(150)
        pg1.screenshot(path=f'{OUT}/arkaplan/{i}_{name}.png')
        pg2.set_content(doc(static_html(st) + comps_html(co))); pg2.wait_for_timeout(150)
        pg2.screenshot(path=f'{OUT}/onizleme/{i}_{name}.png')
    br.close()

print('ok: arkaplan + önizleme')
