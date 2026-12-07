// OTOMATİK ÜRETİLDİ: lab_psu_nextion/gen_layout.py (spec.py) — elle düzenleme.
// ESP, ekrandaki tüm değişken yazıları xstr ile bu alanlara çizer; dokunmalar (sendxy=1) bu bölgelerle eşlenir.
#pragma once
#include <stdint.h>

typedef enum {
    NXP_MAIN = 0,
    NXP_KANAL = 1,
    NXP_GRAFIK = 2,
    NXP_KORUMA = 3,
    NXP_SISTEM = 4,
    NXP_KP = 5,
    NXP_SES = 6,
    NXP_ESTOP = 7,
    NXP_COUNT
} nx_page_t;

static const char *const NX_PAGE_NAME[NXP_COUNT] = {"main", "kanal", "grafik", "koruma", "sistem", "kp", "ses", "estop"};

typedef struct { uint8_t page, kind, font, xcen, sta; uint16_t x, y, w, h, pco, bco, bco2; } nx_field_t;  // kind 0 metin, 1 buton, 2 çubuk; sta 0 = kırp (bco = resim id), 1 = düz renk
typedef struct { uint8_t page; uint16_t x, y, w, h; int16_t field; int8_t nav; uint8_t key; } nx_zone_t;   // nav: hedef sayfa (-1 yok), key: tuş takımı karakteri

#define NXF_MAIN_tIn         0
#define NXF_MAIN_tLoad       1
#define NXF_MAIN_jLoad       2
#define NXF_MAIN_tTmp        3
#define NXF_MAIN_tEs         4
#define NXF_MAIN_tMic        5
#define NXF_MAIN_tOn1        6
#define NXF_MAIN_tMd1        7
#define NXF_MAIN_tV1         8
#define NXF_MAIN_tA1         9
#define NXF_MAIN_tW1         10
#define NXF_MAIN_tVs1        11
#define NXF_MAIN_tIl1        12
#define NXF_MAIN_tRl1        13
#define NXF_MAIN_bOut1       14
#define NXF_MAIN_tOn2        15
#define NXF_MAIN_tMd2        16
#define NXF_MAIN_tV2         17
#define NXF_MAIN_tA2         18
#define NXF_MAIN_tW2         19
#define NXF_MAIN_tVs2        20
#define NXF_MAIN_tIl2        21
#define NXF_MAIN_tRl2        22
#define NXF_MAIN_bOut2       23
#define NXF_MAIN_tOn3        24
#define NXF_MAIN_tMd3        25
#define NXF_MAIN_tV3         26
#define NXF_MAIN_tA3         27
#define NXF_MAIN_tW3         28
#define NXF_MAIN_tVs3        29
#define NXF_MAIN_tIl3        30
#define NXF_MAIN_tRl3        31
#define NXF_MAIN_bOut3       32
#define NXF_KANAL_tIn        33
#define NXF_KANAL_tLoad      34
#define NXF_KANAL_jLoad      35
#define NXF_KANAL_tTmp       36
#define NXF_KANAL_tEs        37
#define NXF_KANAL_tMic       38
#define NXF_KANAL_tT1        39
#define NXF_KANAL_tT2        40
#define NXF_KANAL_tT3        41
#define NXF_KANAL_tKon       42
#define NXF_KANAL_tKv        43
#define NXF_KANAL_tKa        44
#define NXF_KANAL_tKmd       45
#define NXF_KANAL_tKw        46
#define NXF_KANAL_bM1        47
#define NXF_KANAL_bM01       48
#define NXF_KANAL_bP01       49
#define NXF_KANAL_bP1        50
#define NXF_KANAL_tKvs       51
#define NXF_KANAL_tKil       52
#define NXF_KANAL_tKr        53
#define NXF_KANAL_tQ1        54
#define NXF_KANAL_tQd1       55
#define NXF_KANAL_tQ2        56
#define NXF_KANAL_tQd2       57
#define NXF_KANAL_tQ3        58
#define NXF_KANAL_tQd3       59
#define NXF_KANAL_tK1        60
#define NXF_KANAL_tK2        61
#define NXF_KANAL_tK3        62
#define NXF_KANAL_tK4        63
#define NXF_KANAL_tK5        64
#define NXF_KANAL_tK6        65
#define NXF_GRAFIK_tIn       66
#define NXF_GRAFIK_tLoad     67
#define NXF_GRAFIK_jLoad     68
#define NXF_GRAFIK_tTmp      69
#define NXF_GRAFIK_tEs       70
#define NXF_GRAFIK_tMic      71
#define NXF_GRAFIK_tG1       72
#define NXF_GRAFIK_tG2       73
#define NXF_GRAFIK_tG3       74
#define NXF_GRAFIK_tG4       75
#define NXF_GRAFIK_tR1       76
#define NXF_GRAFIK_tR2       77
#define NXF_GRAFIK_tR3       78
#define NXF_GRAFIK_tR4       79
#define NXF_GRAFIK_tY1       80
#define NXF_GRAFIK_tY5       81
#define NXF_GRAFIK_tY2       82
#define NXF_GRAFIK_tY6       83
#define NXF_GRAFIK_tY3       84
#define NXF_GRAFIK_tY7       85
#define NXF_GRAFIK_tY4       86
#define NXF_GRAFIK_tY8       87
#define NXF_GRAFIK_tX1       88
#define NXF_GRAFIK_tX2       89
#define NXF_GRAFIK_tX3       90
#define NXF_GRAFIK_tEv1      91
#define NXF_GRAFIK_tEv2      92
#define NXF_GRAFIK_tSt1      93
#define NXF_GRAFIK_tSt2      94
#define NXF_GRAFIK_tSt3      95
#define NXF_GRAFIK_tSt4      96
#define NXF_GRAFIK_tSt5      97
#define NXF_KORUMA_tIn       98
#define NXF_KORUMA_tLoad     99
#define NXF_KORUMA_jLoad     100
#define NXF_KORUMA_tTmp      101
#define NXF_KORUMA_tEs       102
#define NXF_KORUMA_tMic      103
#define NXF_KORUMA_bOv1      104
#define NXF_KORUMA_tOv1      105
#define NXF_KORUMA_bCc1      106
#define NXF_KORUMA_bKs1      107
#define NXF_KORUMA_tDl1      108
#define NXF_KORUMA_bOv2      109
#define NXF_KORUMA_tOv2      110
#define NXF_KORUMA_bCc2      111
#define NXF_KORUMA_bKs2      112
#define NXF_KORUMA_tDl2      113
#define NXF_KORUMA_bOv3      114
#define NXF_KORUMA_tOv3      115
#define NXF_KORUMA_bCc3      116
#define NXF_KORUMA_bKs3      117
#define NXF_KORUMA_tDl3      118
#define NXF_KORUMA_tE1       119
#define NXF_KORUMA_tE2       120
#define NXF_SISTEM_tIn       121
#define NXF_SISTEM_tLoad     122
#define NXF_SISTEM_jLoad     123
#define NXF_SISTEM_tTmp      124
#define NXF_SISTEM_tEs       125
#define NXF_SISTEM_tMic      126
#define NXF_SISTEM_tD1       127
#define NXF_SISTEM_tD2       128
#define NXF_SISTEM_tD3       129
#define NXF_SISTEM_tD4       130
#define NXF_SISTEM_tD5       131
#define NXF_SISTEM_tD6       132
#define NXF_SISTEM_tD7       133
#define NXF_SISTEM_tD8       134
#define NXF_SISTEM_tS1       135
#define NXF_SISTEM_tS2       136
#define NXF_SISTEM_tS3       137
#define NXF_SISTEM_tS4       138
#define NXF_SISTEM_tS5       139
#define NXF_SISTEM_tS6       140
#define NXF_SISTEM_bV1       141
#define NXF_SISTEM_bV2       142
#define NXF_SISTEM_bV3       143
#define NXF_SISTEM_jMic      144
#define NXF_SISTEM_tFw       145
#define NXF_KP_tKt           146
#define NXF_KP_tKd           147
#define NXF_KP_tKr           148
#define NXF_KP_b7            149
#define NXF_KP_b8            150
#define NXF_KP_b9            151
#define NXF_KP_bDel          152
#define NXF_KP_b4            153
#define NXF_KP_b5            154
#define NXF_KP_b6            155
#define NXF_KP_bClr          156
#define NXF_KP_b1            157
#define NXF_KP_b2            158
#define NXF_KP_b3            159
#define NXF_KP_bEsc          160
#define NXF_KP_b0            161
#define NXF_KP_bDot          162
#define NXF_KP_b00           163
#define NXF_KP_bOk           164
#define NXF_SES_tH           165
#define NXF_SES_tP1          166
#define NXF_SES_tP2          167
#define NXF_SES_tP3          168
#define NXF_SES_tL1          169
#define NXF_SES_tL2          170
#define NXF_SES_tL3          171
#define NXF_SES_tL4          172
#define NXF_SES_jT           173
#define NXF_SES_bNo          174
#define NXF_SES_bYes         175
#define NXF_ESTOP_tEsv1      176
#define NXF_ESTOP_tEsv2      177
#define NXF_ESTOP_tEsv3      178
#define NXF_ESTOP_tElog      179
#define NXF_COUNT 180

#define NXZ_MAIN_tVs1        0
#define NXZ_MAIN_tIl1        1
#define NXZ_MAIN_bOut1       2
#define NXZ_MAIN_tVs2        3
#define NXZ_MAIN_tIl2        4
#define NXZ_MAIN_bOut2       5
#define NXZ_MAIN_tVs3        6
#define NXZ_MAIN_tIl3        7
#define NXZ_MAIN_bOut3       8
#define NXZ_MAIN_mNav1       9
#define NXZ_MAIN_mNav2       10
#define NXZ_MAIN_mNav3       11
#define NXZ_MAIN_mNav4       12
#define NXZ_KANAL_tT1        13
#define NXZ_KANAL_tT2        14
#define NXZ_KANAL_tT3        15
#define NXZ_KANAL_bM1        16
#define NXZ_KANAL_bM01       17
#define NXZ_KANAL_bP01       18
#define NXZ_KANAL_bP1        19
#define NXZ_KANAL_tKvs       20
#define NXZ_KANAL_tKil       21
#define NXZ_KANAL_mNav0      22
#define NXZ_KANAL_mNav2      23
#define NXZ_KANAL_mNav3      24
#define NXZ_KANAL_mNav4      25
#define NXZ_GRAFIK_tG1       26
#define NXZ_GRAFIK_tG2       27
#define NXZ_GRAFIK_tG3       28
#define NXZ_GRAFIK_tG4       29
#define NXZ_GRAFIK_tR1       30
#define NXZ_GRAFIK_tR2       31
#define NXZ_GRAFIK_tR3       32
#define NXZ_GRAFIK_tR4       33
#define NXZ_GRAFIK_mNav0     34
#define NXZ_GRAFIK_mNav1     35
#define NXZ_GRAFIK_mNav3     36
#define NXZ_GRAFIK_mNav4     37
#define NXZ_KORUMA_bOv1      38
#define NXZ_KORUMA_tOv1      39
#define NXZ_KORUMA_bCc1      40
#define NXZ_KORUMA_bKs1      41
#define NXZ_KORUMA_tDl1      42
#define NXZ_KORUMA_bOv2      43
#define NXZ_KORUMA_tOv2      44
#define NXZ_KORUMA_bCc2      45
#define NXZ_KORUMA_bKs2      46
#define NXZ_KORUMA_tDl2      47
#define NXZ_KORUMA_bOv3      48
#define NXZ_KORUMA_tOv3      49
#define NXZ_KORUMA_bCc3      50
#define NXZ_KORUMA_bKs3      51
#define NXZ_KORUMA_tDl3      52
#define NXZ_KORUMA_mNav0     53
#define NXZ_KORUMA_mNav1     54
#define NXZ_KORUMA_mNav2     55
#define NXZ_KORUMA_mNav4     56
#define NXZ_SISTEM_bV1       57
#define NXZ_SISTEM_bV2       58
#define NXZ_SISTEM_bV3       59
#define NXZ_SISTEM_mNav0     60
#define NXZ_SISTEM_mNav1     61
#define NXZ_SISTEM_mNav2     62
#define NXZ_SISTEM_mNav3     63
#define NXZ_KP_b7            64
#define NXZ_KP_b8            65
#define NXZ_KP_b9            66
#define NXZ_KP_bDel          67
#define NXZ_KP_b4            68
#define NXZ_KP_b5            69
#define NXZ_KP_b6            70
#define NXZ_KP_bClr          71
#define NXZ_KP_b1            72
#define NXZ_KP_b2            73
#define NXZ_KP_b3            74
#define NXZ_KP_bEsc          75
#define NXZ_KP_b0            76
#define NXZ_KP_bDot          77
#define NXZ_KP_b00           78
#define NXZ_KP_bOk           79
#define NXZ_SES_bNo          80
#define NXZ_SES_bYes         81
#define NXZ_COUNT 82

static const int16_t NXF_MAIN_tOn_[4] = {-1, 6, 15, 24};
static const int16_t NXF_MAIN_tMd_[4] = {-1, 7, 16, 25};
static const int16_t NXF_MAIN_tV_[4] = {-1, 8, 17, 26};
static const int16_t NXF_MAIN_tA_[4] = {-1, 9, 18, 27};
static const int16_t NXF_MAIN_tW_[4] = {-1, 10, 19, 28};
static const int16_t NXF_MAIN_tVs_[4] = {-1, 11, 20, 29};
static const int16_t NXF_MAIN_tIl_[4] = {-1, 12, 21, 30};
static const int16_t NXF_MAIN_tRl_[4] = {-1, 13, 22, 31};
static const int16_t NXF_MAIN_bOut_[4] = {-1, 14, 23, 32};
static const int16_t NXF_KANAL_tT_[4] = {-1, 39, 40, 41};
static const int16_t NXF_KANAL_tQ_[4] = {-1, 54, 56, 58};
static const int16_t NXF_KANAL_tQd_[4] = {-1, 55, 57, 59};
static const int16_t NXF_KANAL_tK_[7] = {-1, 60, 61, 62, 63, 64, 65};
static const int16_t NXF_GRAFIK_tG_[5] = {-1, 72, 73, 74, 75};
static const int16_t NXF_GRAFIK_tR_[5] = {-1, 76, 77, 78, 79};
static const int16_t NXF_GRAFIK_tY_[9] = {-1, 80, 82, 84, 86, 81, 83, 85, 87};
static const int16_t NXF_GRAFIK_tX_[4] = {-1, 88, 89, 90};
static const int16_t NXF_GRAFIK_tEv_[3] = {-1, 91, 92};
static const int16_t NXF_GRAFIK_tSt_[6] = {-1, 93, 94, 95, 96, 97};
static const int16_t NXF_KORUMA_bOv_[4] = {-1, 104, 109, 114};
static const int16_t NXF_KORUMA_tOv_[4] = {-1, 105, 110, 115};
static const int16_t NXF_KORUMA_bCc_[4] = {-1, 106, 111, 116};
static const int16_t NXF_KORUMA_bKs_[4] = {-1, 107, 112, 117};
static const int16_t NXF_KORUMA_tDl_[4] = {-1, 108, 113, 118};
static const int16_t NXF_KORUMA_tE_[3] = {-1, 119, 120};
static const int16_t NXF_SISTEM_tD_[9] = {-1, 127, 128, 129, 130, 131, 132, 133, 134};
static const int16_t NXF_SISTEM_tS_[7] = {-1, 135, 136, 137, 138, 139, 140};
static const int16_t NXF_SISTEM_bV_[4] = {-1, 141, 142, 143};
static const int16_t NXF_SES_tP_[4] = {-1, 166, 167, 168};
static const int16_t NXF_SES_tL_[5] = {-1, 169, 170, 171, 172};
static const int16_t NXF_ESTOP_tEsv_[4] = {-1, 176, 177, 178};
static const int16_t NXZ_MAIN_tVs_[4] = {-1, 0, 3, 6};
static const int16_t NXZ_MAIN_tIl_[4] = {-1, 1, 4, 7};
static const int16_t NXZ_MAIN_bOut_[4] = {-1, 2, 5, 8};
static const int16_t NXZ_MAIN_mNav_[5] = {-1, 9, 10, 11, 12};
static const int16_t NXZ_KANAL_tT_[4] = {-1, 13, 14, 15};
static const int16_t NXZ_KANAL_mNav_[5] = {22, -1, 23, 24, 25};
static const int16_t NXZ_GRAFIK_tG_[5] = {-1, 26, 27, 28, 29};
static const int16_t NXZ_GRAFIK_tR_[5] = {-1, 30, 31, 32, 33};
static const int16_t NXZ_GRAFIK_mNav_[5] = {34, 35, -1, 36, 37};
static const int16_t NXZ_KORUMA_bOv_[4] = {-1, 38, 43, 48};
static const int16_t NXZ_KORUMA_tOv_[4] = {-1, 39, 44, 49};
static const int16_t NXZ_KORUMA_bCc_[4] = {-1, 40, 45, 50};
static const int16_t NXZ_KORUMA_bKs_[4] = {-1, 41, 46, 51};
static const int16_t NXZ_KORUMA_tDl_[4] = {-1, 42, 47, 52};
static const int16_t NXZ_KORUMA_mNav_[5] = {53, 54, 55, -1, 56};
static const int16_t NXZ_SISTEM_bV_[4] = {-1, 57, 58, 59};
static const int16_t NXZ_SISTEM_mNav_[4] = {60, 61, 62, 63};

static const int16_t NXF_STATUS[5][6] = {
    {0, 1, 2, 3, 4, 5},
    {33, 34, 35, 36, 37, 38},
    {66, 67, 68, 69, 70, 71},
    {98, 99, 100, 101, 102, 103},
    {121, 122, 123, 124, 125, 126},
};

static const nx_field_t NX_FIELDS[NXF_COUNT] = {
    {0, 0, 0, 0, 0, 108, 4, 76, 15, 59262, 0, 0},  // MAIN_tIn
    {0, 0, 0, 0, 0, 210, 4, 34, 15, 59262, 0, 0},  // MAIN_tLoad
    {0, 2, 0, 0, 1, 246, 8, 32, 6, 16112, 8584, 0},  // MAIN_jLoad
    {0, 0, 0, 0, 0, 302, 4, 52, 15, 59262, 0, 0},  // MAIN_tTmp
    {0, 0, 0, 1, 1, 358, 3, 70, 16, 16112, 2146, 0},  // MAIN_tEs
    {0, 0, 0, 1, 1, 431, 3, 46, 16, 2146, 16112, 0},  // MAIN_tMic
    {0, 0, 0, 1, 1, 118, 31, 34, 18, 2146, 16112, 0},  // MAIN_tOn1
    {0, 0, 0, 0, 0, 12, 69, 120, 16, 16112, 0, 0},  // MAIN_tMd1
    {0, 0, 4, 0, 0, 12, 88, 140, 34, 65063, 0, 0},  // MAIN_tV1
    {0, 0, 3, 0, 0, 12, 124, 140, 26, 59262, 0, 0},  // MAIN_tA1
    {0, 0, 2, 0, 0, 12, 151, 140, 18, 36053, 0, 0},  // MAIN_tW1
    {0, 0, 2, 2, 0, 58, 177, 94, 18, 59262, 0, 0},  // MAIN_tVs1
    {0, 0, 2, 2, 0, 58, 197, 94, 18, 59262, 0, 0},  // MAIN_tIl1
    {0, 0, 0, 0, 0, 12, 218, 140, 15, 36053, 0, 0},  // MAIN_tRl1
    {0, 1, 1, 1, 1, 12, 237, 140, 22, 59262, 8584, 23342},  // MAIN_bOut1
    {0, 0, 0, 1, 1, 276, 31, 34, 18, 2146, 16112, 0},  // MAIN_tOn2
    {0, 0, 0, 0, 0, 170, 69, 120, 16, 64744, 0, 0},  // MAIN_tMd2
    {0, 0, 4, 0, 0, 170, 88, 140, 34, 20062, 0, 0},  // MAIN_tV2
    {0, 0, 3, 0, 0, 170, 124, 140, 26, 64744, 0, 0},  // MAIN_tA2
    {0, 0, 2, 0, 0, 170, 151, 140, 18, 36053, 0, 0},  // MAIN_tW2
    {0, 0, 2, 2, 0, 216, 177, 94, 18, 59262, 0, 0},  // MAIN_tVs2
    {0, 0, 2, 2, 0, 216, 197, 94, 18, 59262, 0, 0},  // MAIN_tIl2
    {0, 0, 0, 0, 0, 170, 218, 140, 15, 36053, 0, 0},  // MAIN_tRl2
    {0, 1, 1, 1, 1, 170, 237, 140, 22, 59262, 8584, 23342},  // MAIN_bOut2
    {0, 0, 0, 1, 1, 434, 31, 34, 18, 36053, 8584, 0},  // MAIN_tOn3
    {0, 0, 0, 0, 0, 328, 69, 120, 16, 36053, 0, 0},  // MAIN_tMd3
    {0, 0, 4, 0, 0, 328, 88, 140, 34, 19116, 0, 0},  // MAIN_tV3
    {0, 0, 3, 0, 0, 328, 124, 140, 26, 19116, 0, 0},  // MAIN_tA3
    {0, 0, 2, 0, 0, 328, 151, 140, 18, 36053, 0, 0},  // MAIN_tW3
    {0, 0, 2, 2, 0, 374, 177, 94, 18, 59262, 0, 0},  // MAIN_tVs3
    {0, 0, 2, 2, 0, 374, 197, 94, 18, 59262, 0, 0},  // MAIN_tIl3
    {0, 0, 0, 0, 0, 328, 218, 140, 15, 36053, 0, 0},  // MAIN_tRl3
    {0, 1, 1, 1, 1, 328, 237, 140, 22, 2146, 16112, 23342},  // MAIN_bOut3
    {1, 0, 0, 0, 0, 108, 4, 76, 15, 59262, 1, 0},  // KANAL_tIn
    {1, 0, 0, 0, 0, 210, 4, 34, 15, 59262, 1, 0},  // KANAL_tLoad
    {1, 2, 0, 0, 1, 246, 8, 32, 6, 16112, 8584, 0},  // KANAL_jLoad
    {1, 0, 0, 0, 0, 302, 4, 52, 15, 59262, 1, 0},  // KANAL_tTmp
    {1, 0, 0, 1, 1, 358, 3, 70, 16, 16112, 2146, 0},  // KANAL_tEs
    {1, 0, 0, 1, 1, 431, 3, 46, 16, 2146, 16112, 0},  // KANAL_tMic
    {1, 0, 1, 1, 1, 8, 27, 40, 20, 36053, 2146, 0},  // KANAL_tT1
    {1, 0, 1, 1, 1, 52, 27, 40, 20, 2146, 20062, 0},  // KANAL_tT2
    {1, 0, 1, 1, 1, 96, 27, 40, 20, 36053, 2146, 0},  // KANAL_tT3
    {1, 0, 1, 1, 1, 428, 27, 46, 20, 2146, 16112, 0},  // KANAL_tKon
    {1, 0, 5, 0, 0, 12, 56, 138, 50, 20062, 1, 0},  // KANAL_tKv
    {1, 0, 3, 0, 0, 12, 108, 160, 26, 59262, 1, 0},  // KANAL_tKa
    {1, 0, 0, 0, 0, 12, 138, 40, 16, 16112, 1, 0},  // KANAL_tKmd
    {1, 0, 0, 0, 0, 56, 138, 200, 16, 36053, 1, 0},  // KANAL_tKw
    {1, 1, 2, 1, 1, 12, 178, 58, 30, 59262, 8584, 23342},  // KANAL_bM1
    {1, 1, 2, 1, 1, 74, 178, 58, 30, 59262, 8584, 23342},  // KANAL_bM01
    {1, 1, 2, 1, 1, 136, 178, 58, 30, 59262, 8584, 23342},  // KANAL_bP01
    {1, 1, 2, 1, 1, 198, 178, 58, 30, 59262, 8584, 23342},  // KANAL_bP1
    {1, 0, 3, 1, 1, 12, 214, 118, 32, 59262, 2146, 0},  // KANAL_tKvs
    {1, 0, 3, 1, 1, 138, 214, 118, 32, 59262, 2146, 0},  // KANAL_tKil
    {1, 0, 0, 0, 0, 12, 254, 244, 15, 36053, 1, 0},  // KANAL_tKr
    {1, 0, 0, 1, 1, 276, 75, 30, 16, 2146, 16112, 0},  // KANAL_tQ1
    {1, 0, 0, 2, 0, 396, 75, 72, 16, 36053, 1, 0},  // KANAL_tQd1
    {1, 0, 0, 1, 1, 276, 95, 30, 16, 2146, 16112, 0},  // KANAL_tQ2
    {1, 0, 0, 2, 0, 396, 95, 72, 16, 36053, 1, 0},  // KANAL_tQd2
    {1, 0, 0, 1, 1, 276, 115, 30, 16, 2146, 16112, 0},  // KANAL_tQ3
    {1, 0, 0, 2, 0, 396, 115, 72, 16, 36053, 1, 0},  // KANAL_tQd3
    {1, 0, 0, 2, 0, 372, 146, 96, 16, 59262, 1, 0},  // KANAL_tK1
    {1, 0, 0, 2, 0, 372, 168, 96, 16, 59262, 1, 0},  // KANAL_tK2
    {1, 0, 0, 2, 0, 372, 190, 96, 16, 59262, 1, 0},  // KANAL_tK3
    {1, 0, 0, 2, 0, 372, 212, 96, 16, 59262, 1, 0},  // KANAL_tK4
    {1, 0, 0, 2, 0, 372, 234, 96, 16, 59262, 1, 0},  // KANAL_tK5
    {1, 0, 0, 2, 0, 372, 256, 96, 16, 59262, 1, 0},  // KANAL_tK6
    {2, 0, 0, 0, 0, 108, 4, 76, 15, 59262, 2, 0},  // GRAFIK_tIn
    {2, 0, 0, 0, 0, 210, 4, 34, 15, 59262, 2, 0},  // GRAFIK_tLoad
    {2, 2, 0, 0, 1, 246, 8, 32, 6, 16112, 8584, 0},  // GRAFIK_jLoad
    {2, 0, 0, 0, 0, 302, 4, 52, 15, 59262, 2, 0},  // GRAFIK_tTmp
    {2, 0, 0, 1, 1, 358, 3, 70, 16, 16112, 2146, 0},  // GRAFIK_tEs
    {2, 0, 0, 1, 1, 431, 3, 46, 16, 2146, 16112, 0},  // GRAFIK_tMic
    {2, 0, 0, 1, 1, 6, 27, 40, 18, 36053, 2146, 0},  // GRAFIK_tG1
    {2, 0, 0, 1, 1, 50, 27, 40, 18, 2146, 20062, 0},  // GRAFIK_tG2
    {2, 0, 0, 1, 1, 94, 27, 40, 18, 36053, 2146, 0},  // GRAFIK_tG3
    {2, 0, 0, 1, 1, 138, 27, 50, 18, 36053, 2146, 0},  // GRAFIK_tG4
    {2, 0, 0, 1, 1, 304, 27, 41, 18, 36053, 2146, 0},  // GRAFIK_tR1
    {2, 0, 0, 1, 1, 347, 27, 41, 18, 2146, 59262, 0},  // GRAFIK_tR2
    {2, 0, 0, 1, 1, 390, 27, 41, 18, 36053, 2146, 0},  // GRAFIK_tR3
    {2, 0, 0, 1, 1, 433, 27, 41, 18, 36053, 2146, 0},  // GRAFIK_tR4
    {2, 0, 0, 2, 0, 2, 48, 30, 15, 20062, 2, 0},  // GRAFIK_tY1
    {2, 0, 0, 0, 0, 447, 48, 31, 15, 59262, 2, 0},  // GRAFIK_tY5
    {2, 0, 0, 2, 0, 2, 104, 30, 15, 20062, 2, 0},  // GRAFIK_tY2
    {2, 0, 0, 0, 0, 447, 104, 31, 15, 59262, 2, 0},  // GRAFIK_tY6
    {2, 0, 0, 2, 0, 2, 160, 30, 15, 20062, 2, 0},  // GRAFIK_tY3
    {2, 0, 0, 0, 0, 447, 160, 31, 15, 59262, 2, 0},  // GRAFIK_tY7
    {2, 0, 0, 2, 0, 2, 216, 30, 15, 20062, 2, 0},  // GRAFIK_tY4
    {2, 0, 0, 0, 0, 447, 216, 31, 15, 59262, 2, 0},  // GRAFIK_tY8
    {2, 0, 0, 0, 0, 34, 231, 60, 15, 36053, 2, 0},  // GRAFIK_tX1
    {2, 0, 0, 1, 0, 209, 231, 60, 15, 36053, 2, 0},  // GRAFIK_tX2
    {2, 0, 0, 2, 0, 384, 231, 60, 15, 36053, 2, 0},  // GRAFIK_tX3
    {2, 0, 0, 0, 0, 6, 249, 232, 15, 16112, 2, 0},  // GRAFIK_tEv1
    {2, 0, 0, 0, 0, 242, 249, 232, 15, 64744, 2, 0},  // GRAFIK_tEv2
    {2, 0, 0, 1, 0, 9, 269, 84, 15, 59262, 2, 0},  // GRAFIK_tSt1
    {2, 0, 0, 1, 0, 103, 269, 84, 15, 59262, 2, 0},  // GRAFIK_tSt2
    {2, 0, 0, 1, 0, 197, 269, 84, 15, 59262, 2, 0},  // GRAFIK_tSt3
    {2, 0, 0, 1, 0, 291, 269, 84, 15, 59262, 2, 0},  // GRAFIK_tSt4
    {2, 0, 0, 1, 0, 385, 269, 84, 15, 59262, 2, 0},  // GRAFIK_tSt5
    {3, 0, 0, 0, 0, 108, 4, 76, 15, 59262, 3, 0},  // KORUMA_tIn
    {3, 0, 0, 0, 0, 210, 4, 34, 15, 59262, 3, 0},  // KORUMA_tLoad
    {3, 2, 0, 0, 1, 246, 8, 32, 6, 16112, 8584, 0},  // KORUMA_jLoad
    {3, 0, 0, 0, 0, 302, 4, 52, 15, 59262, 3, 0},  // KORUMA_tTmp
    {3, 0, 0, 1, 1, 358, 3, 70, 16, 16112, 2146, 0},  // KORUMA_tEs
    {3, 0, 0, 1, 1, 431, 3, 46, 16, 2146, 16112, 0},  // KORUMA_tMic
    {3, 1, 0, 1, 1, 92, 54, 60, 22, 2146, 16112, 23342},  // KORUMA_bOv1
    {3, 0, 3, 1, 1, 12, 80, 140, 26, 59262, 2146, 0},  // KORUMA_tOv1
    {3, 1, 0, 1, 1, 12, 126, 68, 22, 2146, 65063, 23342},  // KORUMA_bCc1
    {3, 1, 0, 1, 1, 84, 126, 68, 22, 36053, 8584, 23342},  // KORUMA_bKs1
    {3, 0, 2, 2, 0, 88, 150, 64, 18, 59262, 3, 0},  // KORUMA_tDl1
    {3, 1, 0, 1, 1, 250, 54, 60, 22, 36053, 8584, 23342},  // KORUMA_bOv2
    {3, 0, 3, 1, 1, 170, 80, 140, 26, 19116, 2146, 0},  // KORUMA_tOv2
    {3, 1, 0, 1, 1, 170, 126, 68, 22, 36053, 8584, 23342},  // KORUMA_bCc2
    {3, 1, 0, 1, 1, 242, 126, 68, 22, 2146, 20062, 23342},  // KORUMA_bKs2
    {3, 0, 2, 2, 0, 246, 150, 64, 18, 59262, 3, 0},  // KORUMA_tDl2
    {3, 1, 0, 1, 1, 408, 54, 60, 22, 36053, 8584, 23342},  // KORUMA_bOv3
    {3, 0, 3, 1, 1, 328, 80, 140, 26, 19116, 2146, 0},  // KORUMA_tOv3
    {3, 1, 0, 1, 1, 328, 126, 68, 22, 2146, 50175, 23342},  // KORUMA_bCc3
    {3, 1, 0, 1, 1, 400, 126, 68, 22, 36053, 8584, 23342},  // KORUMA_bKs3
    {3, 0, 2, 2, 0, 404, 150, 64, 18, 59262, 3, 0},  // KORUMA_tDl3
    {3, 0, 0, 0, 0, 248, 244, 222, 15, 64744, 3, 0},  // KORUMA_tE1
    {3, 0, 0, 0, 0, 248, 264, 222, 15, 64333, 3, 0},  // KORUMA_tE2
    {4, 0, 0, 0, 0, 108, 4, 76, 15, 59262, 4, 0},  // SISTEM_tIn
    {4, 0, 0, 0, 0, 210, 4, 34, 15, 59262, 4, 0},  // SISTEM_tLoad
    {4, 2, 0, 0, 1, 246, 8, 32, 6, 16112, 8584, 0},  // SISTEM_jLoad
    {4, 0, 0, 0, 0, 302, 4, 52, 15, 59262, 4, 0},  // SISTEM_tTmp
    {4, 0, 0, 1, 1, 358, 3, 70, 16, 16112, 2146, 0},  // SISTEM_tEs
    {4, 0, 0, 1, 1, 431, 3, 46, 16, 2146, 16112, 0},  // SISTEM_tMic
    {4, 0, 0, 0, 1, 12, 54, 10, 10, 59262, 16112, 0},  // SISTEM_tD1
    {4, 0, 0, 0, 1, 12, 81, 10, 10, 59262, 16112, 0},  // SISTEM_tD2
    {4, 0, 0, 0, 1, 12, 108, 10, 10, 59262, 16112, 0},  // SISTEM_tD3
    {4, 0, 0, 0, 1, 12, 135, 10, 10, 59262, 16112, 0},  // SISTEM_tD4
    {4, 0, 0, 0, 1, 12, 162, 10, 10, 59262, 16112, 0},  // SISTEM_tD5
    {4, 0, 0, 0, 1, 12, 189, 10, 10, 59262, 16112, 0},  // SISTEM_tD6
    {4, 0, 0, 0, 1, 12, 216, 10, 10, 59262, 16112, 0},  // SISTEM_tD7
    {4, 0, 0, 0, 1, 12, 243, 10, 10, 59262, 16112, 0},  // SISTEM_tD8
    {4, 0, 2, 0, 0, 170, 67, 140, 18, 59262, 4, 0},  // SISTEM_tS1
    {4, 0, 2, 0, 0, 170, 103, 140, 18, 59262, 4, 0},  // SISTEM_tS2
    {4, 0, 2, 0, 0, 170, 139, 140, 18, 59262, 4, 0},  // SISTEM_tS3
    {4, 0, 2, 0, 0, 170, 175, 140, 18, 59262, 4, 0},  // SISTEM_tS4
    {4, 0, 2, 0, 0, 170, 211, 140, 18, 59262, 4, 0},  // SISTEM_tS5
    {4, 0, 2, 0, 0, 170, 247, 140, 18, 59262, 4, 0},  // SISTEM_tS6
    {4, 1, 0, 1, 1, 420, 52, 48, 22, 2146, 16112, 23342},  // SISTEM_bV1
    {4, 1, 0, 1, 1, 420, 80, 48, 22, 2146, 16112, 23342},  // SISTEM_bV2
    {4, 1, 0, 1, 1, 420, 108, 48, 22, 2146, 16112, 23342},  // SISTEM_bV3
    {4, 2, 0, 0, 1, 328, 222, 140, 8, 16112, 8584, 0},  // SISTEM_jMic
    {4, 0, 0, 0, 0, 328, 262, 140, 15, 36053, 4, 0},  // SISTEM_tFw
    {5, 0, 1, 0, 0, 10, 6, 460, 20, 59262, 5, 0},  // KP_tKt
    {5, 0, 5, 2, 1, 10, 30, 300, 50, 20062, 4292, 0},  // KP_tKd
    {5, 0, 0, 0, 0, 318, 34, 152, 40, 36053, 5, 0},  // KP_tKr
    {5, 1, 3, 1, 1, 10, 86, 112, 54, 59262, 8584, 23342},  // KP_b7
    {5, 1, 3, 1, 1, 126, 86, 112, 54, 59262, 8584, 23342},  // KP_b8
    {5, 1, 3, 1, 1, 242, 86, 112, 54, 59262, 8584, 23342},  // KP_b9
    {5, 1, 1, 1, 1, 358, 86, 112, 54, 59262, 4292, 23342},  // KP_bDel
    {5, 1, 3, 1, 1, 10, 144, 112, 54, 59262, 8584, 23342},  // KP_b4
    {5, 1, 3, 1, 1, 126, 144, 112, 54, 59262, 8584, 23342},  // KP_b5
    {5, 1, 3, 1, 1, 242, 144, 112, 54, 59262, 8584, 23342},  // KP_b6
    {5, 1, 1, 1, 1, 358, 144, 112, 54, 59262, 4292, 23342},  // KP_bClr
    {5, 1, 3, 1, 1, 10, 202, 112, 54, 59262, 8584, 23342},  // KP_b1
    {5, 1, 3, 1, 1, 126, 202, 112, 54, 59262, 8584, 23342},  // KP_b2
    {5, 1, 3, 1, 1, 242, 202, 112, 54, 59262, 8584, 23342},  // KP_b3
    {5, 1, 1, 1, 1, 358, 202, 112, 54, 59262, 4292, 23342},  // KP_bEsc
    {5, 1, 3, 1, 1, 10, 260, 112, 54, 59262, 8584, 23342},  // KP_b0
    {5, 1, 3, 1, 1, 126, 260, 112, 54, 59262, 8584, 23342},  // KP_bDot
    {5, 1, 3, 1, 1, 242, 260, 112, 54, 59262, 8584, 23342},  // KP_b00
    {5, 1, 1, 1, 1, 358, 260, 112, 54, 2146, 16112, 23342},  // KP_bOk
    {6, 0, 1, 0, 0, 66, 34, 348, 22, 59262, 6, 0},  // SES_tH
    {6, 0, 0, 1, 1, 66, 62, 112, 18, 2146, 64744, 0},  // SES_tP1
    {6, 0, 0, 1, 1, 184, 62, 112, 18, 36053, 8584, 0},  // SES_tP2
    {6, 0, 0, 1, 1, 302, 62, 112, 18, 36053, 8584, 0},  // SES_tP3
    {6, 0, 0, 0, 0, 66, 90, 348, 18, 36053, 6, 0},  // SES_tL1
    {6, 0, 3, 1, 0, 66, 112, 348, 34, 20062, 6, 0},  // SES_tL2
    {6, 0, 0, 0, 0, 66, 152, 348, 18, 36053, 6, 0},  // SES_tL3
    {6, 0, 0, 0, 0, 66, 174, 348, 18, 36053, 6, 0},  // SES_tL4
    {6, 2, 0, 0, 1, 66, 204, 348, 6, 64744, 8584, 0},  // SES_jT
    {6, 1, 1, 1, 1, 66, 222, 168, 40, 59262, 8584, 23342},  // SES_bNo
    {6, 1, 1, 1, 1, 246, 222, 168, 40, 2146, 16112, 23342},  // SES_bYes
    {7, 0, 0, 0, 0, 12, 206, 140, 16, 36053, 7, 0},  // ESTOP_tEsv1
    {7, 0, 0, 0, 0, 170, 206, 140, 16, 36053, 7, 0},  // ESTOP_tEsv2
    {7, 0, 0, 0, 0, 328, 206, 140, 16, 36053, 7, 0},  // ESTOP_tEsv3
    {7, 0, 0, 0, 0, 12, 262, 456, 16, 36053, 7, 0},  // ESTOP_tElog
};

static const nx_zone_t NX_ZONES[NXZ_COUNT] = {
    {0, 58, 177, 94, 18, 11, -1, 0},  // MAIN_tVs1
    {0, 58, 197, 94, 18, 12, -1, 0},  // MAIN_tIl1
    {0, 12, 237, 140, 22, 14, -1, 0},  // MAIN_bOut1
    {0, 216, 177, 94, 18, 20, -1, 0},  // MAIN_tVs2
    {0, 216, 197, 94, 18, 21, -1, 0},  // MAIN_tIl2
    {0, 170, 237, 140, 22, 23, -1, 0},  // MAIN_bOut2
    {0, 374, 177, 94, 18, 29, -1, 0},  // MAIN_tVs3
    {0, 374, 197, 94, 18, 30, -1, 0},  // MAIN_tIl3
    {0, 328, 237, 140, 22, 32, -1, 0},  // MAIN_bOut3
    {0, 96, 290, 96, 30, -1, 1, 0},  // MAIN_mNav1
    {0, 192, 290, 96, 30, -1, 2, 0},  // MAIN_mNav2
    {0, 288, 290, 96, 30, -1, 3, 0},  // MAIN_mNav3
    {0, 384, 290, 96, 30, -1, 4, 0},  // MAIN_mNav4
    {1, 8, 27, 40, 20, 39, -1, 0},  // KANAL_tT1
    {1, 52, 27, 40, 20, 40, -1, 0},  // KANAL_tT2
    {1, 96, 27, 40, 20, 41, -1, 0},  // KANAL_tT3
    {1, 12, 178, 58, 30, 47, -1, 0},  // KANAL_bM1
    {1, 74, 178, 58, 30, 48, -1, 0},  // KANAL_bM01
    {1, 136, 178, 58, 30, 49, -1, 0},  // KANAL_bP01
    {1, 198, 178, 58, 30, 50, -1, 0},  // KANAL_bP1
    {1, 12, 214, 118, 32, 51, -1, 0},  // KANAL_tKvs
    {1, 138, 214, 118, 32, 52, -1, 0},  // KANAL_tKil
    {1, 0, 290, 96, 30, -1, 0, 0},  // KANAL_mNav0
    {1, 192, 290, 96, 30, -1, 2, 0},  // KANAL_mNav2
    {1, 288, 290, 96, 30, -1, 3, 0},  // KANAL_mNav3
    {1, 384, 290, 96, 30, -1, 4, 0},  // KANAL_mNav4
    {2, 6, 27, 40, 18, 72, -1, 0},  // GRAFIK_tG1
    {2, 50, 27, 40, 18, 73, -1, 0},  // GRAFIK_tG2
    {2, 94, 27, 40, 18, 74, -1, 0},  // GRAFIK_tG3
    {2, 138, 27, 50, 18, 75, -1, 0},  // GRAFIK_tG4
    {2, 304, 27, 41, 18, 76, -1, 0},  // GRAFIK_tR1
    {2, 347, 27, 41, 18, 77, -1, 0},  // GRAFIK_tR2
    {2, 390, 27, 41, 18, 78, -1, 0},  // GRAFIK_tR3
    {2, 433, 27, 41, 18, 79, -1, 0},  // GRAFIK_tR4
    {2, 0, 290, 96, 30, -1, 0, 0},  // GRAFIK_mNav0
    {2, 96, 290, 96, 30, -1, 1, 0},  // GRAFIK_mNav1
    {2, 288, 290, 96, 30, -1, 3, 0},  // GRAFIK_mNav3
    {2, 384, 290, 96, 30, -1, 4, 0},  // GRAFIK_mNav4
    {3, 92, 54, 60, 22, 104, -1, 0},  // KORUMA_bOv1
    {3, 12, 80, 140, 26, 105, -1, 0},  // KORUMA_tOv1
    {3, 12, 126, 68, 22, 106, -1, 0},  // KORUMA_bCc1
    {3, 84, 126, 68, 22, 107, -1, 0},  // KORUMA_bKs1
    {3, 88, 150, 64, 18, 108, -1, 0},  // KORUMA_tDl1
    {3, 250, 54, 60, 22, 109, -1, 0},  // KORUMA_bOv2
    {3, 170, 80, 140, 26, 110, -1, 0},  // KORUMA_tOv2
    {3, 170, 126, 68, 22, 111, -1, 0},  // KORUMA_bCc2
    {3, 242, 126, 68, 22, 112, -1, 0},  // KORUMA_bKs2
    {3, 246, 150, 64, 18, 113, -1, 0},  // KORUMA_tDl2
    {3, 408, 54, 60, 22, 114, -1, 0},  // KORUMA_bOv3
    {3, 328, 80, 140, 26, 115, -1, 0},  // KORUMA_tOv3
    {3, 328, 126, 68, 22, 116, -1, 0},  // KORUMA_bCc3
    {3, 400, 126, 68, 22, 117, -1, 0},  // KORUMA_bKs3
    {3, 404, 150, 64, 18, 118, -1, 0},  // KORUMA_tDl3
    {3, 0, 290, 96, 30, -1, 0, 0},  // KORUMA_mNav0
    {3, 96, 290, 96, 30, -1, 1, 0},  // KORUMA_mNav1
    {3, 192, 290, 96, 30, -1, 2, 0},  // KORUMA_mNav2
    {3, 384, 290, 96, 30, -1, 4, 0},  // KORUMA_mNav4
    {4, 420, 52, 48, 22, 141, -1, 0},  // SISTEM_bV1
    {4, 420, 80, 48, 22, 142, -1, 0},  // SISTEM_bV2
    {4, 420, 108, 48, 22, 143, -1, 0},  // SISTEM_bV3
    {4, 0, 290, 96, 30, -1, 0, 0},  // SISTEM_mNav0
    {4, 96, 290, 96, 30, -1, 1, 0},  // SISTEM_mNav1
    {4, 192, 290, 96, 30, -1, 2, 0},  // SISTEM_mNav2
    {4, 288, 290, 96, 30, -1, 3, 0},  // SISTEM_mNav3
    {5, 10, 86, 112, 54, 149, -1, 55},  // KP_b7
    {5, 126, 86, 112, 54, 150, -1, 56},  // KP_b8
    {5, 242, 86, 112, 54, 151, -1, 57},  // KP_b9
    {5, 358, 86, 112, 54, 152, -1, 8},  // KP_bDel
    {5, 10, 144, 112, 54, 153, -1, 52},  // KP_b4
    {5, 126, 144, 112, 54, 154, -1, 53},  // KP_b5
    {5, 242, 144, 112, 54, 155, -1, 54},  // KP_b6
    {5, 358, 144, 112, 54, 156, -1, 127},  // KP_bClr
    {5, 10, 202, 112, 54, 157, -1, 49},  // KP_b1
    {5, 126, 202, 112, 54, 158, -1, 50},  // KP_b2
    {5, 242, 202, 112, 54, 159, -1, 51},  // KP_b3
    {5, 358, 202, 112, 54, 160, -1, 0},  // KP_bEsc
    {5, 10, 260, 112, 54, 161, -1, 48},  // KP_b0
    {5, 126, 260, 112, 54, 162, -1, 46},  // KP_bDot
    {5, 242, 260, 112, 54, 163, -1, 148},  // KP_b00
    {5, 358, 260, 112, 54, 164, -1, 0},  // KP_bOk
    {6, 66, 222, 168, 40, 174, -1, 0},  // SES_bNo
    {6, 246, 222, 168, 40, 175, -1, 0},  // SES_bYes
};

// Nextion'da elle eklenen TEK bileşen: grafik sayfasında dalga formu "s0" (id 1), 408x178 @ 35,49
#define NX_WAVE_ID 1
#define NX_WAVE_W 408
#define NX_WAVE_H 178
