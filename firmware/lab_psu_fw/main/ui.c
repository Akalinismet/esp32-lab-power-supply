/*
 * Ekran katmanı: ui_model_t -> Nextion, dokunma olayları -> ui_act_t.
 * Bileşensiz kurulum: alanlar ve dokunma bölgeleri lab_psu_nextion/spec.py'den üretilen nx_layout.h'de.
 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "pins.h"
#include "nextion.h"
#include "ui.h"

static const char *TAG = "ui";

/* ---- renkler (spec.py ile aynı) ---- */
#define K_BG   0x0B0F14
#define K_CARD 0x141A22
#define K_BOR  0x263040
#define K_MUT  0x8B98A8
#define K_INK  0xE6EDF3
#define K_DIMV 0x4A5565
#define K_OK   0x3DDC84
#define K_WARN 0xFF9F43
#define K_BAD  0xFF6B6B
static const uint32_t K_CH[4] = {0, 0xFFC53D, 0x4CC9F0, 0xC77DFF};
#define RGB(x) nx_rgb(x)

/* ---- kanal sınırları (kodda sabit; Koruma sayfasında kilitli gösterilir) ---- */
static const float VMIN[4] = {0, 1.25f, 1.25f, 24.0f};
static const float VMAX[4] = {0, 22.0f, 30.0f, 55.0f};
static const float IMAX[4] = {0, 20.0f, 3.0f, 3.0f};
static const float GV_FS[4] = {0, 25.0f, 30.0f, 60.0f};    // grafik tam skala
static const float GA_FS[4] = {0, 20.0f, 3.0f, 3.0f};
static const int   GRANGE_S[4] = {10, 60, 300, 1800};

static QueueHandle_t s_act, s_nxq;
static SemaphoreHandle_t s_lock;
static ui_model_t s_m;
static uint8_t s_kch = 1, s_gch = 2, s_grange = 1;
static float s_gacc;

typedef enum { KP_NONE = 0, KP_V, KP_I, KP_OVP, KP_DLY } kp_kind_t;
static kp_kind_t s_kp; static uint8_t s_kp_ch; static nx_page_t s_kp_ret;

static bool s_voice; static int64_t s_voice_t0; static nx_page_t s_voice_ret; static int s_voice_step;

static void act(ui_act_type_t t, uint8_t ch, float v) { ui_act_t a = {t, ch, v}; xQueueSend(s_act, &a, 0); }
static void go(nx_page_t p) { if (nx_current_page() != p) nx_page(p); }

/* ================= sayfa çizimleri ================= */
#define D  NX_DEF
static void draw_status(nx_page_t p, const ui_model_t *m)
{
    const int16_t *f = NXF_STATUS[p];
    nx_draw(f[0], "%.1fV %.2fA", m->vin, m->iin);
    nx_draw(f[1], "%.0fW", m->pout);
    nx_bar(f[2], (int)fminf(100, m->pout / 2.0f));
    nx_draw(f[3], "%.0f°/%.0f°", m->t_ntc1, m->t_ntc2);
    nx_drawc(f[4], m->estop ? K_BG : K_OK, m->estop ? K_BAD : K_BG, "%s", m->estop ? "ACİL STOP" : "E-STOP OK");
    static const char *mic[] = {"SES", "DİNLE", "KİLİT", "KAPALI"};
    static const uint32_t micb[] = {K_OK, K_WARN, K_BOR, K_BOR};
    nx_drawc(f[5], m->mic_state ? K_INK : K_BG, micb[m->mic_state & 3], "%s", mic[m->mic_state & 3]);
}

static void draw_main(const ui_model_t *m)
{
    for (int ch = 1; ch <= 3; ch++) {
        const ui_ch_t *c = &m->ch[ch - 1];
        bool off = !c->on;
        nx_drawc(NXF_MAIN_tOn_[ch], off ? K_MUT : K_BG, off ? K_BOR : K_OK, "%s", off ? "OFF" : "ON");
        nx_drawc(NXF_MAIN_tMd_[ch], off ? K_MUT : (c->mode == UM_CC ? K_WARN : K_OK), D, "%s", off ? "ÇIKIŞ KAPALI" : (c->mode == UM_CC ? "CC sınırda" : "CV"));
        nx_drawc(NXF_MAIN_tV_[ch], off ? K_DIMV : K_CH[ch], D, "%.2f V", off ? c->vset : c->v);
        nx_drawc(NXF_MAIN_tA_[ch], off ? K_DIMV : (c->mode == UM_CC ? K_WARN : K_INK), D, "%.3f A", c->a);
        nx_draw(NXF_MAIN_tW_[ch], "%.1f W", c->v * c->a);
        nx_draw(NXF_MAIN_tVs_[ch], "%.2f V", c->vset);
        nx_draw(NXF_MAIN_tIl_[ch], "%.2f A", c->ilim);
        if (ch == 3) nx_draw(NXF_MAIN_tRl_[ch], "Q11 %s · DAC %u", c->on ? "iletimde" : "kesimde", c->dac);
        else nx_draw(NXF_MAIN_tRl_[ch], "K%d %s · DAC %u", ch, c->on ? "kapalı" : "açık", c->dac);
        nx_drawc(NXF_MAIN_bOut_[ch], c->on ? K_INK : K_BG, c->on ? K_BOR : K_OK, "%s", c->on ? "ÇIKIŞI KAPAT" : "ÇIKIŞI AÇ");
    }
}

static void draw_kanal(const ui_model_t *m)
{
    const ui_ch_t *c = &m->ch[s_kch - 1];
    for (int k = 1; k <= 3; k++) nx_drawc(NXF_KANAL_tT_[k], k == s_kch ? K_BG : K_MUT, k == s_kch ? K_CH[k] : K_BG, "CH%d", k);
    nx_drawc(NXF_KANAL_tKon, c->on ? K_BG : K_MUT, c->on ? K_OK : K_BOR, "%s", c->on ? "ON" : "OFF");
    nx_drawc(NXF_KANAL_tKv, c->on ? K_CH[s_kch] : K_DIMV, D, "%.2f", c->on ? c->v : c->vset);
    nx_draw(NXF_KANAL_tKa, "%.3f A", c->a);
    nx_drawc(NXF_KANAL_tKmd, !c->on ? K_MUT : c->mode == UM_CC ? K_WARN : K_OK, D, "%s", c->on ? (c->mode == UM_CC ? "CC" : "CV") : "OFF");
    nx_draw(NXF_KANAL_tKw, "%.2f W · %.2f Wh", c->v * c->a, c->wh);
    nx_draw(NXF_KANAL_bM1, "-1"); nx_draw(NXF_KANAL_bM01, "-0.1"); nx_draw(NXF_KANAL_bP01, "+0.1"); nx_draw(NXF_KANAL_bP1, "+1");
    nx_draw(NXF_KANAL_tKvs, "%.2f V", c->vset);
    nx_draw(NXF_KANAL_tKil, "%.2f A", c->ilim);
    nx_draw(NXF_KANAL_tKr, "Aralık %.2f–%.0f V · maks. %.1f A", VMIN[s_kch], VMAX[s_kch], IMAX[s_kch]);
    for (int k = 1; k <= 3; k++) {
        bool ok = c->seq & (1 << (k - 1));
        nx_drawc(NXF_KANAL_tQ_[k], ok ? K_BG : K_MUT, ok ? K_OK : K_BOR, "%s", ok ? "OK" : "—");
    }
    nx_draw(NXF_KANAL_tQd_[1], "kod %u", c->dac);
    nx_draw(NXF_KANAL_tQd_[2], "%+.1f %%", c->seq_err_pct);
    nx_draw(NXF_KANAL_tQd_[3], "%s", c->on ? "kapalı" : "açık");
    nx_draw(NXF_KANAL_tK_[1], "%.2f V", c->vbus);
    nx_draw(NXF_KANAL_tK_[2], "%.1f mV", c->shunt_mv);
    if (s_kch == 1) { nx_draw(NXF_KANAL_tK_[3], "— (modül CC)"); nx_draw(NXF_KANAL_tK_[4], "—"); }
    else { nx_draw(NXF_KANAL_tK_[3], "%.2f V", c->ina139_v); nx_draw(NXF_KANAL_tK_[4], "%%%.0f", c->iset_pct); }
    nx_draw(NXF_KANAL_tK_[5], "4095");
    nx_draw(NXF_KANAL_tK_[6], "%.1f / %.2f", c->vtaban, c->k);
}

static void draw_grafik_labels(void)
{
    static const char *gn[5] = {"", "CH1", "CH2", "CH3", "HEPSİ"};
    static const char *rn[4] = {"10 sn", "60 sn", "5 dk", "30 dk"};
    for (int k = 1; k <= 4; k++) {
        nx_drawc(NXF_GRAFIK_tG_[k], k == s_gch ? K_BG : K_MUT, k == s_gch ? (k == 4 ? K_INK : K_CH[k]) : K_BG, "%s", gn[k]);
        nx_drawc(NXF_GRAFIK_tR_[k], k - 1 == s_grange ? K_BG : K_MUT, k - 1 == s_grange ? K_INK : K_BG, "%s", rn[k - 1]);
    }
    /* dalga formu kanal renkleri: tek kanal = V/A/sınır, HEPSİ = üç kanalın gerilimi */
    nx_cmd("s0.pco0=%u", RGB(s_gch == 4 ? K_CH[1] : K_CH[s_gch]));
    nx_cmd("s0.pco1=%u", RGB(s_gch == 4 ? K_CH[2] : K_INK));
    nx_cmd("s0.pco2=%u", RGB(s_gch == 4 ? K_CH[3] : K_WARN));
    float vfs = s_gch == 4 ? 55.0f : GV_FS[s_gch], afs = s_gch == 4 ? 0 : GA_FS[s_gch];
    for (int k = 0; k < 4; k++) {
        nx_drawc(NXF_GRAFIK_tY_[k + 1], s_gch == 4 ? K_INK : K_CH[s_gch], D, "%.0fV", vfs * (3 - k) / 3.0f);
        if (afs <= 0) nx_draw(NXF_GRAFIK_tY_[k + 5], " ");
        else if (afs < 5) nx_draw(NXF_GRAFIK_tY_[k + 5], "%.1fA", afs * (3 - k) / 3.0f);
        else nx_draw(NXF_GRAFIK_tY_[k + 5], "%.0fA", afs * (3 - k) / 3.0f);
    }
    int r = GRANGE_S[s_grange];
    if (r < 120) { nx_draw(NXF_GRAFIK_tX_[1], "-%d s", r); nx_draw(NXF_GRAFIK_tX_[2], "-%d s", r / 2); }
    else { nx_draw(NXF_GRAFIK_tX_[1], "-%d dk", r / 60); nx_draw(NXF_GRAFIK_tX_[2], "-%.1f dk", r / 120.0f); }
    nx_draw(NXF_GRAFIK_tX_[3], "şimdi");
}

static void draw_grafik(const ui_model_t *m)
{
    if (s_gch <= 3) {
        const ui_ch_t *c = &m->ch[s_gch - 1];
        nx_draw(NXF_GRAFIK_tSt_[1], "V %.2f", c->v);
        nx_draw(NXF_GRAFIK_tSt_[2], "A %.3f", c->a);
        nx_draw(NXF_GRAFIK_tSt_[3], "Sınır %.2f A", c->ilim);
        nx_draw(NXF_GRAFIK_tSt_[4], "%.2f Wh", c->wh);
        nx_draw(NXF_GRAFIK_tSt_[5], "%s", c->mode == UM_CC ? "CC" : "CV");
    } else {
        for (int k = 0; k < 3; k++) nx_draw(NXF_GRAFIK_tSt_[k + 1], "CH%d %.1fW", k + 1, m->ch[k].v * m->ch[k].a);
        nx_draw(NXF_GRAFIK_tSt_[4], "Top %.0fW", m->pout);
        nx_draw(NXF_GRAFIK_tSt_[5], "Giriş %.0fW", m->vin * m->iin);
    }
    nx_draw(NXF_GRAFIK_tEv_[1], "%s", m->ev1);
    nx_draw(NXF_GRAFIK_tEv_[2], "%s", m->ev2);
}

static void draw_koruma(const ui_model_t *m)
{
    for (int ch = 1; ch <= 3; ch++) {
        const ui_ch_t *c = &m->ch[ch - 1];
        nx_drawc(NXF_KORUMA_bOv_[ch], c->ovp_on ? K_BG : K_MUT, c->ovp_on ? K_OK : K_BOR, "%s", c->ovp_on ? "AÇIK" : "KAPALI");
        if (c->ovp_on) nx_drawc(NXF_KORUMA_tOv_[ch], K_INK, D, "%.2f V", c->ovp_v);
        else nx_drawc(NXF_KORUMA_tOv_[ch], K_DIMV, D, "—");
        nx_drawc(NXF_KORUMA_bCc_[ch], !c->ocp_trip ? K_BG : K_MUT, !c->ocp_trip ? K_CH[ch] : K_BOR, "SINIRLA");
        nx_drawc(NXF_KORUMA_bKs_[ch], c->ocp_trip ? K_BG : K_MUT, c->ocp_trip ? K_CH[ch] : K_BOR, "KES");
        nx_draw(NXF_KORUMA_tDl_[ch], "%u ms", c->ocp_delay_ms);
    }
    nx_draw(NXF_KORUMA_tE_[1], "%s", m->ev1);
    nx_draw(NXF_KORUMA_tE_[2], "%s", m->ev2);
}

static void draw_sistem(const ui_model_t *m)
{
    for (int k = 1; k <= 8; k++) nx_blank(NXF_SISTEM_tD_[k], (m->i2c_ok >> (k - 1)) & 1 ? K_OK : K_BAD);
    nx_draw(NXF_SISTEM_tS_[1], "%.1f °C", m->t_ntc1);
    nx_draw(NXF_SISTEM_tS_[2], "%.1f °C", m->t_ntc2);
    nx_draw(NXF_SISTEM_tS_[3], "%.1f °C %%%.0f", m->t_amb, m->hum);
    nx_draw(NXF_SISTEM_tS_[4], "%%%u", m->fan_pct);
    nx_draw(NXF_SISTEM_tS_[5], "%.1fV %.2fA", m->vin, m->iin);
    nx_draw(NXF_SISTEM_tS_[6], "%.0f / 200 W", m->pout);
    bool opt[4] = {0, m->voice_on, m->voice_beep, m->voice_nudge_free};
    for (int k = 1; k <= 3; k++) nx_drawc(NXF_SISTEM_bV_[k], opt[k] ? K_BG : K_MUT, opt[k] ? K_OK : K_BOR, "%s", opt[k] ? "AÇIK" : "KAPALI");
    nx_bar(NXF_SISTEM_jMic, m->mic_level);
    nx_draw(NXF_SISTEM_tFw, "FW 0.4.0 · esp-sr 2.6");
}

static void draw_estop(const ui_model_t *m)
{
    for (int ch = 1; ch <= 3; ch++) nx_draw(NXF_ESTOP_tEsv_[ch], "V-SET %.2f V korunur", m->ch[ch - 1].vset);
    nx_draw(NXF_ESTOP_tElog, "%s", m->ev1);
}

/* ================= tuş takımı ================= */
static char s_kbuf[12];
static void kp_show(void) { nx_drawc(NXF_KP_tKd, K_CH[s_kp_ch], D, "%s", s_kbuf); }

static void kp_draw_keys(void)
{
    static const struct { int f; const char *t; } keys[] = {
        {NXF_KP_b7, "7"}, {NXF_KP_b8, "8"}, {NXF_KP_b9, "9"}, {NXF_KP_bDel, "SİL"}, {NXF_KP_b4, "4"}, {NXF_KP_b5, "5"}, {NXF_KP_b6, "6"},
        {NXF_KP_bClr, "TEMİZLE"}, {NXF_KP_b1, "1"}, {NXF_KP_b2, "2"}, {NXF_KP_b3, "3"}, {NXF_KP_bEsc, "İPTAL"}, {NXF_KP_b0, "0"},
        {NXF_KP_bDot, "."}, {NXF_KP_b00, "00"}, {NXF_KP_bOk, "TAMAM"}};
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; i++) nx_draw(keys[i].f, "%s", keys[i].t);
}

static void kp_open(kp_kind_t kind, uint8_t ch)
{
    s_kp = kind; s_kp_ch = ch; s_kp_ret = nx_current_page();
    const ui_ch_t *c = &s_m.ch[ch - 1];
    go(NXP_KP);
    kp_draw_keys();
    switch (kind) {
    case KP_V:   nx_draw(NXF_KP_tKt, "CH%d · V-SET", ch); nx_draw(NXF_KP_tKr, "%.2f–%.0f V", VMIN[ch], VMAX[ch]); snprintf(s_kbuf, sizeof s_kbuf, "%.2f", c->vset); break;
    case KP_I:   nx_draw(NXF_KP_tKt, "CH%d · AKIM SINIRI", ch); nx_draw(NXF_KP_tKr, "0.05–%.1f A", IMAX[ch]); snprintf(s_kbuf, sizeof s_kbuf, "%.2f", c->ilim); break;
    case KP_OVP: nx_draw(NXF_KP_tKt, "CH%d · OVP EŞİĞİ", ch); nx_draw(NXF_KP_tKr, "%.1f–%.0f V", VMIN[ch] + 0.5f, VMAX[ch] + 1); snprintf(s_kbuf, sizeof s_kbuf, "%.2f", c->ovp_v); break;
    case KP_DLY: nx_draw(NXF_KP_tKt, "CH%d · KES GECİKMESİ", ch); nx_draw(NXF_KP_tKr, "10–5000 ms"); snprintf(s_kbuf, sizeof s_kbuf, "%u", c->ocp_delay_ms); break;
    default: break;
    }
    kp_show();
}

static void kp_ok(void)
{
    char *end; float v = strtof(s_kbuf, &end);
    uint8_t ch = s_kp_ch; bool ok = end != s_kbuf;
    if (ok) switch (s_kp) {
    case KP_V:   ok = v >= VMIN[ch] && v <= VMAX[ch]; if (ok) act(UA_SET_V, ch, v); break;
    case KP_I:   ok = v >= 0.05f && v <= IMAX[ch]; if (ok) act(UA_SET_I, ch, v); break;
    case KP_OVP: ok = v >= VMIN[ch] + 0.5f && v <= VMAX[ch] + 1; if (ok) act(UA_OVP_SET, ch, v); break;
    case KP_DLY: ok = v >= 10 && v <= 5000; if (ok) act(UA_OCP_DELAY, ch, v); break;
    default: ok = false; break;
    }
    if (!ok) { nx_drawc(NXF_KP_tKt, K_BAD, D, "ARALIK DIŞI — tekrar girin"); nx_drawc(NXF_KP_tKd, K_BAD, D, "%s", s_kbuf); return; }
    s_kp = KP_NONE;
    go(s_kp_ret);
}

static void kp_key(uint8_t key)
{
    size_t n = strlen(s_kbuf);
    if (key == 8) { if (n) s_kbuf[n - 1] = 0; }
    else if (key == 127) s_kbuf[0] = 0;
    else if (key == '0' + 100) { if (n + 2 < sizeof s_kbuf) strcat(s_kbuf, "00"); }
    else if (key == '.') { if (!strchr(s_kbuf, '.') && n + 1 < sizeof s_kbuf) strcat(s_kbuf, "."); }
    else if (key >= '0' && key <= '9' && n + 1 < sizeof s_kbuf) { s_kbuf[n] = (char)key; s_kbuf[n + 1] = 0; }
    kp_show();
}

/* ================= dokunma (sendxy) ================= */
static int s_down_zone = -1;

static int find_idx(const int16_t *arr, int n, int z) { for (int i = 1; i < n; i++) if (arr[i] == z) return i; return 0; }

static void on_release(nx_page_t page, int z)
{
    const nx_zone_t *zn = &NX_ZONES[z];
    if (zn->nav >= 0) { go((nx_page_t)zn->nav); return; }
    int i;
    switch (page) {
    case NXP_MAIN:
        if ((i = find_idx(NXZ_MAIN_tVs_, 4, z))) kp_open(KP_V, i);
        else if ((i = find_idx(NXZ_MAIN_tIl_, 4, z))) kp_open(KP_I, i);
        else if ((i = find_idx(NXZ_MAIN_bOut_, 4, z))) act(UA_OUT_TOGGLE, i, 0);
        break;
    case NXP_KANAL:
        if ((i = find_idx(NXZ_KANAL_tT_, 4, z))) s_kch = i;
        else if (z == NXZ_KANAL_bM1) act(UA_NUDGE, s_kch, -1.0f);
        else if (z == NXZ_KANAL_bM01) act(UA_NUDGE, s_kch, -0.1f);
        else if (z == NXZ_KANAL_bP01) act(UA_NUDGE, s_kch, +0.1f);
        else if (z == NXZ_KANAL_bP1) act(UA_NUDGE, s_kch, +1.0f);
        else if (z == NXZ_KANAL_tKvs) kp_open(KP_V, s_kch);
        else if (z == NXZ_KANAL_tKil) kp_open(KP_I, s_kch);
        break;
    case NXP_GRAFIK:
        if ((i = find_idx(NXZ_GRAFIK_tG_, 5, z))) { s_gch = i; nx_wave_clear(); s_gacc = 0; draw_grafik_labels(); }
        else if ((i = find_idx(NXZ_GRAFIK_tR_, 5, z))) { s_grange = i - 1; nx_wave_clear(); s_gacc = 0; draw_grafik_labels(); }
        break;
    case NXP_KORUMA:
        if ((i = find_idx(NXZ_KORUMA_bOv_, 4, z))) act(UA_OVP_TOGGLE, i, 0);
        else if ((i = find_idx(NXZ_KORUMA_tOv_, 4, z))) kp_open(KP_OVP, i);
        else if ((i = find_idx(NXZ_KORUMA_bCc_, 4, z))) act(UA_OCP_MODE, i, 0);
        else if ((i = find_idx(NXZ_KORUMA_bKs_, 4, z))) act(UA_OCP_MODE, i, 1);
        else if ((i = find_idx(NXZ_KORUMA_tDl_, 4, z))) kp_open(KP_DLY, i);
        break;
    case NXP_SISTEM:
        if (z == NXZ_SISTEM_bV1) act(UA_VOICE_OPT, 1, !s_m.voice_on);
        else if (z == NXZ_SISTEM_bV2) act(UA_VOICE_OPT, 2, !s_m.voice_beep);
        else if (z == NXZ_SISTEM_bV3) act(UA_VOICE_OPT, 3, !s_m.voice_nudge_free);
        break;
    case NXP_KP:
        if (z == NXZ_KP_bOk) kp_ok();
        else if (z == NXZ_KP_bEsc) { s_kp = KP_NONE; go(s_kp_ret); }
        else if (zn->key) kp_key(zn->key);
        break;
    case NXP_SES:
        if (z == NXZ_SES_bNo) act(UA_VOICE_ANSWER, 0, 0);
        else if (z == NXZ_SES_bYes && s_voice_step == 3) act(UA_VOICE_ANSWER, 0, 1);
        break;
    default: break;
    }
}

static void on_xy(nx_page_t page, uint16_t x, uint16_t y, bool press)
{
    if (press) {
        s_down_zone = nx_zone_at(page, x, y);
        if (s_down_zone >= 0) nx_pressed(NX_ZONES[s_down_zone].field, true);
        return;
    }
    int z = s_down_zone; s_down_zone = -1;
    if (z < 0) return;
    nx_pressed(NX_ZONES[z].field, false);
    if (nx_zone_at(page, x, y) != z) return;          // parmak bölgeden kaydıysa iptal
    on_release(page, z);
}

/* ================= sesli komut penceresi ================= */
static void ses_steps(int step)
{
    static const char *t[4] = {"", "1 Kanal", "2 Değer", "3 Onay"};
    s_voice_step = step;
    for (int k = 1; k <= 3; k++) nx_drawc(NXF_SES_tP_[k], k <= step ? K_BG : K_MUT, k < step ? K_OK : k == step ? K_WARN : K_BOR, "%s", t[k]);
    nx_draw(NXF_SES_bNo, "İPTAL");
    if (step == 3) nx_drawc(NXF_SES_bYes, K_BG, K_OK, "ONAYLA");
    else nx_blank(NXF_SES_bYes, K_CARD);
}

void ui_voice(const voice_evt_t *e)
{
    xSemaphoreTake(s_lock, portMAX_DELAY);
    const voice_req_t *r = &e->req;
    switch (e->type) {
    case VE_WAKE:
        if (!s_voice) s_voice_ret = nx_current_page();
        s_voice = true; s_voice_t0 = esp_timer_get_time();
        go(NXP_SES); ses_steps(1);
        nx_draw(NXF_SES_tH, "Dinliyorum…");
        nx_draw(NXF_SES_tL_[1], "Kanalı ve büyüklüğü söyleyin:");
        nx_drawc(NXF_SES_tL_[2], K_CH[2], D, "\"channel two voltage\"");
        nx_draw(NXF_SES_tL_[3], "\"channel one current\" · \"all outputs off\"");
        nx_draw(NXF_SES_tL_[4], "\"cancel\" her adımda geçerli");
        break;
    case VE_SELECT: {
        s_voice_t0 = esp_timer_get_time(); ses_steps(2);
        uint8_t ch = r->ch; bool volt = r->action == VC_SET_V;
        nx_draw(NXF_SES_tH, "CH%d %s — değeri söyleyin", ch, volt ? "GERİLİM" : "AKIM");
        if (volt && ch == 3) nx_draw(NXF_SES_tL_[1], "Aralık 24–55 V · 0.5 V adım (ince ayar: up/down a little)");
        else if (volt) nx_draw(NXF_SES_tL_[1], "Aralık 1.5–%.0f V · <10 V 0.1, ≥10 V 0.5 adım", VMAX[ch]);
        else nx_draw(NXF_SES_tL_[1], "Aralık %s–%.1f A · %s adım", ch == 1 ? "0.5" : "0.1", IMAX[ch], ch == 1 ? "0.5 A" : "0.1 A");
        nx_drawc(NXF_SES_tL_[2], K_CH[ch], D, "%s", volt ? "\"twelve point five\"" : "\"one point five\"");
        nx_draw(NXF_SES_tL_[3], "Şu an: %.2f %s", volt ? s_m.ch[ch - 1].vset : s_m.ch[ch - 1].ilim, volt ? "V" : "A");
        nx_draw(NXF_SES_tL_[4], "\"cancel\" · \"all outputs off\"");
        break;
    }
    case VE_PROPOSE: {
        s_voice_t0 = esp_timer_get_time(); ses_steps(3);
        uint8_t ch = r->ch; const ui_ch_t *c = &s_m.ch[ch - 1];
        nx_draw(NXF_SES_tH, "Onaylıyor musunuz?");
        nx_draw(NXF_SES_tL_[1], "Tanıma olasılığı p = %.2f", e->prob);
        if (r->action == VC_SET_V) nx_drawc(NXF_SES_tL_[2], K_CH[ch], D, "CH%d %.2f → %.2f V", ch, c->vset, r->value);
        else if (r->action == VC_SET_I) nx_drawc(NXF_SES_tL_[2], K_CH[ch], D, "CH%d sınır %.2f → %.2f A", ch, c->ilim, r->value);
        else nx_drawc(NXF_SES_tL_[2], K_CH[ch], D, "CH%d %.2f → %.2f V", ch, c->vset, c->vset + r->value);
        nx_draw(NXF_SES_tL_[3], "Sıra: DAC → INA226 doğrula → röle");
        nx_draw(NXF_SES_tL_[4], "\"confirm\" / \"cancel\" ya da ONAYLA");
        break;
    }
    case VE_EXECUTE: case VE_CANCELLED: case VE_TIMEOUT:
        if (s_voice) { s_voice = false; go(s_m.estop ? NXP_ESTOP : s_voice_ret); }
        break;
    }
    xSemaphoreGive(s_lock);
}

/* ================= grafik ================= */
static uint8_t clampw(float v) { int i = (int)lroundf(v); return (uint8_t)(i < 0 ? 0 : i > NX_WAVE_H - 1 ? NX_WAVE_H - 1 : i); }

void ui_graph_push(int ch, float v, float a)
{
    if (nx_current_page() != NXP_GRAFIK) return;
    if ((s_gch <= 3 && ch != s_gch) || (s_gch == 4 && ch != 1)) return;   // HEPSİ: kanal 1 çağrısında üçü birden
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_gacc += (float)NX_WAVE_W / (GRANGE_S[s_grange] * 10.0f);         // 10 Hz örnek -> piksel
    while (s_gacc >= 1.0f) {
        s_gacc -= 1.0f;
        if (s_gch <= 3) {
            nx_wave_add(0, clampw(v / GV_FS[ch] * (NX_WAVE_H - 1)));
            nx_wave_add(1, clampw(a / GA_FS[ch] * (NX_WAVE_H - 1)));
            nx_wave_add(2, clampw(s_m.ch[ch - 1].ilim / GA_FS[ch] * (NX_WAVE_H - 1)));
        } else {
            for (int k = 0; k < 3; k++) nx_wave_add(k, clampw(s_m.ch[k].v / 35.0f * (NX_WAVE_H - 1)));
        }
    }
    xSemaphoreGive(s_lock);
}

/* ================= görev ================= */
void ui_set_model(const ui_model_t *m)
{
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_m = *m;
    xSemaphoreGive(s_lock);
}

static void ui_task(void *arg)
{
    nx_evt_t e;
    nx_page_t last = NXP_COUNT;
    bool last_estop = false;
    while (1) {
        while (xQueueReceive(s_nxq, &e, pdMS_TO_TICKS(250)) == pdTRUE) {
            xSemaphoreTake(s_lock, portMAX_DELAY);
            if (e.type == NXE_XY) on_xy(nx_current_page(), e.x, e.y, e.press);
            else if (e.type == NXE_PAGE) { nx_cache_reset(); last = NXP_COUNT; }
            else if (e.type == NXE_READY) { nx_cmd("sendxy=1"); nx_page(nx_current_page()); last = NXP_COUNT; }
            xSemaphoreGive(s_lock);
        }
        xSemaphoreTake(s_lock, portMAX_DELAY);
        ui_model_t m = s_m;
        if (m.estop && !last_estop) { s_voice = false; s_kp = KP_NONE; go(NXP_ESTOP); }
        if (!m.estop && last_estop) go(NXP_MAIN);
        last_estop = m.estop;

        nx_page_t p = nx_current_page();
        if (p != last) {                         /* yeni sayfa: sabit yazıları bir kez çiz */
            if (p == NXP_GRAFIK) { nx_wave_clear(); s_gacc = 0; draw_grafik_labels(); }
            if (p == NXP_KP) { kp_draw_keys(); kp_show(); }
            last = p;
        }
        if (p <= NXP_SISTEM) draw_status(p, &m);
        switch (p) {
        case NXP_MAIN: draw_main(&m); break;
        case NXP_KANAL: draw_kanal(&m); break;
        case NXP_GRAFIK: draw_grafik(&m); break;
        case NXP_KORUMA: draw_koruma(&m); break;
        case NXP_SISTEM: draw_sistem(&m); break;
        case NXP_SES: {
            int el = (int)((esp_timer_get_time() - s_voice_t0) / 1000);
            nx_bar(NXF_SES_jT, el >= 6000 ? 0 : 100 - el * 100 / 6000);
            break;
        }
        case NXP_ESTOP: draw_estop(&m); break;
        default: break;
        }
        xSemaphoreGive(s_lock);
    }
}

QueueHandle_t ui_init(void)
{
    s_lock = xSemaphoreCreateMutex();
    s_act = xQueueCreate(16, sizeof(ui_act_t));
    ESP_ERROR_CHECK(nx_init(1, PIN_NX_TX, PIN_NX_RX, 115200, &s_nxq));
    nx_page(NXP_MAIN);
    xTaskCreatePinnedToCore(ui_task, "ui", 6144, NULL, 4, NULL, 0);
    ESP_LOGI(TAG, "Nextion arayüzü hazır");
    return s_act;
}
