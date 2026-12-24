/********************************************************************************************************
 * @file    gtbss_internal.h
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
struct tbs_value_changed {
    union {
        uint8_t value;
        struct {
            uint8_t bearer_list_current_calls_changed : 1;
            uint8_t bearer_provider_name_changed : 1;
            uint8_t bearer_uri_schemes_supported_list_changed : 1;
            uint8_t call_friendly_name_changed : 1;
            uint8_t call_state_changed : 1;
            uint8_t incoming_call_changed : 1;
            uint8_t incoming_call_target_bearer_uri_changed : 1;
        };
    };
};

struct tbs_value_changed_conn {
    uint16_t conn_handle;
    uint8_t active;
    struct tbs_value_changed value_changed;
};

typedef void (*ble_gtbs_server_event_callback)(void *server, uint16_t conn_handle, const void *event_msg);

struct ble_gtbs_server {
    uint16_t bearer_provider_name_handle;
    uint16_t bearer_provider_name_ccc_handle;
    uint16_t brearer_uniform_caller_identifier_handle;
    uint16_t berarer_technology_handle;
    uint16_t berarer_technology_ccc_handle;
    uint16_t bearer_uri_schemes_supported_list_handle;
    uint16_t bearer_signal_strength_handle;
    uint16_t bearer_signal_strength_ccc_handle;
    uint16_t bearer_signal_strength_reporting_interval_handle;
    uint16_t bearer_list_current_calls_handle;
    uint16_t bearer_list_current_calls_ccc_handle;
    uint16_t content_control_id_handle;
    uint16_t status_flags_handle;
    uint16_t status_flags_ccc_handle;
    uint16_t incoming_call_target_bearer_uri_handle;
    uint16_t incoming_call_target_bearer_uri_ccc_handle;
    uint16_t call_state_handle;
    uint16_t call_state_ccc_handle;
    uint16_t call_control_point_handle;
    uint16_t call_control_point_ccc_handle;
    uint16_t call_control_point_optional_opcodes_handle;
    uint16_t termination_reason_handle;
    uint16_t termination_reason_ccc_handle;
    uint16_t incoming_call_handle;
    uint16_t incoming_call_ccc_handle;
    uint16_t call_friendly_name_handle;
    uint16_t call_friendly_name_ccc_handle;

    struct tbs_value_changed_conn value_changed[PRF_CONNECT_MAX_COUNT];

    uint8_t bearer_signal_strength;
    uint8_t bearer_signal_strength_reporting_interval;
    uint8_t ccid;
    uint8_t status_flags[sizeof(uint16_t)];
    uint8_t optional_opcodes[sizeof(uint16_t)];
    uint8_t bearer_technology;

    uint8_t *bearer_provider_name;
    uint16_t bearer_provider_name_length;

    uint8_t *bearer_uri_schemes_supported_list;
    uint16_t bearer_uri_schemes_supported_list_length;

    uint8_t *call_state;
    uint16_t call_state_length;

    uint8_t *current_calls;
    uint16_t current_calls_length;

    uint8_t *incoming_call_target_bearer_uri;
    uint16_t incoming_call_target_bearer_uri_length;

    uint8_t *incoming_call;
    uint16_t incoming_call_length;

    uint8_t *call_friendly_name;
    uint16_t call_friendly_name_length;

    uint8_t *uci;
    uint16_t uci_length;

    ble_gtbs_server_event_callback write_call_control_point_cb;
    ble_gtbs_server_event_callback write_bearer_signal_strength_reporting_interval;
};

struct ble_gtbs_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_gtbs_server gtbs_server;
};

#define BLE_GTBS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(gtbs, GTBS, characteristic)
#define BLE_GTBS_SERVER_INIT_HANDLE_CCC(characteristic) BLE_PRF_SERVER_INIT_HANDLE_WITH_CCC(gtbs, GTBS, characteristic)
#define BLE_GTBS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(gtbs, characteristic, uuid)

void ble_gtbss_server_discover_char(struct ble_gtbs_server *server, uint16_t start_handle);
int ble_gtbs_server_read_callback(struct ble_gtbs_server *server, uint16_t conn_handle, uint8_t opcode, uint16_t attr_handle, uint8_t **out_value, uint16_t *out_value_len);
int ble_gtbs_server_write_callback(struct ble_gtbs_server *server, uint16_t conn_handle, uint8_t opcode, uint16_t attr_handle, uint8_t *value, uint16_t value_len);
void ble_gtbs_server_connect(struct ble_gtbs_server *server, uint16_t conn_handle, enum prf_acl_state_change state);

int ble_gtbs_server_set_bearer_provider_name(struct ble_gtbs_server *server, uint8_t *name, uint16_t name_length);
int ble_gtbs_server_notify_bearer_provider_name(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_bearer_technology(struct ble_gtbs_server *server, enum blc_gtbs_bearer_technology technology);
int ble_gtbs_server_notify_bearer_technology(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_bearer_uri_schemes_supported_list(struct ble_gtbs_server *server, struct blc_gtbs_uri_scheme *list, uint8_t length);
int ble_gtbs_server_notify_bearer_uri_schemes_supported_list(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_call_state(struct ble_gtbs_server *server, struct blc_gtbs_call_state *call_state, uint8_t num_call_states);
int ble_gtbs_server_notify_call_state(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_notify_control_point_user_data(struct ble_gtbs_server *server, uint16_t conn_handle, uint8_t opcode, uint8_t call_index, uint8_t result_code,  void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_bearer_signal_strength(struct ble_gtbs_server *server, uint8_t signal_strength);
int ble_gtbs_server_notify_bearer_signal_strength(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_bearer_signal_strength_reporting_interval(struct ble_gtbs_server *server, uint8_t interval);

int ble_gtbs_server_set_ccid(struct ble_gtbs_server *server, uint8_t ccid);

int ble_gtbs_server_set_status_flags(struct ble_gtbs_server *server, union blc_gtbs_status_flags flags);
int ble_gtbs_server_notify_status_flags(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_call_control_point_optional_opcodes(struct ble_gtbs_server *server, union blc_gtbs_call_control_point_optional_opcodes optional_opcodes);

int ble_gtbs_server_set_bearer_list_current_calls(struct ble_gtbs_server *server, struct blc_gtbs_current_call *list, uint8_t list_length);
int ble_gtbs_server_notify_bearer_list_current_calls(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_incoming_call_target_bearer_uri(struct ble_gtbs_server *server, uint8_t call_index, uint8_t *uri, uint16_t uri_length);
int ble_gtbs_server_notify_incoming_call_target_bearer_uri(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_incoming_call(struct ble_gtbs_server *server, uint8_t call_index, const uint8_t *uri, uint16_t uri_length);
int ble_gtbs_server_notify_incoming_call(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_call_friendly_name(struct ble_gtbs_server *server, uint8_t call_index, uint8_t *call_friendly_name, uint16_t name_length);
int ble_gtbs_server_notify_call_friendly_name(struct ble_gtbs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_notify_termination_reason(struct ble_gtbs_server *server, uint8_t call_index, enum blc_gtbs_term_reason reason, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gtbs_server_set_bearer_uniform_caller_identifier(struct ble_gtbs_server *server, uint8_t *identifier, uint16_t identifier_length);