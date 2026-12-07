#pragma once
// INA226 ayarları — Şema Rev F, Sayfa 3. CAL = 0.00512 / (Current_LSB * Rshunt)
// CONFIG 0x4527: AVG=16, VBUSCT=1.1 ms, VSHCT=1.1 ms, sürekli shunt+bus (~35 ms/ölçüm)
#define INA226_CONFIG       0x4527
#define INA226_REG_CONFIG   0x00
#define INA226_REG_SHUNT    0x01
#define INA226_REG_BUS      0x02    // LSB 1.25 mV
#define INA226_REG_POWER    0x03    // LSB 25 * Current_LSB
#define INA226_REG_CURRENT  0x04
#define INA226_REG_CAL      0x05
#define INA226_REG_MASK     0x06
#define INA226_REG_ALERT    0x07
#define INA226_MASK_SOL     0x8000  // Shunt Over-Voltage -> ALERT (aktif LOW)

typedef struct {
    const char *name;
    uint8_t  addr;
    float    r_shunt;      // ohm (kalibrasyonda düzeltilir)
    float    i_lsb;        // A / bit
    uint16_t cal;
    float    vbus_gain;    // VBUS kazanç düzeltmesi (U7: R34/R35 100k bölücü, kalibrasyonda düzeltilir)
} ina226_ch_t;

static const ina226_ch_t INA226_CH[] = {
    { "CH1",   0x40, 0.001667f, 0.001f,  3072, 1.000f },   // 3x5 mΩ paralel, 20 A
    { "CH2",   0x41, 0.020f,    0.0001f, 2560, 1.000f },   // 20 mΩ, 3 A
    { "CH3",   0x44, 0.020f,    0.0001f, 2560, 2.1205f },  // 20 mΩ ALT taraf, 3 A; VBUS = VO3+ × 100k∥830k / (100k + 100k∥830k)
    { "GIRIS", 0x45, 0.0025f,   0.001f,  2048, 1.000f },   // 2x5 mΩ paralel, 15 A
};

// Yazılım OCP: ALERT limiti = I_sinir * Rshunt / 2.5e-6  (Shunt LSB 2.5 µV)
static inline uint16_t ina226_alert_limit(float amps, float r_shunt)
{
    float v = amps * r_shunt / 2.5e-6f;
    return v > 32767.0f ? 32767 : (uint16_t)v;
}
