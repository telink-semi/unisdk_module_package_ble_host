/********************************************************************************************************
 * @file    basss_internal.h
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
/***** BASS Server defines *****/

#define BASS_SERVER_SOURCE_ID               0x0001
#define BASS_SERVER_SUPP_SUBGROUPS_COUNT    1

struct ble_bass_server {
    uint16_t control_point_handle; /** < Broadcast Audio Scan Control point handle */
    uint16_t recv_state_handle; /** < Broadcast receive state handle */
    uint16_t past_timer;    /** < Past timer, unit ms */
    uint16_t recv_state_len; /** < Length of broadcast receive state */

    uint16_t past_acl_conn_handle; /** < Past ACL connection handle */
    ble_host_sal_timer_handle_t past_timer_hdl;
    uint16_t acl_conn_handle; /** < ACL connection handle */

    union {
        uint8_t recv_state[0];
        uint8_t recv_state_buf[100];    // todo:
        struct bass_broadcast_receive_state_format recv_state_fmt;
    };

    bool pending_notif;
};

struct ble_bass_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_bass_server bass_server;
};

#define BLE_BASS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(bass, BASS, characteristic)
#define BLE_BASS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(bass, characteristic, uuid)
