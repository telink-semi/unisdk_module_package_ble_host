/********************************************************************************************************
 * @file    micss.h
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
// MICSS: Volume Control Service Server.

enum ble_micss_event_id {
    MICSS_EVT_ID_MUTE_CHANGED = 0x01,       /** < refer to 'struct micss_volume_state_changed_event' */
};

struct micss_mute_changed_event {
    blc_mics_mute_value_t mute;             /** < \sa blc_mics_mute_value_t */
};

typedef void (*ble_micss_event_callback)(uint16_t conn_handle, enum ble_micss_event_id event_id, void *event_data);

struct ble_micss_register_param {
    blc_mics_mute_value_t mute;
    const struct ble_aicss_register_param *aicss_param;   /** < Pointer to the AICSS register parameter */
};

/**
 *   @brief Register the Microphone Control Service server control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the MICSS module.
 *
 *   @return None.
 */
void ble_lea_register_MICS_control_server(const struct ble_micss_register_param *param);

/**
 *   @brief Set the event callback for the Microphone Control Service server control.
 *
 *   @param[in] callback Pointer to the callback function.
 *
 *   @return None.
 *
 */
void ble_lea_register_MICS_event_callback(ble_micss_event_callback callback);

/**
 *   @brief Set the mute state of the MICSS.
 *
 *   @param[in] mute The new mute state.
 *
 *   @return True if set, false otherwise.
 */
bool ble_micss_set_mute(uint8_t mute);

/**
 *   @brief Update the Mute of the Microphone Control Service server.
 *
 *   @param[in] conn_handle Connection handle to identify the connection.
 *   @param[in] mute The new mute value.
 *
 *   @return BLE_HOST_ERR_SUCC if the update was successful, or an error code otherwise.
 *
 *   @note Even if the connection handle is invalid, the Mute State is still updated.
 */
int ble_micss_update_mute(uint16_t conn_handle, uint8_t mute);