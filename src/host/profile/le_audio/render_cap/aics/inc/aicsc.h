/********************************************************************************************************
 * @file    aicsc.h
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
#include "aics.h"

enum ble_aicsc_event_id {
    AICSC_EVT_ID_CHANGED_AUDIO_INPUT_STATE = 0x20,
    AICSC_EVT_ID_CHANGED_AUDIO_INPUT_STATUS,
    AICSC_EVT_ID_CHANGED_AUDIO_INPUT_DESCRIPTION
};

struct ble_aicsc_audio_input_state_changed_event {
    int8_t gain_setting;
    blt_aics_mute_t mute : 8;
    blt_aics_gain_mode_t gain_mode : 8;
};

struct ble_aicsc_audio_input_status_changed_event {
    blt_aics_audio_input_status_t audio_input_status;
};

struct ble_aicsc_audio_output_description_changed_event {
    uint8_t *audio_input_desc;
    uint8_t audio_input_desc_len;
};

/**
 *   @brief AICS Client Read audio input state.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_aicsc_read_audio_input_state(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief AICS Client Read gain setting properties.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_aicsc_read_gain_setting_props(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief AICS Client Read audio input type.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_aicsc_read_audio_input_type(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief AICS Client Read audio input status.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_aicsc_read_audio_input_status(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief AICS Client Read audio input description.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_aicsc_read_audio_input_desc(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief AICS Client Write set gain setting.
 *
 *   @param[in] conn_handle     Connection handle to the peer device.
 *   @param[in] gain_setting    Gain setting.
 *
 *   @return BLE_HOST_ERR_SUCC if write operation is successful, otherwise error code.
 */
int ble_aicsc_write_set_gain_setting(uint16_t conn_handle, int8_t gain_setting);

/**
 *   @brief AICS Client Write unmute.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *
 *   @return BLE_HOST_ERR_SUCC if write operation is successful, otherwise error code.
 */
int ble_aicsc_write_unmute(uint16_t conn_handle);

/**
 *   @brief AICS Client Write mute.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *
 *   @return BLE_HOST_ERR_SUCC if write operation is successful, otherwise error code.
 */
int ble_aicsc_write_mute(uint16_t conn_handle);

/**
 *   @brief AICS Client Write set manual gain mode.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *
 *   @return BLE_HOST_ERR_SUCC if write operation is successful, otherwise error code.
 */
int ble_aicsc_write_set_manual_gain_mode(uint16_t conn_handle);

/**
 *   @brief AICS Client Write set automatic gain mode.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *
 *   @return BLE_HOST_ERR_SUCC if write operation is successful, otherwise error code.
 */
int ble_aicsc_write_set_automatic_gain_mode(uint16_t conn_handle);
