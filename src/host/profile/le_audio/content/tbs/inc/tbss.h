/********************************************************************************************************
 * @file    tbss.h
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
// #include "../../gtbs/inc/gtbs.h"

 struct ble_tbss_server;

enum ble_tbss_event_id {
    BLE_TBSS_EVENT_ID_WRITE_BEARER_SIGNAL_STRENGTH_REPORTING_INTERVAL,
    BLE_TBSS_EVENT_ID_WRITE_CALL_CONTROL_POINT,
};

struct ble_tbss_register_param {
    bool bearer_signal_strength_supported : 1;
    bool incoming_call_target_bearer_uri_supported : 1;
    bool call_friendly_name_supported : 1;
};

struct ble_tbss_control_point_result {
    uint8_t opcode;
    uint8_t call_index;
    uint8_t result_code;
};

typedef void (*ble_tbss_notify_cb)(uint16_t conn_handle, void *server, uint16_t status);

typedef void (*ble_tbss_event_callback)(struct ble_tbss_server *server, uint16_t conn_handle, enum ble_tbss_event_id event_id, const void *event_msg);

void ble_lea_register_TBS_control_server(void);

struct ble_tbss_server *ble_lea_add_TBS_control_server(const struct ble_tbss_register_param *param);

void ble_lea_register_TBS_event_callback(ble_tbss_event_callback callback);

int ble_tbss_set_bearer_provider_name(struct ble_tbss_server *server, uint8_t *name, uint16_t name_length);
int ble_tbss_notify_bearer_provider_name(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_bearer_uniform_caller_identifier(struct ble_tbss_server *server, uint8_t *identifier, uint16_t identifier_length);
int ble_tbss_set_bearer_technology(struct ble_tbss_server *server, enum blc_gtbs_bearer_technology technology);
int ble_tbss_notify_bearer_technology(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_bearer_uri_schemes_supported_list(struct ble_tbss_server *server, struct blc_gtbs_uri_scheme *list, uint8_t length);
int ble_tbss_notify_bearer_uri_schemes_supported_list(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_bearer_signal_strength(struct ble_tbss_server *server, uint8_t strength);
int ble_tbss_notify_bearer_signal_strength(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_bearer_signal_strength_reporting_intervla(struct ble_tbss_server *server, uint8_t interval);
int ble_tbss_set_bearer_list_current_calls(struct ble_tbss_server *server, struct blc_gtbs_current_call *list, uint8_t list_length);
int ble_tbss_notify_bearer_list_current_calls(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_ccid(struct ble_tbss_server *server, uint8_t ccid);
int ble_tbss_set_status_flags(struct ble_tbss_server *server, union blc_gtbs_status_flags flags);
int ble_tbss_notify_status_flags(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_incoming_call_target_bearer_uri(struct ble_tbss_server *server, uint8_t call_index, uint8_t *uri, uint16_t uri_length);
int ble_tbss_notify_incoming_call_target_bearer_uri(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_call_state(struct ble_tbss_server *server, struct blc_gtbs_call_state *call_state, uint8_t num_call_states);
int ble_tbss_notify_call_state(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_notify_control_point(struct ble_tbss_server *server, uint16_t conn_handle, struct ble_tbss_control_point_result *result, ble_tbss_notify_cb cb);
int ble_tbss_set_call_control_point_optional_opcodes(struct ble_tbss_server *server, union blc_gtbs_call_control_point_optional_opcodes optional_opcodes);
int ble_tbss_notify_termination_reason(struct ble_tbss_server *server, uint16_t conn_handle, uint8_t call_index, enum blc_gtbs_term_reason reason, ble_tbss_notify_cb cb);
int ble_tbss_set_incoming_call(struct ble_tbss_server *server, uint8_t call_index, const uint8_t *uri, uint16_t uriLen);
int ble_tbss_notify_incoming_call(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);
int ble_tbss_set_call_friendly_name(struct ble_tbss_server *server, uint8_t call_index, uint8_t *call_friendly_name, uint16_t name_length);
int ble_tbss_notify_call_friendly_name(struct ble_tbss_server *server, uint16_t conn_handle, ble_tbss_notify_cb cb);

