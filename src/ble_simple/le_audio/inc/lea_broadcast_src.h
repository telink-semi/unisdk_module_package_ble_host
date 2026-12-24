/********************************************************************************************************
 * @file    lea_broadcast_src.h
 *
 * @brief   This is the header file for TLSR/TL
 *
 * @author  Bluetooth Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/

#define BIS_STREAM_8kHz_26oct       1
#define BIS_STREAM_8kHz_40oct       2
#define BIS_STREAM_16kHz_30oct      3
#define BIS_STREAM_16kHz_40oct      4
#define BIS_STREAM_24kHz_45oct      5
#define BIS_STREAM_24kHz_60oct      6
#define BIS_STREAM_32kHz_60oct      7
#define BIS_STREAM_32kHz_80oct      8
#define BIS_STREAM_44kHz_97oct      9
#define BIS_STREAM_44kHz_130oct     10
#define BIS_STREAM_48kHz_75oct      11
#define BIS_STREAM_48kHz_100oct     12
#define BIS_STREAM_48kHz_90oct      13
#define BIS_STREAM_48kHz_120oct     14
#define BIS_STREAM_48kHz_117oct     15
#define BIS_STREAM_48kHz_155oct     16

#ifndef BIS_STREAM_CONFIG
    #define BIS_STREAM_CONFIG       BIS_STREAM_16kHz_40oct
#endif

// BASE control
#if (BIS_STREAM_CONFIG == BIS_STREAM_8kHz_26oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_8_1(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_8_1"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_8kHz_40oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_8_2(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_8_2"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_16kHz_30oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_16_1(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_16_1"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_16kHz_40oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_16_2(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_16_2"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_24kHz_45oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_24_1(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_24_1"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_24kHz_60oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_24_2(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_24_2"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_32kHz_60oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_32_1(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_32_1"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_32kHz_80oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_32_2(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_32_2"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_44kHz_97oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_44_1(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_441_1"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_44kHz_130oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_44_2(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_441_2"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_48kHz_75oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_48_1(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_48_1"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_48kHz_100oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_48_2(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_48_2"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_48kHz_90oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_48_3(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_48_3"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_48kHz_120oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_48_4(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_48_4"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_48kHz_117oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_48_5(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_48_5"
#elif (BIS_STREAM_CONFIG == BIS_STREAM_48kHz_155oct)
#define AUDIO_PARAM_LC3_CFG LEA_CODEC_CFG_LC3_48_6(AUDIO_ALLOCATION)
#define LC3_CONFIG    "LC3_48_6"
#else
#error "not support BIS stream config"
#endif

typedef void (*lea_broadcast_source_operate_callback)(void);

typedef struct {
    uint8_t len;
    uint8_t type;
    uint8_t value[0];
} blc_adv_ltv_t;

typedef struct
{
    blc_adv_ltv_t   ltv;
    uint8_t         flags;
} blc_adv_flags_t;

typedef struct
{
    blc_adv_ltv_t   ltv;
    char            completeName[32];
} blc_adv_completeName_t;

typedef struct
{
    blc_adv_ltv_t   ltv;
    uint16_t        company_id;
    char            *config_name;
} blc_adv_manData_t;

typedef struct __attribute__((packed))
{
    blc_adv_ltv_t   ltv;
    uint8_t         list[20];
} blc_adv_incompleteList_t;

typedef struct __attribute__((packed))
{
    blc_adv_ltv_t   ltv;
    uint16_t        uuid;
    uint8_t         broadcast_id[3];
} blc_adv_bapSrcAnnouncement_t;

typedef struct __attribute__((packed))
{
    blc_adv_ltv_t   ltv;
    uint16_t        uuid;
    uint8_t         features;
    uint8_t         metadata_len;
    uint8_t         metadata[255];
} blc_adv_pbpSrcAnnouncement_t;

typedef struct __attribute__((packed))
{
    blc_adv_ltv_t   ltv;
    uint16_t        ascs_uuid;
    uint8_t         type;
    uint32_t        available_context;
    uint8_t         metadata_len;
    uint8_t         metadata[64];
} blc_adv_bapAnnouncement_t;

typedef struct
{
    blc_adv_ltv_t   ltv;
    uint16_t        cas_uuid;
    uint8_t         announcement_type;
} blc_adv_capAnnouncement_t;

void lea_broadcast_source_init(void);
void lea_broadcast_source_deinit(void);

bool lea_broadcast_source_close(lea_broadcast_source_operate_callback callback);
bool lea_broadcast_source_open(char *device_name, lea_broadcast_source_operate_callback callback);
