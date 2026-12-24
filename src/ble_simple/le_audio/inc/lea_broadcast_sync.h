/********************************************************************************************************
 * @file    lea_broadcast_sync.h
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

#ifndef FILTER_SOURCE_BROADCAST_NAME
    #define FILTER_SOURCE_BROADCAST_NAME    "tlk_lea_broadcast_source"
#endif
#ifndef FILTER_SOURCE_VENDOR_ID
    #define FILTER_SOURCE_VENDOR_ID         0x211
#endif
#ifndef FILTER_BY_VENDOR_ID
    #define FILTER_BY_VENDOR_ID             1
#endif

#ifndef LEA_SINK_BROADCAST_CODE
    #define LEA_SINK_BROADCAST_CODE         {0x00}
#endif

typedef void (*ble_bis_source_operate_callback)(void);
typedef void (*lea_broadcast_sync_operate_callback)(void);

void lea_broadcast_sync_init(void);
void lea_broadcast_sync_start(void);
void lea_broadcast_sync_stop(void);

