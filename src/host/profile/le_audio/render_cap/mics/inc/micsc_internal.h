/********************************************************************************************************
 * @file    micsc_internal.h
 *
 * @brief   This is the header file for TLSR/TL
 *
 * @author  Bluetooth Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd.
 *          All rights reserved.
 *
 *          The information contained herein is confidential property of Telink
 *          Semiconductor (Shanghai) Co., Ltd. and is available under the terms
 *          of Commercial License Agreement between Telink Semiconductor (Shanghai)
 *          Co., Ltd. and the licensee or the terms described here-in. This heading
 *          MUST NOT be removed from this file.
 *
 *          Licensee shall not delete, modify or alter (or permit any third party to delete, modify, or
 *          alter) any information contained herein in whole or in part except as expressly authorized
 *          by Telink semiconductor (shanghai) Co., Ltd. Otherwise, licensee shall be solely responsible
 *          for any claim to the extent arising out of or relating to such deletion(s), modification(s)
 *          or alteration(s).
 *
 *          Licensees are granted free, non-transferable use of the information in this
 *          file under Mutual Non-Disclosure Agreement. NO WARRANTY of ANY KIND is provided.
 *
 *******************************************************************************************************/
#ifndef BLE_MICS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_MICS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

#include "mics.h"

/***** MICS Client defines ******/
struct ble_mics_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t mute_handle;               /** < Volume State Characteristic value handle */

    uint16_t conn_handle;

    uint8_t mute;

    uint8_t aics_client_count;
    struct ble_aics_client *aics_client[BLE_MICS_MAX_INCLUDE_AICS_SERVERS];
};

struct ble_mics_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_mics_client *p_mics_client[BLE_MICS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_MICS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)     BLE_PRF_DISC_READ_NOTIFY_CHAR(mics, uuid, characteristic)
#define BLE_FUNC_MICS_DISC_FOUND_CHAR(characteristic)            BLE_FUNC_PRF_DISC_FOUND_CHAR(mics, MICS, characteristic)
#define BLE_FUNC_MICS_DISC_START_READ_FIX_LEN(characteristic)    BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(mics, MICS, characteristic)

struct ble_mics_client *ble_micsc_get_client_context(uint16_t conn_handle);
void ble_micsc_report_event(uint16_t conn_handle, uint8_t event_id, const void *event_msg);