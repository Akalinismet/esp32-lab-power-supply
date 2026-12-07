#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "nx_layout.h"

/* Nextion NX4832K035 sürücüsü — bileşensiz kurulum.
 * HMI'de yalnız sayfalar, arka plan resimleri, fontlar ve grafik sayfasındaki dalga formu vardır.
 * Tüm değişken yazıları ESP xstr ile çizer, dokunmalar sendxy=1 ile koordinat olarak gelir.
 * Metinler UTF-8 yazılır, sürücü ISO-8859-9'a (Türkçe) çevirir. */

#define NX_DEF 0xFFFFFFFFu        // nx_draw* renk parametresi: tablodaki varsayılan

typedef enum {
    NXE_XY = 0,      // 0x67: x, y, press (1 bas / 0 bırak)
    NXE_PAGE,        // 0x66: sendme -> o anki sayfa
    NXE_READY,       // 0x88 / 0x00: ekran açıldı
} nx_evt_type_t;

typedef struct { nx_evt_type_t type; uint8_t page, press; uint16_t x, y; } nx_evt_t;

esp_err_t nx_init(int uart_num, int tx_pin, int rx_pin, int baud, QueueHandle_t *out_events);

void nx_cmd(const char *fmt, ...) __attribute__((format(printf, 1, 2)));   // ham komut, FF FF FF eklenir

/* alan çizimi (NX_FIELDS): yazı rengi / zemin rengi 24 bit hex ya da NX_DEF */
void nx_draw(int field, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
void nx_drawc(int field, uint32_t pco, uint32_t bco, const char *fmt, ...) __attribute__((format(printf, 4, 5)));
void nx_bar(int field, int percent);                                         // ilerleme çubuğu
void nx_blank(int field, uint32_t color);                                    // alanı düz renkle sil
void nx_pressed(int field, bool down);                                       // buton basılı görünümü

void nx_page(nx_page_t p);
nx_page_t nx_current_page(void);
void nx_cache_reset(void);
int nx_zone_at(nx_page_t p, uint16_t x, uint16_t y);                         // dokunma -> NXZ_* (-1 yok)

void nx_wave_add(int ch, uint8_t v);
void nx_wave_clear(void);

static inline uint16_t nx_rgb(uint32_t hex)
{
    return (uint16_t)((((hex >> 16) & 0xFF) >> 3) << 11 | (((hex >> 8) & 0xFF) >> 2) << 5 | ((hex & 0xFF) >> 3));
}
