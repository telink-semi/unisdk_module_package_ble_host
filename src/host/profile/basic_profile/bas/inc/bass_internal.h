/********************************************************************************************************
 * @file    bass_internal.h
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
/***** BAS Server defines *****/

struct ble_bas_server {
    uint16_t battery_level_handle;
    uint16_t battery_power_state_handle;
    uint8_t battery_level;
    uint8_t battery_power_state;
};

struct ble_bas_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_bas_server bas_server;
};

//server
#define BLE_BAS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(bas, BAS, characteristic)
#define BLE_BAS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(bas, characteristic, uuid)

