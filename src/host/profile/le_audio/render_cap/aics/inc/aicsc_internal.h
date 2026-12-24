/********************************************************************************************************
 * @file    aicsc_internal.h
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
#ifndef BLE_AICS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_AICS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

#include "aics.h"

 /***** AICS Client defines ******/
struct ble_aics_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handles */
    uint16_t audio_input_state_handle;          /* Audio Input State char handle */
    uint16_t gain_setting_props_handle;         /* Gain Setting Properties char handle */
    uint16_t audio_input_type_handle;           /* Audio Input Type char handle */
    uint16_t audio_input_status_handle;         /* Audio Input Status char handle */
    uint16_t audio_input_ctrl_handle;           /* Audio Input Control Point char handle */
    uint16_t audio_input_desc_handle;           /* Audio Input Description char handle */

    uint16_t conn_handle;
    uint16_t res;

    blt_aics_audio_input_state_t audio_input_state;   /* Audio Input State */
    blt_aics_gain_setting_prop_t gain_setting_props;  /* Gain Setting Properties */
    uint8_t audio_input_type;                         /* Audio Input Type */
    uint8_t audio_input_status;                       /* Audio Input Status */
    uint16_t audio_input_desc_len;                    /* Audio Input Description length */
    char *audio_input_desc;                           /* Audio Input Description */
};

#define BLE_AICS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(aics, uuid, characteristic)
#define BLE_AICS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(aics, uuid, characteristic)
#define BLE_AICS_DISC_CHAR(uuid, characteristic)                BLE_PRF_DISC_CHAR(aics, uuid, characteristic)

#define BLE_FUNC_AICS_DISC_FOUND_CHAR(characteristic)           BLE_FUNC_PRF_DISC_FOUND_CHAR(aics, AICS, characteristic)
#define BLE_FUNC_AICS_DISC_START_READ(characteristic)           BLE_FUNC_PRF_DISC_START_READ(aics, AICS, characteristic)
#define BLE_FUNC_AICS_DISC_START_READ_FIX_LEN(characteristic)   BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(aics, AICS, characteristic)

#define BLE_AICS_READ_ATTR_VALUE_FIX_LEN(characteristic)        BLE_PRF_READ_ATTR_VALUE_FIX_LEN(aics, characteristic)
#define BLE_AICS_READ_ATTR_VALUE_FLEX_LEN(characteristic)       BLE_PRF_READ_ATTR_VALUE_FLEX_LEN(aics, characteristic)