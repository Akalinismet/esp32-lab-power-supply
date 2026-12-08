#pragma once
// ESP32-S3-DevKitC-1 N16R8 — pin atamaları (Şema Rev C, Sayfa 5 ile birebir)

// I2C0: INA226 x4 (0x40/41/44/45), MCP4725 x2 (0x60/61), AHT10 (0x38)
#define PIN_SDA0        8
#define PIN_SCL0        9
// I2C1: MCP4725 CH3 (0x60)
#define PIN_SDA1        10
#define PIN_SCL1        11

// Nextion NX4832K035 — UART1
#define PIN_NX_TX       17
#define PIN_NX_RX       18

// Kullanıcı girişleri
#define PIN_ENC_A       4
#define PIN_ENC_B       5
#define PIN_ENC_SW      6
#define PIN_OUT_BTN     7     // DC180 yaylı buton (NO), basınca GND; her basış OUT aç/kapa (toggle yazılımda)
#define PIN_OUT_LED     48    // DC180 LED'i (aktif HIGH, seri direnç). Kart v1.1 ise MIC_SD 48'de -> bu 38 olur
#define PIN_ESTOP_SNS   3     // HIGH = acil stop basılı

// INA226 ALERT (aktif LOW, açık drenaj)
#define PIN_ALERT1      12
#define PIN_ALERT2      13
#define PIN_ALERT3      14

// Akım sınırı PWM (LEDC 20 kHz)
#define PIN_ISET1       16
#define PIN_ISET2       39
#define PIN_ISET3       15

// Sürücüler (IRLML6344 kapıları)
#define PIN_RLY1        21
#define PIN_RLY2        40
#define PIN_RLY3        41
#define PIN_FAN_PWM     42
#define PIN_BUZZER      47    // aktif buzzer, HIGH = öter

// NTC (ADC1)
#define PIN_NTC1        1
#define PIN_NTC2        2

// INMP441 I2S mikrofon (I2S0, RX, sol kanal — L/R = GND)
#define PIN_MIC_BCLK    45    // strap: mikrofon sürmez, açılışta güvenli
#define PIN_MIC_WS      46    // strap: mikrofon sürmez, açılışta güvenli
#define PIN_MIC_SD      38    // Kart v1.1 ise (RGB LED IO38'de) -> 48 yap
