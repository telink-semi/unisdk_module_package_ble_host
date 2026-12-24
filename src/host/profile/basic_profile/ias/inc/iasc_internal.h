/********************************************************************************************************
 * @file    iasc_internal.h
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
#ifndef BLE_IAS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_IAS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

/***** HIAS Client defines ******/
struct ble_ias_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t alert_level_handle;

    uint16_t conn_handle;
};

struct ble_ias_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_ias_client *p_ias_client[BLE_IAS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_FUNC_IAS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(ias, IAS, characteristic)
#define BLE_FUNC_IAS_DISC_CHAR(uuid, characteristic)         BLE_PRF_DISC_CHAR(ias, uuid, characteristic)