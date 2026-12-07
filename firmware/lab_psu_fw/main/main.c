/*
 * Lab PSU — uygulama iskeleti: sesli komut + Nextion arayüzü.
 * DEMO_MODEL=1: güç donanımı olmadan ekranı ve sesli komutu denemek için
 * benzetilmiş kanal değerleri üretilir. Gerçek DAC / INA226 / röle sürücüleri
 * geldiğinde psu_* fonksiyonları doldurulur ve DEMO_MODEL 0 yapılır.
 *
 * Değişmeyen güvenlik kuralları:
 *   - Ayarlar onaylı; kapatma onaysız; çıkışı sesle açma yok.
 *   - Röle sırası: DAC ayarla → INA226 ile doğrula (±%5) → röleyi çek
 *     (CH3'te röle yerine Q11 MOSFET çıkış anahtarı, aynı RLY3 pini).
 *   - Acil stop basılıyken ayar kilitli.
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pins.h"
#include "voice.h"
#include "ui.h"

#define DEMO_MODEL 1

static const char *TAG = "app";

static const float V_MIN[4] = {0, 1.25f, 1.25f, 24.0f};
static const float V_MAX[4] = {0, 22.0f, 30.0f, 55.0f};
static const float I_MAX[4] = {0, 20.0f, 3.0f, 3.0f};
static const float R_LOAD[4] = {0, 1.75f, 2.9f, 35.0f};    // demo: kanal başına sabit yük (Ω)

static ui_model_t M;

static void beep(int ms, int n)
{
    if (!M.voice_beep) return;
    for (int i = 0; i < n; i++) {
        gpio_set_level(PIN_BUZZER, 1); vTaskDelay(pdMS_TO_TICKS(ms));
        gpio_set_level(PIN_BUZZER, 0); vTaskDelay(pdMS_TO_TICKS(ms));
    }
}

static void log_event(const char *fmt, ...)
{
    char s[32];
    va_list ap; va_start(ap, fmt); vsnprintf(s, sizeof s, fmt, ap); va_end(ap);
    strlcpy(M.ev2, M.ev1, sizeof M.ev2);
    int64_t t = esp_timer_get_time() / 1000000;
    snprintf(M.ev1, sizeof M.ev1, "%02d:%02d %s", (int)(t / 60 % 60), (int)(t % 60), s);
}

/* ---------------- PSU arayüzü (yer tutucu) ---------------- */
static void psu_set_voltage(int ch, float v)
{
    if (v < V_MIN[ch] || v > V_MAX[ch]) { ESP_LOGE(TAG, "CH%d %.2f V aralık dışı", ch, v); beep(400, 1); return; }
    ui_ch_t *c = &M.ch[ch - 1];
    c->vset = v;
    /* gerçek: dac_write(ch, code) → bekle → ina226 oku → |hata| < %5 ise devam */
    c->dac = (uint16_t)fmaxf(0, fminf(4095, (c->vtaban + 1.235f * c->k - v) / (c->k * 3.3f / 4096.0f)));
    c->seq = 0b011 | (c->on ? 0b100 : 0);
    c->seq_err_pct = -0.2f;
    ESP_LOGI(TAG, "CH%d -> %.2f V (DAC %u)", ch, v, c->dac);
}
static void psu_set_current(int ch, float a)
{
    if (a <= 0 || a > I_MAX[ch]) { ESP_LOGE(TAG, "CH%d %.2f A aralık dışı", ch, a); beep(400, 1); return; }
    M.ch[ch - 1].ilim = a;
    ESP_LOGI(TAG, "CH%d akım sınırı -> %.2f A", ch, a);
}
static void psu_output(int ch, bool on)
{
    ui_ch_t *c = &M.ch[ch - 1];
    if (on && M.estop) { beep(400, 1); return; }
    c->on = on;
    c->seq = on ? 0b111 : (c->seq & 0b011);
    ESP_LOGW(TAG, "CH%d çıkış %s", ch, on ? "AÇIK (röle çekildi)" : "KAPALI");
}

static void execute(const voice_req_t *r)
{
    switch (r->action) {
    case VC_SET_V:  psu_set_voltage(r->ch, r->value); break;
    case VC_SET_I:  psu_set_current(r->ch, r->value); break;
    case VC_NUDGE:  psu_set_voltage(r->ch, M.ch[r->ch - 1].vset + r->value); break;
    case VC_OFF:    psu_output(r->ch, false); break;
    case VC_ALL_OFF: for (int ch = 1; ch <= 3; ch++) psu_output(ch, false); break;
    default: break;   // ekran sayfası komutları: arayüz kendisi gösterir
    }
}

/* ---------------- demo ölçüm benzetimi ---------------- */
static void simulate(float dt)
{
    float pout = 0;
    for (int k = 1; k <= 3; k++) {
        ui_ch_t *c = &M.ch[k - 1];
        if (!c->on) { c->v = 0; c->a = 0; c->mode = UM_OFF; continue; }
        float i = c->vset / R_LOAD[k];
        if (i > c->ilim) { c->mode = UM_CC; c->a = c->ilim; c->v = c->ilim * R_LOAD[k]; }
        else { c->mode = UM_CV; c->a = i; c->v = c->vset; }
        if (c->ovp_on && c->v > c->ovp_v) { psu_output(k, false); log_event("CH%d OVP %.2f V", k, c->v); }
        c->wh += c->v * c->a * dt / 3600.0f;
        c->vbus = c->v + c->a * 0.02f; c->shunt_mv = c->a * (k == 1 ? 1.67f : 20.0f);
        c->ina139_v = c->a * (k == 2 ? 0.94f : 2.0f); c->iset_pct = c->ilim / I_MAX[k] * 100.0f;
        pout += c->v * c->a;
        ui_graph_push(k, c->v, c->a);
    }
    M.pout = pout; M.vin = 24.1f; M.iin = (pout / 0.8f + 3.0f) / 24.1f;
    M.t_ntc1 = 30 + M.ch[0].a * 2.5f; M.t_ntc2 = 32 + pout / 20; M.t_amb = 28 + pout / 40; M.hum = 38;
    M.fan_pct = (uint8_t)fminf(100, fmaxf(20, (M.t_ntc1 - 35) * 4));
}

static void model_defaults(void)
{
    const float vt[3] = {14.1f, 19.2f, 31.5f}, kk[3] = {6.27f, 8.39f, 9.39f}, vs[3] = {12.0f, 5.0f, 36.0f}, il[3] = {10.0f, 1.5f, 1.5f};
    for (int k = 0; k < 3; k++) {
        ui_ch_t *c = &M.ch[k];
        c->vtaban = vt[k]; c->k = kk[k]; c->ilim = il[k]; c->ovp_v = vs[k] + 1.0f; c->ocp_delay_ms = 100;
        psu_set_voltage(k + 1, vs[k]);
    }
    M.ch[0].ovp_on = true; M.ch[1].ocp_trip = true; M.ch[1].ocp_delay_ms = 50;
    M.voice_on = M.voice_beep = M.voice_nudge_free = true;
    M.i2c_ok = 0xFF;
    psu_output(1, true); psu_output(2, true);
}

void app_main(void)
{
    gpio_config_t out = { .pin_bit_mask = 1ULL << PIN_BUZZER, .mode = GPIO_MODE_OUTPUT };
    gpio_config(&out);
    gpio_config_t in = { .pin_bit_mask = 1ULL << PIN_ESTOP_SNS, .mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_ENABLE };
    gpio_config(&in);

    model_defaults();
    QueueHandle_t uq = ui_init();
    QueueHandle_t vq = voice_init();
    ESP_LOGI(TAG, "Hazır: \"Hi ESP\" → \"channel two voltage\" → \"twelve point five\" → \"confirm\"");

    voice_evt_t ve; ui_act_t ua;
    int64_t last = esp_timer_get_time();
    while (1) {
        /* acil stop (donanım röleleri zaten bırakır; yazılım durumu izler) */
        bool es = gpio_get_level(PIN_ESTOP_SNS);
        if (es && !M.estop) { for (int k = 1; k <= 3; k++) psu_output(k, false); log_event("ACİL STOP"); }
        M.estop = es;
        voice_set_locked(es);
        M.mic_state = !M.voice_on ? 3 : es ? 2 : M.mic_state == 1 ? 1 : 0;

        if (xQueueReceive(vq, &ve, 0) == pdTRUE) {
            M.mic_state = (ve.type == VE_WAKE || ve.type == VE_SELECT || ve.type == VE_PROPOSE) ? 1 : 0;
            if (ve.type == VE_EXECUTE) { execute(&ve.req); beep(120, 1); }
            else if (ve.type == VE_WAKE || ve.type == VE_SELECT) beep(40, 1);
            else if (ve.type == VE_PROPOSE) beep(40, 2);
            else if (ve.type == VE_CANCELLED) beep(250, 1);
            ui_voice(&ve);
        }
        while (xQueueReceive(uq, &ua, 0) == pdTRUE) {
            ui_ch_t *c = ua.ch ? &M.ch[ua.ch - 1] : NULL;
            switch (ua.type) {
            case UA_OUT_TOGGLE: psu_output(ua.ch, !c->on); break;
            case UA_SET_V:      if (!M.estop) psu_set_voltage(ua.ch, ua.value); break;
            case UA_SET_I:      if (!M.estop) psu_set_current(ua.ch, ua.value); break;
            case UA_NUDGE:      if (!M.estop) psu_set_voltage(ua.ch, c->vset + ua.value); break;
            case UA_OVP_TOGGLE: c->ovp_on = !c->ovp_on; break;
            case UA_OVP_SET:    c->ovp_v = ua.value; c->ovp_on = true; break;
            case UA_OCP_MODE:   c->ocp_trip = ua.value > 0.5f; break;
            case UA_OCP_DELAY:  c->ocp_delay_ms = (uint16_t)ua.value; break;
            case UA_VOICE_OPT:
                if (ua.ch == 1) M.voice_on = ua.value > 0.5f;
                else if (ua.ch == 2) M.voice_beep = ua.value > 0.5f;
                else M.voice_nudge_free = ua.value > 0.5f;
                break;
            case UA_VOICE_ANSWER: voice_external_confirm(ua.value > 0.5f); break;
            }
        }

        int64_t now = esp_timer_get_time();
        if (now - last >= 100000) {          // 10 Hz
#if DEMO_MODEL
            simulate((now - last) / 1e6f);
#endif
            last = now;
            ui_set_model(&M);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
