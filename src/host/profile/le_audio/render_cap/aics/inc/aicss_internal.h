/********************************************************************************************************
 * @file    aicss_internal.h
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
#include "aicss.h"

#ifndef BLE_AICS_SERVER_SUPPORT_MAX_COUNT
#define BLE_AICS_SERVER_SUPPORT_MAX_COUNT        PRF_PERIPHERAL_MAX_COUNT
#endif

typedef enum blt_aics_read {
    AICS_READ_AUDIO_INPUT_STATE,
    AICS_READ_GAIN_SETTING_PROPERTIES,
    AICS_READ_AUDIO_INPUT_TYPE,
    AICS_READ_AUDIO_INPUT_STATUS,
    AICS_READ_AUDIO_INPUT_DESCRIPTION,
    AICS_READ_MAX
} blt_aics_read_t;

struct ble_aics_server {
    uint16_t start_handle;
    uint16_t end_handle;

    /* Characteristic value handles */
    uint16_t audio_input_state_handle;          /* Audio Input State char handle */
    uint16_t audio_input_state_ccc_handle;      /* Audio Input State CCC handle */
    uint16_t gain_setting_props_handle;         /* Gain Setting Properties char handle */
    uint16_t audio_input_type_handle;           /* Audio Input Type char handle */
    uint16_t audio_input_status_handle;         /* Audio Input Status char handle */
    uint16_t audio_input_status_ccc_handle;     /* Audio Input Status CCC handle */
    uint16_t audio_input_ctrl_handle;           /* Audio Input Control Point char handle */
    uint16_t audio_input_desc_handle;           /* Audio Input Description char handle */
    uint16_t audio_input_desc_ccc_handle;       /* Audio Input Description CCC handle */

    blt_aics_audio_input_state_t audio_input_state;   /* Audio Input State */
    blt_aics_gain_setting_prop_t gain_setting_props;  /* Gain Setting Properties */
    uint8_t audio_input_type;                         /* Audio Input Type */
    uint8_t audio_input_status;                       /* Audio Input Status */
    uint8_t audio_input_desc_len;                     /* Audio Input Description length */
    char *audio_input_desc;                           /* Audio Input Description */
};

extern const struct gatts_discover_char_info vcs_aicss_char[];
extern const struct gatts_discover_char_info mics_aicss_char[];

void ble_aicss_init(struct ble_aics_server *aics_server, const struct ble_aicss_register_param *param);

void ble_vcss_found_aics_service(uint8_t index, uint16_t start_handle, uint16_t end_handle, void *user_data);
void ble_micss_found_aics_service(uint8_t index, uint16_t start_handle, uint16_t end_handle, void *user_data);

#define BLE_VCS_AICS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_INC_SVC_HANDLE(vcs, VCS, aics, AICS, characteristic)
#define BLE_VCS_AICS_SERVER_INIT_HANDLE_CCC(characteristic) BLE_PRF_SERVER_INIT_INC_SVC_HANDLE_WITH_CCC(vcs, VCS, aics, AICS, characteristic)
#define BLE_VCS_AICS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_INC_SVC_FIND_CHAR(vcs, aics, characteristic, uuid)

#define BLE_MICS_AICS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_INC_SVC_HANDLE(mics, MICS, aics, AICS, characteristic)
#define BLE_MICS_AICS_SERVER_INIT_HANDLE_CCC(characteristic) BLE_PRF_SERVER_INIT_INC_SVC_HANDLE_WITH_CCC(mics, MICS, aics, AICS, characteristic)
#define BLE_MICS_AICS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_INC_SVC_FIND_CHAR(mics, aics, characteristic, uuid)
