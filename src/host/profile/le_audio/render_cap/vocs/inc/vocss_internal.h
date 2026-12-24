/********************************************************************************************************
 * @file    vocss_internal.h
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
//VOCSS:Volume Offset Control Service Server

#define VOCS_AUDIO_LOCATION_MASK        (0x0FFFFFFF)

#define MIN_VOLUME_OFFSET               (-255)
#define MAX_VOLUME_OFFSET               (255)

enum blt_vocs_error_code
{
    VOCS_ERRCODE_INVALID_CHANGE_COUNTER = 0x80,
    VOCS_ERRCODE_OPCODE_NOT_SUPPORTED   = 0x81,
    VOCS_ERRCODE_VALUE_OUT_OF_RANGE     = 0x82,
};

struct ble_vocs_server {
    uint16_t start_handle;
    uint16_t end_handle;

    uint16_t volume_offset_state_handle;
    uint16_t audio_location_handle;
    uint16_t volume_offset_control_point_handle;
    uint16_t audio_output_desc_handle;

    struct vocs_volume_offset_state volume_offset_state;
    uint32_t audio_location;   /** < refer to enum lea_location_flag */
    uint16_t audio_output_desc_len;
    char *audio_output_desc;
};

extern const struct gatts_discover_char_info vocss_char[];

void ble_vocss_init(struct ble_vocs_server *vocs_server, const struct ble_vocss_register_param *param);

void ble_vocss_found_service(uint8_t index, uint16_t start_handle, uint16_t end_handle, void *user_data);

#define BLE_VOCS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(vocs, VOCS, characteristic)
#define BLE_VOCS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(vocs, characteristic, uuid)
