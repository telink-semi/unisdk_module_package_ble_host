/********************************************************************************************************
 * @file    hasc_internal.h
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
#ifndef BLE_HAS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_HAS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

/***** HAS Client defines ******/
struct ble_has_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t hearing_aid_features_handle;
    uint16_t hearing_aid_preset_control_point_handle;
    uint16_t active_preset_handle;

    uint8_t hearing_aid_features;
    uint8_t active_preset;

    uint16_t conn_handle;
};

struct ble_has_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_has_client *p_has_client[BLE_HAS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_HAS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(has, uuid, characteristic)
#define BLE_HAS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(has, uuid, characteristic)
#define BLE_HAS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(has, uuid, characteristic)
#define BLE_HAS_DISC_INDICATE_CHAR(uuid, characteristic)       BLE_PRF_DISC_INDICATE_CHAR(has, uuid, characteristic)

#define BLE_FUNC_HAS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(has, HAS, characteristic)

#define BLE_FUNC_HAS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(has, HAS, characteristic)
#define BLE_FUNC_HAS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(has, HAS, characteristic)