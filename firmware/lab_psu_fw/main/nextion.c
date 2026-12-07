#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "esp_log.h"
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "nextion.h"

static const char *TAG = "nextion";
static int s_uart = -1;
static QueueHandle_t s_q;
static SemaphoreHandle_t s_tx_lock;
static volatile nx_page_t s_page = NXP_MAIN;

/* ---- alan önbelleği: aynı yazı+rengi tekrar göndermemek için (sayfa değişince sıfırlanır) ---- */
static uint32_t s_cache[NXF_COUNT];
static uint32_t fnv(const char *s, uint32_t h) { while (*s) { h ^= (uint8_t)*s++; h *= 16777619u; } return h; }
void nx_cache_reset(void) { memset(s_cache, 0, sizeof s_cache); }

/* ---- UTF-8 -> ISO-8859-9 ---- */
static size_t to_iso9(const char *in, char *out, size_t cap)
{
    size_t o = 0;
    const uint8_t *p = (const uint8_t *)in;
    while (*p && o + 4 < cap) {
        uint8_t c = *p;
        if (c < 0x80) { out[o++] = (char)c; p++; continue; }
        if (c == 0xC2 && p[1]) { out[o++] = (char)p[1]; p += 2; continue; }               // ° · ± ...
        if (c == 0xC3 && p[1]) { out[o++] = (char)(p[1] + 0x40); p += 2; continue; }      // ç ö ü Ç Ö Ü
        if (c == 0xC4 && p[1]) {
            uint8_t m = p[1] == 0x9E ? 0xD0 : p[1] == 0x9F ? 0xF0 : p[1] == 0xB0 ? 0xDD : p[1] == 0xB1 ? 0xFD : '?';
            out[o++] = (char)m; p += 2; continue;                                          // Ğ ğ İ ı
        }
        if (c == 0xC5 && p[1]) { out[o++] = (char)(p[1] == 0x9E ? 0xDE : p[1] == 0x9F ? 0xFE : '?'); p += 2; continue; } // Ş ş
        if (c == 0xE2 && p[1] && p[2]) {
            if (p[1] == 0x80 && (p[2] == 0x93 || p[2] == 0x94)) out[o++] = '-';           // – —
            else if (p[1] == 0x86 && p[2] == 0x92) out[o++] = '>';                         // →
            else if (p[1] == 0x80 && p[2] == 0xA6) { out[o++] = '.'; out[o++] = '.'; out[o++] = '.'; }  // …
            else out[o++] = '?';
            p += 3; continue;
        }
        out[o++] = '?';                                                                    // desteklenmeyen
        p++; while ((*p & 0xC0) == 0x80) p++;
    }
    out[o] = 0;
    return o;
}

static void send_raw(const char *iso, size_t n)
{
    static const uint8_t end[3] = {0xFF, 0xFF, 0xFF};
    xSemaphoreTake(s_tx_lock, portMAX_DELAY);
    uart_write_bytes(s_uart, iso, n);
    uart_write_bytes(s_uart, (const char *)end, 3);
    xSemaphoreGive(s_tx_lock);
}

void nx_cmd(const char *fmt, ...)
{
    char u8[192], iso[192];
    va_list ap; va_start(ap, fmt); vsnprintf(u8, sizeof u8, fmt, ap); va_end(ap);
    send_raw(iso, to_iso9(u8, iso, sizeof iso));
}

static void draw_text(int f, uint32_t pco, uint32_t bco, const char *val)
{
    if (f < 0 || f >= NXF_COUNT) return;
    const nx_field_t *d = &NX_FIELDS[f];
    uint16_t pc = pco == NX_DEF ? d->pco : nx_rgb(pco);
    uint16_t bc = d->sta == 0 ? d->bco : (bco == NX_DEF ? d->bco : nx_rgb(bco));   // kırp: bco = resim id
    char key[12]; snprintf(key, sizeof key, "%u/%u", pc, bc);
    uint32_t h = fnv(val, fnv(key, 2166136261u)) | 1u;
    if (s_cache[f] == h) return;
    s_cache[f] = h;
    char esc[112]; size_t o = 0;
    for (const char *p = val; *p && o + 2 < sizeof esc; p++) { if (*p == '"') esc[o++] = '\\'; esc[o++] = *p; }
    esc[o] = 0;
    nx_cmd("xstr %u,%u,%u,%u,%u,%u,%u,%u,1,%u,\"%s\"", d->x, d->y, d->w, d->h, d->font, pc, bc, d->xcen, d->sta, esc);
}

void nx_draw(int f, const char *fmt, ...)
{
    char v[96]; va_list ap; va_start(ap, fmt); vsnprintf(v, sizeof v, fmt, ap); va_end(ap);
    draw_text(f, NX_DEF, NX_DEF, v);
}

void nx_drawc(int f, uint32_t pco, uint32_t bco, const char *fmt, ...)
{
    char v[96]; va_list ap; va_start(ap, fmt); vsnprintf(v, sizeof v, fmt, ap); va_end(ap);
    draw_text(f, pco, bco, v);
}

void nx_bar(int f, int pct)
{
    if (f < 0 || f >= NXF_COUNT) return;
    const nx_field_t *d = &NX_FIELDS[f];
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    uint32_t h = (uint32_t)pct * 2654435761u | 1u;
    if (s_cache[f] == h) return;
    s_cache[f] = h;
    int fw = d->w * pct / 100;
    if (fw > 0) nx_cmd("fill %u,%u,%d,%u,%u", d->x, d->y, fw, d->h, d->pco);
    if (fw < d->w) nx_cmd("fill %u,%u,%d,%u,%u", d->x + fw, d->y, d->w - fw, d->h, d->bco);
}

void nx_blank(int f, uint32_t color)
{
    if (f < 0 || f >= NXF_COUNT) return;
    const nx_field_t *d = &NX_FIELDS[f];
    if (s_cache[f] == 2u) return;
    s_cache[f] = 2u;
    nx_cmd("fill %u,%u,%u,%u,%u", d->x, d->y, d->w, d->h, nx_rgb(color));
}

void nx_pressed(int f, bool down)
{
    if (f < 0 || f >= NXF_COUNT || NX_FIELDS[f].kind != 1) return;
    const nx_field_t *d = &NX_FIELDS[f];
    /* basılıyken çerçeve: butonun etrafına bco2 renginde 2 px kenar */
    uint16_t c = down ? d->bco2 : d->bco;
    nx_cmd("fill %u,%u,%u,2,%u", d->x, d->y, d->w, c);
    nx_cmd("fill %u,%u,%u,2,%u", d->x, d->y + d->h - 2, d->w, c);
    nx_cmd("fill %u,%u,2,%u,%u", d->x, d->y, d->h, c);
    nx_cmd("fill %u,%u,2,%u,%u", d->x + d->w - 2, d->y, d->h, c);
}

void nx_page(nx_page_t p)
{
    if (p >= NXP_COUNT) return;
    nx_cache_reset();
    s_page = p;
    nx_cmd("page %u", (unsigned)p);
}

int nx_zone_at(nx_page_t p, uint16_t x, uint16_t y)
{
    for (int i = 0; i < NXZ_COUNT; i++) {
        const nx_zone_t *z = &NX_ZONES[i];
        if (z->page == p && x >= z->x && x < z->x + z->w && y >= z->y && y < z->y + z->h) return i;
    }
    return -1;
}

void nx_wave_add(int ch, uint8_t v) { nx_cmd("add %d,%d,%u", NX_WAVE_ID, ch, v); }
void nx_wave_clear(void) { nx_cmd("cle %d,255", NX_WAVE_ID); }
nx_page_t nx_current_page(void) { return s_page; }

/* ---- alım: FF FF FF ile biten çerçeveler ---- */
static void handle_frame(const uint8_t *f, int n)
{
    nx_evt_t e = {0};
    switch (f[0]) {
    case 0x67: if (n < 6) return; e.type = NXE_XY; e.x = f[1] << 8 | f[2]; e.y = f[3] << 8 | f[4]; e.press = f[5]; e.page = s_page; break;
    case 0x66: if (n < 2) return; e.type = NXE_PAGE; e.page = f[1]; if (f[1] < NXP_COUNT) s_page = (nx_page_t)f[1]; break;
    case 0x88: case 0x00: e.type = NXE_READY; break;
    case 0x1A: ESP_LOGW(TAG, "geçersiz değişken (dalga formu s0 eksik mi?)"); return;
    case 0x02: ESP_LOGW(TAG, "geçersiz bileşen id (grafik sayfasında s0 id 1 olmalı)"); return;
    case 0x03: ESP_LOGW(TAG, "geçersiz sayfa id (8 sayfa sırayla açıldı mı?)"); return;
    case 0x04: ESP_LOGW(TAG, "geçersiz resim id (arka planlar 0-7 sırasıyla eklendi mi?)"); return;
    case 0x05: ESP_LOGW(TAG, "geçersiz font id (6 font sırayla eklendi mi?)"); return;
    default: return;
    }
    xQueueSend(s_q, &e, 0);
}

static void rx_task(void *arg)
{
    uint8_t buf[128], fr[96];
    int n = 0, ff = 0;
    while (1) {
        int len = uart_read_bytes(s_uart, buf, sizeof buf, pdMS_TO_TICKS(50));
        for (int i = 0; i < len; i++) {
            uint8_t c = buf[i];
            if (c == 0xFF) { if (++ff == 3) { if (n) handle_frame(fr, n); n = 0; ff = 0; } continue; }
            while (ff) { if (n < (int)sizeof fr) fr[n++] = 0xFF; ff--; }   // sayı içinde FF olabilir
            if (n < (int)sizeof fr) fr[n++] = c; else n = 0;
        }
    }
}

esp_err_t nx_init(int uart_num, int tx_pin, int rx_pin, int baud, QueueHandle_t *out_events)
{
    s_uart = uart_num;
    s_tx_lock = xSemaphoreCreateMutex();
    s_q = xQueueCreate(16, sizeof(nx_evt_t));
    uart_config_t cfg = { .baud_rate = baud, .data_bits = UART_DATA_8_BITS, .parity = UART_PARITY_DISABLE,
                          .stop_bits = UART_STOP_BITS_1, .flow_ctrl = UART_HW_FLOWCTRL_DISABLE, .source_clk = UART_SCLK_DEFAULT };
    ESP_ERROR_CHECK(uart_driver_install(uart_num, 1024, 2048, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(uart_num, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(uart_num, tx_pin, rx_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    xTaskCreatePinnedToCore(rx_task, "nx_rx", 3072, NULL, 6, NULL, 0);
    send_raw("", 0);                // önceki yarım komutu sonlandır
    nx_cmd("bkcmd=2");              // yalnız hata kodlarını geri gönder
    nx_cmd("sendxy=1");             // dokunma koordinatlarını gönder (Program.s'te de var)
    nx_cmd("sendme");
    if (out_events) *out_events = s_q;
    return ESP_OK;
}
