/********************************************************************************************************
 * @file    lea_broadcast_sink.h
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
#pragma once

struct lea_broadcast_sink_param {
    const char *device_name;
    uint8_t volume;   /** < range  0-255. */
};

typedef struct __attribute__((packed)) {
    struct ltv_data ltv;
    uint16_t        bassUuid;
} blc_adv_broadcastSink_t;

typedef void (*lea_broadcast_sink_operate_callback)(void);

void lea_broadcast_sink_init(const struct lea_broadcast_sink_param *param);
void lea_broadcast_sink_start(void);
void lea_broadcast_sink_stop(lea_broadcast_sink_operate_callback callback);
void lea_broadcast_sink_stop_stream_open_adv(void);