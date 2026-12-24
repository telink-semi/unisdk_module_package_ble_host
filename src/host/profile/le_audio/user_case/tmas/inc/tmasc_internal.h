/********************************************************************************************************
 * @file    tmasc_internal.h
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
#ifndef BLE_TMAS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_TMAS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

/***** TMAS Client defines ******/
struct ble_tmas_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t conn_handle;

    uint16_t tmap_role_handle;    /** < TAMP Role Handle */
    struct tmap_role_tag tmap_role;
};

struct ble_tmas_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_tmas_client *p_tmas_client[BLE_TMAS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_TMAS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(tmas, uuid, characteristic)

#define BLE_FUNC_TMAS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(tmas, TMAS, characteristic)

#define BLE_FUNC_TMAS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(tmas, TMAS, characteristic)
#define BLE_FUNC_TMAS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(tmas, TMAS, characteristic)