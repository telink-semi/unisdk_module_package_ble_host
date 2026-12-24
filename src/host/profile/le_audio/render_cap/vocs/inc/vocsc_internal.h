/********************************************************************************************************
 * @file    vocsc_internal.h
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

#ifndef BLE_VOCS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_VOCS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

#include "vocs.h"

 /***** VOCS Client defines ******/
struct ble_vocs_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t volume_offset_state_handle;            /** < Volume Offset State Characteristic value handle */
    uint16_t audio_location_handle;                 /** < Audio Location Characteristic value handle */
    uint16_t volume_offset_control_point_handle;    /** < Volume Offset Control Point Characteristic value handle */
    uint16_t audio_output_description_handle;       /** < Audio Output Description Characteristic value handle */

    uint16_t conn_handle;

    struct vocs_volume_offset_state volume_offset_state;
    uint32_t audio_location;
    uint16_t audio_output_description_len;
    char *audio_output_description;
};

#define BLE_VOCS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(vocs, uuid, characteristic)
#define BLE_VOCS_DISC_CHAR(uuid, characteristic)                BLE_PRF_DISC_CHAR(vocs, uuid, characteristic)

#define BLE_FUNC_VOCS_DISC_FOUND_CHAR(characteristic)           BLE_FUNC_PRF_DISC_FOUND_CHAR(vocs, VOCS, characteristic)
#define BLE_FUNC_VOCS_DISC_START_READ(characteristic)           BLE_FUNC_PRF_DISC_START_READ(vocs, VOCS, characteristic)
#define BLE_FUNC_VOCS_DISC_START_READ_FIX_LEN(characteristic)   BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(vocs, VOCS, characteristic)

#define BLE_VOCS_READ_ATTR_VALUE_FIX_LEN(characteristic)        BLE_PRF_READ_ATTR_VALUE_FIX_LEN(vocs, characteristic)
#define BLE_VOCS_READ_ATTR_VALUE_FLEX_LEN(characteristic)       BLE_PRF_READ_ATTR_VALUE_FLEX_LEN(vocs, characteristic)
