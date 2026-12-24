/********************************************************************************************************
 * @file    hass_internal.h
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

#ifndef PRESET_RECORDS_MAX_NUM
#define PRESET_RECORDS_MAX_NUM 10
#endif

typedef struct
{
    uint8_t                                    index;
    blc_has_ha_preset_record_properties_t properties;
} blt_has_server_preset_record_t;

typedef enum {
    PRESET_PROP_WRITABLE    = 0x01,
    PRESET_PROP_AVAILABLE   = 0x02
} blt_has_preset_prop_t;

struct ble_has_server
{
    uint16_t                             hearing_aid_feature_handle;
    uint16_t                             hearing_aid_feature_ccc_handle;
    uint16_t                             hearing_aid_preset_control_point_handle;
    uint16_t                             hearing_aid_preset_control_point_ccc_handle;
    uint16_t                             active_preset_index_handle;
    uint16_t                             active_preset_index_ccc_handle;
    uint16_t                             connHandles[PRF_CONNECT_MAX_COUNT];
    uint8_t                              feature;
    uint8_t                              activePreset;
    blt_has_server_preset_record_t *preset_records;
    uint8_t                              preset_records_num;
    const blc_hass_callbacks_t     *callbacks;
    uint8_t                              reserved[2];
};

typedef struct
{
    struct ble_prf_server_process   prf_process;
    struct ble_has_server hasServer;
} blc_has_server_control_t;

//server
#define BLE_HAS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(has, HAS, characteristic)
#define BLE_HAS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(has, characteristic, uuid)