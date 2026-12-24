/********************************************************************************************************
 * @file    vocsc.h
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
enum ble_vocsc_event_id {
    VOCSC_EVT_ID_CHANGED_VOLUME_OFFSET_STATE = 0x10,
    VOCSC_EVT_ID_CHANGED_AUDIO_LOCATION,
    VOCSC_EVT_ID_CHANGED_AUDIO_OUTPUT_DESCRIPTION
};

struct ble_vocsc_volume_offset_state_changed_event {
    uint16_t volume_offset;
};

struct ble_vocsc_audio_location_changed_event {
    uint32_t audio_location;
};

struct ble_vocsc_audio_output_description_changed_event {
    uint8_t *audio_out_desc;
    uint8_t audio_out_desc_len;
};

/**
 *   @brief VOCS Client Read volume offset state.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_vocsc_read_volume_offset_state(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief VOCS Client Read audio location.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_vocsc_read_audio_location(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief VOCS Client Read audio output description.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] callback Callback function to be called when the read operation is complete.
 *
 *   @return BLE_HOST_ERR_SUCC if read operation is successful, otherwise error code.
 */
int ble_vocsc_read_audio_output_description(uint16_t conn_handle, prf_read_callback callback);

/**
 *   @brief VOCS Client Write set volume offset.
 *
 *   @param[in] conn_handle Connection handle to the peer device.
 *   @param[in] vol_offset  Volume offset.
 *
 *   @return BLE_HOST_ERR_SUCC if write operation is successful, otherwise error code.
 */
int ble_vocsc_write_set_volume_offset(uint16_t conn_handle, int16_t vol_offset);