/********************************************************************************************************
 * @file    vcss_internal.h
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
/***** VCS Server defines *****/

struct ble_vcs_server {
    /* Characteristic value handle */
    uint16_t volume_state_handle;
    uint16_t volume_control_point_handle;
    uint16_t volume_flags_handle;
    struct vcs_volume_state_format volume_state;
    struct vcs_volume_flags volume_flags;

    uint8_t  volume_step;
    uint8_t aics_server_count;
    uint8_t vocs_server_count;
    uint8_t index_temp;

    struct ble_aics_server *aics_servers[BLE_VCS_MAX_INCLUDE_AICS_SERVERS];
    struct ble_vocs_server *vocs_servers[BLE_VCS_MAX_INCLUDE_VOCS_SERVERS];
};

struct ble_vcs_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_vcs_server vcs_server;
};

#define BLE_VCS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(vcs, VCS, characteristic)
#define BLE_VCS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(vcs, characteristic, uuid)

struct ble_vcs_server *ble_vcss_get_server_env(void);