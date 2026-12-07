/*
 * Sesli komut: INMP441 (I2S) -> AFE (NS + VAD) -> WakeNet "Hi ESP" -> MultiNet7 (English)
 * esp-sr 2.x API. MultiNet en fazla ~200 komut tanıdığı için virgüllü değerlerde
 * aktif komut listesi çalışırken değiştirilir:
 *   BEKLE --"Hi ESP"--> ANA liste --"channel two voltage"--> DEĞER listesi (CH2 V)
 *         --"twelve point five"--> ANA liste + ONAY --"confirm"--> uygula
 *   OFF / ALL_OFF her durumda ONAYSIZ uygulanır. ±0.1 V nudge onaysız, ±1 V onaylı.
 */
#include <string.h>
#include <stdatomic.h>
#include "esp_log.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"

#include "esp_afe_sr_models.h"
#include "esp_afe_config.h"
#include "esp_mn_iface.h"
#include "esp_mn_models.h"
#include "esp_mn_speech_commands.h"
#include "esp_wn_iface.h"
#include "esp_wn_models.h"
#include "model_path.h"

#include "pins.h"
#include "voice.h"

static const char *TAG = "voice";

#define SAMPLE_RATE        16000
#define MN_TIMEOUT_MS      6000    // her dinleme adımı için süre (ANA / DEĞER / ONAY)
#define MIC_SHIFT          14      // INMP441 24 bit (32 bit slot) -> 16 bit; ses düşükse 13, kırpıyorsa 15

static i2s_chan_handle_t s_rx;
static const esp_afe_sr_iface_t *s_afe;
static esp_afe_sr_data_t *s_afe_data;
static esp_mn_iface_t *s_mn;
static model_iface_data_t *s_mn_data;
static QueueHandle_t s_q;

static atomic_int s_ext_confirm = 0;   // 0 yok, 1 onay, -1 iptal
static atomic_bool s_locked = false;
static const voice_val_list_t *s_vlist;  // NULL = ANA liste yüklü

typedef enum { ST_WAIT_WAKE, ST_LISTEN, ST_VALUE, ST_CONFIRM } vstate_t;

/* ---------------- I2S ---------------- */
static esp_err_t mic_init(void)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    ESP_RETURN_ON_ERROR(i2s_new_channel(&chan_cfg, NULL, &s_rx), TAG, "i2s kanal");
    i2s_std_config_t cfg = {
        .clk_cfg  = I2S_STD_CLK_DEFAULT_CONFIG(SAMPLE_RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = PIN_MIC_BCLK,
            .ws   = PIN_MIC_WS,
            .dout = I2S_GPIO_UNUSED,
            .din  = PIN_MIC_SD,
            .invert_flags = { .mclk_inv = false, .bclk_inv = false, .ws_inv = false },
        },
    };
    cfg.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT;   // L/R = GND -> sol kanal
    ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(s_rx, &cfg), TAG, "i2s std");
    return i2s_channel_enable(s_rx);
}

/* ---------------- tasks ---------------- */
static void feed_task(void *arg)
{
    const int chunk = s_afe->get_feed_chunksize(s_afe_data);
    const int nch = s_afe->get_feed_channel_num(s_afe_data);   // tek mikrofon: 1
    int32_t *raw = heap_caps_malloc(chunk * sizeof(int32_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
    int16_t *pcm = heap_caps_malloc(chunk * nch * sizeof(int16_t), MALLOC_CAP_INTERNAL);
    assert(raw && pcm && nch == 1);
    size_t got;
    while (1) {
        if (i2s_channel_read(s_rx, raw, chunk * sizeof(int32_t), &got, portMAX_DELAY) != ESP_OK) continue;
        for (int i = 0; i < chunk; i++) {
            int32_t s = raw[i] >> MIC_SHIFT;
            pcm[i] = s > INT16_MAX ? INT16_MAX : (s < INT16_MIN ? INT16_MIN : (int16_t)s);
        }
        s_afe->feed(s_afe_data, pcm);
    }
}

static void post(voice_evt_type_t t, uint8_t action, uint8_t ch, float v, float p)
{
    voice_evt_t e = { .type = t, .req = { .action = action, .ch = ch, .value = v }, .prob = p };
    xQueueSend(s_q, &e, 0);
}
static void post_req(voice_evt_type_t t, const voice_req_t *r, float p) { post(t, r->action, r->ch, r->value, p); }

/* ---- komut listeleri ---- */
static void load_main(void)
{
    esp_mn_commands_clear();
    for (size_t i = 0; i < VOICE_MAIN_N; i++) esp_mn_commands_add(VOICE_MAIN[i].id, VOICE_MAIN[i].phrase);
    esp_mn_error_t *err = esp_mn_commands_update();
    if (err && err->num) for (int i = 0; i < err->num; i++) ESP_LOGW(TAG, "eklenemedi: %s", err->phrases[i]->string);
    s_vlist = NULL;
    s_mn->clean(s_mn_data);
}

static void load_values(const voice_val_list_t *l)
{
    esp_mn_commands_clear();
    for (uint16_t i = 0; i < l->n; i++) esp_mn_commands_add(VOICE_VALUE_ID_BASE + i, l->items[i].phrase);
    for (size_t i = 0; i < VOICE_SAFETY_N; i++) {               // "cancel", "all outputs off" her zaman açık
        const voice_cmd_t *c = voice_main_find(VOICE_SAFETY_IDS[i]);
        if (c) esp_mn_commands_add(c->id, c->phrase);
    }
    esp_mn_error_t *err = esp_mn_commands_update();
    if (err && err->num) for (int i = 0; i < err->num; i++) ESP_LOGW(TAG, "eklenemedi: %s", err->phrases[i]->string);
    s_vlist = l;
    s_mn->clean(s_mn_data);
}

static void back_to_wake(vstate_t *st)
{
    if (s_vlist) load_main();
    s_mn->clean(s_mn_data);
    s_afe->enable_wakenet(s_afe_data);
    *st = ST_WAIT_WAKE;
}

static void detect_task(void *arg)
{
    vstate_t st = ST_WAIT_WAKE;
    voice_req_t pending = {0};
    bool has_pending = false;

    while (1) {
        afe_fetch_result_t *res = s_afe->fetch(s_afe_data);
        if (!res || res->ret_value == ESP_FAIL) continue;

        if (st == ST_WAIT_WAKE) {
            if (res->wakeup_state == WAKENET_DETECTED) {
                s_afe->disable_wakenet(s_afe_data);
                s_mn->clean(s_mn_data);
                st = ST_LISTEN;
                post(VE_WAKE, 0, 0, 0, 0);
            }
            continue;
        }

        /* ekran / enkoder onayı */
        int ext = atomic_exchange(&s_ext_confirm, 0);
        if (ext && st == ST_CONFIRM && has_pending) {
            if (ext > 0 && !atomic_load(&s_locked)) post_req(VE_EXECUTE, &pending, 1.0f);
            else post_req(VE_CANCELLED, &pending, 0);
            has_pending = false; back_to_wake(&st); continue;
        }
        if (ext < 0 && st == ST_VALUE) { post(VE_CANCELLED, 0, 0, 0, 0); back_to_wake(&st); continue; }

        esp_mn_state_t ms = s_mn->detect(s_mn_data, res->data);
        if (ms == ESP_MN_STATE_DETECTING) continue;

        if (ms == ESP_MN_STATE_TIMEOUT) {
            if (st == ST_CONFIRM && has_pending) post_req(VE_CANCELLED, &pending, 0);
            else if (st == ST_VALUE) post(VE_CANCELLED, 0, 0, 0, 0);
            else post(VE_TIMEOUT, 0, 0, 0, 0);
            has_pending = false; back_to_wake(&st); continue;
        }

        /* ESP_MN_STATE_DETECTED */
        esp_mn_results_t *r = s_mn->get_results(s_mn_data);
        int id = r->command_id[0];
        float p = r->prob[0];
        bool locked = atomic_load(&s_locked);

        /* ---- değer listesinden bir sayı ---- */
        if (st == ST_VALUE && id >= VOICE_VALUE_ID_BASE && s_vlist && id - VOICE_VALUE_ID_BASE < s_vlist->n) {
            const voice_val_t *v = &s_vlist->items[id - VOICE_VALUE_ID_BASE];
            ESP_LOGI(TAG, "değer: \"%s\" = %.1f (p=%.2f)", v->phrase, v->v, p);
            pending.action = (s_vlist->qty == VQ_VOLT) ? VC_SET_V : VC_SET_I;
            pending.ch = s_vlist->ch;
            pending.value = v->v;
            load_main();
            if (locked) { post_req(VE_CANCELLED, &pending, p); back_to_wake(&st); continue; }
            has_pending = true; st = ST_CONFIRM;
            post_req(VE_PROPOSE, &pending, p);
            continue;
        }

        const voice_cmd_t *c = voice_main_find(id);
        ESP_LOGI(TAG, "duyulan: id=%d p=%.2f \"%s\"", id, p, c ? c->phrase : "?");
        if (!c) { s_mn->clean(s_mn_data); continue; }

        switch (c->action) {
        case VC_OFF:
        case VC_ALL_OFF:                                    // güvenli yön: her durumda, onaysız
            post(VE_EXECUTE, c->action, c->ch, 0, p);
            has_pending = false; back_to_wake(&st);
            break;
        case VC_CANCEL:
            if (has_pending) post_req(VE_CANCELLED, &pending, p); else post(VE_CANCELLED, 0, 0, 0, p);
            has_pending = false; back_to_wake(&st);
            break;
        case VC_CONFIRM:
            if (st == ST_CONFIRM && has_pending) {
                if (!locked) post_req(VE_EXECUTE, &pending, p); else post_req(VE_CANCELLED, &pending, p);
                has_pending = false; back_to_wake(&st);
            } else s_mn->clean(s_mn_data);
            break;
        case VC_SELECT_V:
        case VC_SELECT_I: {                                  // ANA ya da ONAY durumunda (fikir değiştirme)
            if (locked) { post(VE_CANCELLED, 0, c->ch, 0, p); has_pending = false; back_to_wake(&st); break; }
            const voice_val_list_t *l = voice_value_list(c->ch, c->action == VC_SELECT_V ? VQ_VOLT : VQ_AMP);
            if (!l) { s_mn->clean(s_mn_data); break; }
            has_pending = false;
            load_values(l);
            st = ST_VALUE;
            post(VE_SELECT, c->action == VC_SELECT_V ? VC_SET_V : VC_SET_I, c->ch, 0, p);
            break;
        }
        case VC_NUDGE:
            if (locked) { post(VE_CANCELLED, VC_NUDGE, c->ch, c->value, p); has_pending = false; back_to_wake(&st); break; }
            pending = (voice_req_t){ .action = VC_NUDGE, .ch = c->ch, .value = c->value };
            if (c->value > -0.5f && c->value < 0.5f) {       // ±0.1 V: küçük adım, onaysız
                post_req(VE_EXECUTE, &pending, p); has_pending = false; back_to_wake(&st);
            } else {                                         // ±1 V: onaylı
                has_pending = true; st = ST_CONFIRM; s_mn->clean(s_mn_data);
                post_req(VE_PROPOSE, &pending, p);
            }
            break;
        case VC_SHOW_STATUS: case VC_SHOW_GRAPH: case VC_SHOW_MAIN:
            if (st == ST_LISTEN) { post(VE_EXECUTE, c->action, 0, 0, p); back_to_wake(&st); }
            else s_mn->clean(s_mn_data);
            break;
        default:
            s_mn->clean(s_mn_data);
            break;
        }
    }
}

/* ---------------- public ---------------- */
QueueHandle_t voice_init(void)
{
    s_q = xQueueCreate(8, sizeof(voice_evt_t));
    ESP_ERROR_CHECK(mic_init());

    srmodel_list_t *models = esp_srmodel_init("model");          // partitions.csv: "model"
    assert(models);

    afe_config_t *cfg = afe_config_init("M", models, AFE_TYPE_SR, AFE_MODE_LOW_COST);
    cfg->aec_init = false;                                       // hoparlör yok
    cfg->wakenet_model_name = esp_srmodel_filter(models, ESP_WN_PREFIX, "hiesp");
    cfg->memory_alloc_mode = AFE_MEMORY_ALLOC_MORE_PSRAM;
    cfg->afe_perferred_core = 0;
    s_afe = esp_afe_handle_from_config(cfg);
    s_afe_data = s_afe->create_from_config(cfg);
    afe_config_free(cfg);
    s_afe->print_pipeline(s_afe_data);

    char *mn_name = esp_srmodel_filter(models, ESP_MN_PREFIX, ESP_MN_ENGLISH);
    ESP_LOGI(TAG, "MultiNet modeli: %s", mn_name ? mn_name : "YOK");
    assert(mn_name);
    s_mn = esp_mn_handle_from_name(mn_name);
    s_mn_data = s_mn->create(mn_name, MN_TIMEOUT_MS);

    int afe_chunk = s_afe->get_fetch_chunksize(s_afe_data);
    int mn_chunk = s_mn->get_samp_chunksize(s_mn_data);
    ESP_LOGI(TAG, "chunk: afe=%d mn=%d", afe_chunk, mn_chunk);
    assert(afe_chunk == mn_chunk);

    ESP_ERROR_CHECK(esp_mn_commands_alloc(s_mn, s_mn_data));
    load_main();
    s_mn->print_active_speech_commands(s_mn_data);
    ESP_LOGI(TAG, "ANA liste %u komut, %u değer listesi", (unsigned)VOICE_MAIN_N, (unsigned)VOICE_VALUE_LISTS_N);

    xTaskCreatePinnedToCore(feed_task, "v_feed", 4 * 1024, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(detect_task, "v_detect", 6 * 1024, NULL, 5, NULL, 1);
    return s_q;
}

void voice_external_confirm(bool accept) { atomic_store(&s_ext_confirm, accept ? 1 : -1); }
void voice_set_locked(bool locked) { atomic_store(&s_locked, locked); }
