#pragma once
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "voice_cmds.h"

typedef enum {
    VE_WAKE = 0,     // "Hi ESP" duyuldu, ANA liste dinleniyor
    VE_SELECT,       // "channel two voltage" -> değer bekleniyor (req.ch, req.action = VC_SET_V / VC_SET_I)
    VE_PROPOSE,      // ayar anlaşıldı -> ekranda onay iste (req)
    VE_EXECUTE,      // uygula (onaylı ayar, ±0.1 V nudge, OFF / ALL_OFF, ekran)
    VE_CANCELLED,    // iptal / onay zaman aşımı / acil stop kilidi
    VE_TIMEOUT,      // uyandıktan sonra komut gelmedi
} voice_evt_type_t;

typedef struct {
    uint8_t action;  // vc_action_t: VC_SET_V, VC_SET_I, VC_NUDGE, VC_OFF, VC_ALL_OFF, VC_SHOW_*
    uint8_t ch;      // 1..3 (0 = yok)
    float value;     // V / A ya da NUDGE için ±adım (V)
} voice_req_t;

typedef struct {
    voice_evt_type_t type;
    voice_req_t req;
    float prob;      // MultiNet olasılığı
} voice_evt_t;

/** Mikrofon, AFE, WakeNet ve MultiNet'i başlatır; olay kuyruğunu döndürür. */
QueueHandle_t voice_init(void);

/** Enkoder / dokunmatik ekran ile onay (true) ya da iptal (false). */
void voice_external_confirm(bool accept);

/** Acil stop vb. durumda ayar komutlarını kilitle. OFF komutları her zaman çalışır. */
void voice_set_locked(bool locked);
