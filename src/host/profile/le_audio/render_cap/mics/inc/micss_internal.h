/********************************************************************************************************
 * @file    micss_internal.h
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
/***** MICS Server defines *****/

typedef enum blt_mics_error_code {
    MICS_ERRCODE_MUTE_DISABLED = 0x80,
} blt_mics_error_code_t;

struct ble_mics_server {
    /* Characteristic value handle */
    uint16_t mute_handle;
    uint16_t mute_ccc_handle;

    uint8_t mute;
    uint8_t aics_server_count;
    uint8_t index_temp;

    struct ble_aics_server *aics_servers[BLE_MICS_MAX_INCLUDE_AICS_SERVERS];
};

struct ble_mics_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_mics_server mics_server;
};

#define BLE_MICS_SERVER_INIT_HANDLE_WITH_CCC(characteristic)    BLE_PRF_SERVER_INIT_HANDLE_WITH_CCC(mics, MICS, characteristic)
#define BLE_MICS_SERVER_FIND_CHAR(characteristic, uuid)         BLE_PRF_SERVER_FIND_CHAR(mics, characteristic, uuid)

struct ble_mics_server *ble_micss_get_server_env(void);