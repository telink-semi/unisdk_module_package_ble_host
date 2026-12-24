/********************************************************************************************************
 * @file    csiss_internal.h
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

#define BLE_CSISS_DEFAULT_SET_MEMBER_LOCK_TIMEOUT 60 /** < 10 seconds */

struct ble_csis_server {
    uint16_t set_identity_resolving_key_handle;
    uint16_t coordinated_set_size_handle;
    uint16_t set_member_lock_handle;
    uint16_t set_member_rank_handle;
    uint16_t coordinated_set_name_handle;
    uint16_t set_member_lock_connect_handle;

    struct ble_csis_set_identity_resolving_key_value_format set_identity_resolving_key;
    struct ble_csis_set_identity_resolving_key_value_format set_identity_resolving_key_encrypted;
    uint8_t set_member_lock_timeout;    /** < unit 1s. */
    uint8_t coordinated_set_size;
    uint8_t set_member_lock;
    uint8_t set_member_rank;
    uint8_t coordinated_set_name_notify_enabled;
    uint16_t coordinated_set_name_len;
    const char *coordinated_set_name;

    uint32_t set_member_lock_smp_index;
    ble_host_sal_timer_handle_t lock_timer;
};

struct ble_csis_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_csis_server csis_server;
};
enum {
    BLT_CSIS_ERROR_CODE_LOCK_DENIED = 0x80, //The lock cannot be granted because the server is already locked.
    BLT_CSIS_ERROR_CODE_LOCK_RELEASE_NOT_ALLOWED = 0x81,
    BLT_CSIS_ERROR_CODE_INVALID_LOCK_VALUE = 0x82,
    BLT_CSIS_ERROR_CODE_OOB_SIRK_ONLY = 0x83,
    BLT_CSIS_ERROR_CODE_LOCK_ALREADY_GRANTED = 0x84, //The client that made the request is the current owner of the lock.
    BLT_CSIS_ERROR_CODE_VALUE_CHANGED_DURING_READ_LONG = 0x85,
};
/***** CSIS Server defines *****/

//server
#define BLE_CSIS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(csis, CSIS, characteristic)
#define BLE_CSIS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(csis, characteristic, uuid)

