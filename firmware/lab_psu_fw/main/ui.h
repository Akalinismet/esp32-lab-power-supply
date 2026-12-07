#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "voice.h"

/* Ekrandaki tüm değerlerin kaynağı: uygulama bunu doldurup ui_set_model() ile verir. */
typedef enum { UM_CV = 0, UM_CC, UM_OFF } ui_mode_t;

typedef struct {
    float v, a, vset, ilim, wh;
    ui_mode_t mode;
    bool on;                 // çıkış rölesi kapalı (jakta gerilim var)
    uint16_t dac;
    float vbus, shunt_mv, ina139_v, iset_pct, vtaban, k;   // Kanal sayfası
    uint8_t seq;             // son ayar sırası: bit0 DAC, bit1 INA226 doğrulandı, bit2 röle
    float seq_err_pct;
    bool ovp_on; float ovp_v;
    bool ocp_trip; uint16_t ocp_delay_ms;
} ui_ch_t;

typedef struct {
    ui_ch_t ch[3];
    float vin, iin, pout;
    float t_ntc1, t_ntc2, t_amb, hum;
    uint8_t fan_pct;
    bool estop;
    uint8_t mic_state;       // 0 hazır, 1 dinliyor, 2 kilitli, 3 kapalı
    uint8_t mic_level;       // 0..100
    bool voice_on, voice_beep, voice_nudge_free;
    uint8_t i2c_ok;          // bit sırası: 0x40,0x41,0x44,0x45,0x60,0x61,0x38,I2C1 0x60
    char clock[6];
    char ev1[40], ev2[40];   // Koruma sayfası son olaylar
} ui_model_t;

/* Ekrandan uygulamaya giden istekler */
typedef enum {
    UA_OUT_TOGGLE = 0, UA_SET_V, UA_SET_I, UA_NUDGE,
    UA_OVP_TOGGLE, UA_OVP_SET, UA_OCP_MODE, UA_OCP_DELAY,
    UA_VOICE_OPT, UA_VOICE_ANSWER,
} ui_act_type_t;

typedef struct { ui_act_type_t type; uint8_t ch; float value; } ui_act_t;   // VOICE_OPT: ch = 1..3 seçenek, value 0/1

QueueHandle_t ui_init(void);                       // Nextion'u başlatır, istek kuyruğunu döndürür
void ui_set_model(const ui_model_t *m);            // kopyalanır; ekran 4 Hz'de güncellenir
void ui_graph_push(int ch, float v, float a);      // 10 Hz örnek (1..3)
void ui_voice(const voice_evt_t *e);               // sesli komut penceresi
