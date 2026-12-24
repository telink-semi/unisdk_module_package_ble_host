/********************************************************************************************************
 * @file    eslsc.h
 *
 * @brief   This is the header file for TLSR/TL
 *
 * @author  Bluetooth Group
 * @date    2026
 *
 * @par     Copyright (c) 2026, Telink Semiconductor (Shanghai) Co., Ltd.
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
// ESLSC: Electronic Shelf Label Service Client.

enum ble_eslsc_event_id {
    BLE_ESLSC_EVENT_ID_CONTROL_POINT_RESPONSE,
};

struct ble_eslsc_control_point_response_event {
    ble_esls_control_point_response_hdr_t rsp[0];
};

typedef void (*ble_eslsc_event_callback)(uint16_t conn_handle, enum ble_eslsc_event_id event_id, const void *event_msg, uint16_t length);

struct ble_eslsc_register_param {
};

#define BLE_ESLSC_INITIAL_PARAMS   NULL

/**
 *   @brief Register the battery service client control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the BASC module.
 *
 *   @return None.
 */
void ble_esl_register_ESLS_control_client(const struct ble_eslsc_register_param *param);

/**
 *   @brief Register the event callback function for the battery service client control.
 *
 *   @param[in] event_callback Pointer to the callback function to be called when an event occurs.
 *
 *   @return None.
 */
void ble_esl_register_ESLS_client_event_callback(ble_eslsc_event_callback event_callback);

int ble_eslsc_read_display_information(uint16_t conn_handle, prf_read_callback callback);

int ble_eslsc_read_sensor_information(uint16_t conn_handle, prf_read_callback callback);

int ble_eslsc_read_image_information(uint16_t conn_handle, prf_read_callback callback);

int ble_eslsc_read_led_information(uint16_t conn_handle, prf_read_callback callback);

int ble_eslsc_get_image_information(uint16_t conn_handle, uint8_t *image_information);

int ble_eslsc_get_display_information(uint16_t conn_handle, uint8_t *num_displays, struct ble_esls_display_data *displays);

int ble_eslsc_get_sensor_information(uint16_t conn_handle, uint16_t *num_sensors, struct ble_esls_sensor_information *sensors);

int ble_eslsc_get_led_information(uint16_t conn_handle, uint16_t *num_leds, struct ble_esls_led_information *leds);

int ble_eslsc_write_control_point(uint16_t conn_handle, ble_esls_control_point_command_hdr_t *command, prf_write_callback callback);

int ble_eslsc_write_control_point_no_response(uint16_t conn_handle, ble_esls_control_point_command_hdr_t *command);

int blc_eslsc_write_esl_address(uint16_t conn_handle, struct ble_esl_esl_address *esl_address, prf_write_callback callback);

int blc_eslsc_write_ap_sync_key_material(uint16_t conn_handle, struct ble_esl_key_material *key, prf_write_callback callback);

int blc_eslsc_write_esl_response_key_material(uint16_t conn_handle, struct ble_esl_key_material *key, prf_write_callback callback);

int blc_eslsc_write_esl_current_absolute_time(uint16_t conn_handle, uint32_t current_absolute_time, prf_write_callback callback);