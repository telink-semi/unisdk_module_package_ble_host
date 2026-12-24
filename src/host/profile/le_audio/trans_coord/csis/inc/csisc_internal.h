/********************************************************************************************************
 * @file    csisc_internal.h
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
#ifndef BLE_CSIS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_CSIS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

/***** CSIS Client defines ******/
struct ble_csis_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t set_identity_resolving_key_handle;     /** < Set Identity Resolving Key characteristic value handle */
    uint16_t coordinated_set_size_handle;           /** < Coordinated Set Size characteristic value handle */
    uint16_t set_member_lock_handle;                /** < Set Member Lock characteristic value handle */
    uint16_t set_member_rank_handle;                /** < Set Member Rank characteristic value handle */

    uint16_t conn_handle;

    struct ble_csis_set_identity_resolving_key_value_format set_identity_resolving_key;
    uint8_t coordinated_set_size;
    uint8_t set_member_lock;
    uint8_t set_member_rank;
};

struct ble_csis_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_csis_client *p_csis_client[BLE_CSIS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_CSIS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(csis, uuid, characteristic)
#define BLE_CSIS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(csis, uuid, characteristic)
#define BLE_CSIS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(csis, uuid, characteristic)

#define BLE_FUNC_CSIS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(csis, CSIS, characteristic)

#define BLE_FUNC_CSIS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(csis, CSIS, characteristic)
#define BLE_FUNC_CSIS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(csis, CSIS, characteristic)