/********************************************************************************************************
 * @file    aicss.h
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
#pragma once

#include "aics.h"

struct ble_aicss_register_param {
    blt_aics_audio_input_state_t audio_input_state;
    blt_aics_gain_setting_prop_t gain_prop;
    blt_aics_audio_input_type_t audio_input_type;
    blt_aics_audio_input_status_t audio_input_status;
    const char *audio_input_desc;
};

void ble_aicss_update_audio_description_all(uint16_t conn_handle, char *desc, uint16_t desc_len);
void ble_aicss_set_gain_all(uint16_t conn_handle, int8_t gain);
void ble_aicss_set_mute_all(uint16_t conn_handle, blt_aics_mute_t mute);
void ble_aicss_set_mode_all(uint16_t conn_handle, blt_aics_gain_mode_t mode);
