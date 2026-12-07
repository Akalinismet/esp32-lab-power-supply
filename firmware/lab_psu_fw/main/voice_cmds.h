#pragma once
#include <stdint.h>
#include <stddef.h>

typedef enum {
    VC_SELECT_V = 0,  // "channel two voltage"  -> değer listesine geç
    VC_SELECT_I,      // "channel two current"  -> değer listesine geç
    VC_NUDGE,         // ±0.1 V onaysız, ±1 V onaylı
    VC_OFF,           // kanal çıkışını kapat (ONAYSIZ, anında)
    VC_ALL_OFF,       // tüm çıkışları kapat (ONAYSIZ, anında)
    VC_CONFIRM,       // bekleyen ayarı onayla
    VC_CANCEL,        // bekleyen ayarı iptal et
    VC_SHOW_STATUS,
    VC_SHOW_GRAPH,
    VC_SHOW_MAIN,
    VC_SET_V,         // değer listesinden gelen gerilim (voice_req_t içinde)
    VC_SET_I,         // değer listesinden gelen akım sınırı
} vc_action_t;

typedef enum { VQ_VOLT = 0, VQ_AMP = 1 } vq_t;

typedef struct {               // ANA listedeki bir komut
    int16_t id;
    uint8_t action;            // vc_action_t
    uint8_t ch;                // 1..3, 0 = yok
    float value;               // NUDGE için ±adım
    const char *phrase;
} voice_cmd_t;

typedef struct { float v; const char *phrase; } voice_val_t;

typedef struct {               // bir kanal + büyüklük için değer listesi
    uint8_t ch;
    uint8_t qty;               // vq_t
    uint16_t n;
    const voice_val_t *items;
} voice_val_list_t;

#define VOICE_VALUE_ID_BASE 1000   // değer listesinde ID = 1000 + sıra

extern const voice_cmd_t VOICE_MAIN[];
extern const size_t VOICE_MAIN_N;
extern const int16_t VOICE_SAFETY_IDS[];   // değer listesine de eklenen ANA komutlar (iptal / hepsini kapat)
extern const size_t VOICE_SAFETY_N;
extern const voice_val_list_t VOICE_VALUE_LISTS[];
extern const size_t VOICE_VALUE_LISTS_N;

const voice_cmd_t *voice_main_find(int id);
const voice_val_list_t *voice_value_list(uint8_t ch, uint8_t qty);

/* NOT: "output on" bilerek YOK. Çıkış yalnız fiziksel OUT butonuyla açılır. */
