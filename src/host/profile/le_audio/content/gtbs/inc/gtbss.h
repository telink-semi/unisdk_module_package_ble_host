/********************************************************************************************************
 * @file    gtbss.h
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
// GTBSS: Generic 

enum ble_gtbss_error_code {
    BLE_GTBSS_ERR_START = 0x80,
    BLE_GTBSS_ERR_INVALID_PARAM,
};

enum ble_gtbss_event_id {
    GTSS_EVENT_ID_WRITE_BEARER_SIGNAL_STRENGTH_REPORTING_INTERVAL,
    GTSS_EVENT_ID_WRITE_CALL_CONTROL_POINT,
};

struct ble_gtbss_register_param {
};

struct ble_gtbs_control_point_result {
    uint8_t opcode;
    uint8_t call_index;
    uint8_t result_code;
};

typedef gatts_notify_callback ble_gtbss_notify_cb;

typedef void (*ble_gtbss_event_callback)(uint16_t conn_handle, enum ble_gtbss_event_id event_id, const void *event_msg);

/**
 *   @brief Register the Generic Media Control Service server control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the GMCSS module.
 *
 *   @return None.
 */
void ble_lea_register_GTBS_control_server(const struct ble_gtbss_register_param *param);

/**
 *   @brief Set the event callback for the Generic Media Control Service server control.
 *
 *   @param[in] callback Pointer to the callback function.
 *
 *   @return None.
 *
 */
void ble_lea_register_GTBS_event_callback(ble_gtbss_event_callback callback);

int ble_gtbss_set_bearer_provider_name(uint8_t *name, uint16_t name_length);
int ble_gtbss_notify_bearer_provider_name(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_bearer_uniform_caller_identifier(uint8_t *identifier, uint16_t identifier_length);

int ble_gtbss_set_bearer_technology(enum blc_gtbs_bearer_technology technology);
int ble_gtbss_notify_bearer_technology(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_bearer_uri_schemes_supported_list(struct blc_gtbs_uri_scheme *list, uint8_t length);
int ble_gtbss_notify_bearer_uri_schemes_supported_list(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_bearer_signal_strength(uint8_t strength);
int ble_gtbss_notify_bearer_signal_strength(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_bearer_signal_strength_reporting_intervla(uint8_t interval);

int ble_gtbss_set_bearer_list_current_calls(struct blc_gtbs_current_call *list, uint8_t list_length);
int ble_gtbss_notify_bearer_list_current_calls(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_ccid(uint8_t ccid);

int ble_gtbss_set_status_flags(union blc_gtbs_status_flags flags);
int ble_gtbss_notify_status_flags(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_incoming_call_target_bearer_uri(uint8_t call_index, uint8_t *uri, uint16_t uri_length);
int ble_gtbss_notify_incoming_call_target_bearer_uri(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_call_state(struct blc_gtbs_call_state *call_state, uint8_t num_call_states);
int ble_gtbss_notify_call_state(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_notify_control_point(uint16_t conn_handle, struct ble_gtbs_control_point_result *result, ble_gtbss_notify_cb cb);

int ble_gtbss_set_call_control_point_optional_opcodes(union blc_gtbs_call_control_point_optional_opcodes optional_opcodes);

int ble_gtbss_notify_termination_reason(uint16_t conn_handle, uint8_t call_index, enum blc_gtbs_term_reason reason, ble_gtbss_notify_cb cb);

int ble_gtbss_set_incoming_call(uint8_t call_index, const uint8_t *uri, uint16_t uriLen);
int ble_gtbss_notify_incoming_call(uint16_t conn_handle, ble_gtbss_notify_cb cb);

int ble_gtbss_set_call_friendly_name(uint8_t call_index, uint8_t *call_friendly_name, uint16_t name_length);
int ble_gtbss_notify_call_friendly_name(uint16_t conn_handle, ble_gtbss_notify_cb cb);