/********************************************************************************************************
 * @file    gtbsc_internal.h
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

#define BLE_GTBS_CLIENT_SUPPORT_MAX_COUNT        PRF_PERIPHERAL_MAX_COUNT

#define BLE_GTBS_MAX_BEARER_PROVIDER_NAME_LEN    30

#define BLE_GTBS_MAX_BEARER_UCI_LEN              10
#define BLE_GTBS_MAX_BEARER_URI_SCHEMES_SUPPORTED_LIST_LEN 10

#define BLE_GTBS_MAX_CALL_URI_LEN               10
#define BLE_GTBS_MAX_CALL_FRIENDLY_NAME_LEN     20

#define BLE_GTBS_MAX_CALLS_COUNT                2

struct tbs_bearer_list_current_calls {
    uint8_t length;
    uint8_t call_index;
    uint8_t call_state;
    uint8_t call_flags;
    uint8_t uri[BLE_GTBS_MAX_CALL_URI_LEN];
};

struct tbs_status_flags {
    uint16_t inband_ringtone : 1;
    uint16_t silent_mode : 1;
    uint16_t rfu : 14;
};

struct tbs_incoming_call_target_bearer_uri {
    uint8_t call_index;
    uint8_t uri[BLE_GTBS_MAX_CALL_URI_LEN];
};

struct tbs_call_state {
    uint8_t call_index;
    uint8_t state;
    struct {
        uint8_t incoming_outgoing : 1;
        uint8_t information_withheld_by_server : 1;
        uint8_t information_withheld_by_network : 1;
        uint8_t rfu : 5;
    };
};

struct tbs_call_control_point_optional_opcodes {
    uint16_t local_hold : 1;    /** < Local Hold and Local Retrieve Call Control Point Opcodes not supported */
    uint16_t join : 1;          /** < Join Call Control Point Opcode not supported */
    uint16_t rfu : 14;
};

struct tbs_termination_reason {
    uint8_t call_index;
    uint8_t reason;
};

struct tbs_incoming_call {
    uint8_t call_index;
    uint8_t uri[BLE_GTBS_MAX_CALL_URI_LEN];
};

struct tbs_friendly_name {
    uint8_t call_index;
    uint8_t name[BLE_GTBS_MAX_CALL_FRIENDLY_NAME_LEN];
};

/***** GTBS Client defines ******/
struct ble_gtbs_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    // delete bearer.
    uint16_t bearer_provider_name_handle;   /** < Bearer Provider Name handle */
    uint16_t bearer_uci_handle;             /** < Bearer Uniform Caller Identifier handle */
    uint16_t bearer_technology_handle;      /** < Bearer Technology handle */
    uint16_t bearer_uri_schemes_supported_list_handle; /** < Bearer URI Schemes Supported List handle */
    uint16_t bearer_signal_strength_handle; /** < Bearer Signal Strength handle */
    uint16_t bearer_signal_strength_reporting_interval_handle; /** < Bearer Signal Strength Reporting Interval handle */
    uint16_t bearer_list_current_calls_handle; /** < Bearer List Current Calls handle */
    uint16_t content_control_id_handle;     /** < Content Control ID handle */
    uint16_t status_flags_handle;           /** < Status Flags handle */
    uint16_t incoming_call_target_bearer_uri_handle; /** < Incoming Call Target Bearer URI handle */
    uint16_t call_state_handle;            /** < Call State handle */
    uint16_t call_control_point_handle;     /** < Call Control Point handle */
    uint16_t call_control_point_optional_opcodes_handle; /** < Call Control Point Optional Opcodes handle */
    uint16_t termination_reason_handle;     /** < Termination Reason handle */
    uint16_t incoming_call_handle;          /** < Incoming Call handle */
    uint16_t call_friendly_name_handle;     /** < Call Friendly Name handle */

    uint16_t conn_handle;

    uint16_t bearer_provider_name_len;
    uint8_t bearer_provider_name[BLE_GTBS_MAX_BEARER_PROVIDER_NAME_LEN];

    uint16_t bearer_uci_len;
    uint8_t bearer_uci[BLE_GTBS_MAX_BEARER_UCI_LEN];

    uint8_t bearer_technology;
    uint16_t bearer_uri_schemes_supported_list_len;
    uint8_t bearer_uri_schemes_supported_list[BLE_GTBS_MAX_BEARER_URI_SCHEMES_SUPPORTED_LIST_LEN];

    uint8_t bearer_signal_strength;
    uint8_t bearer_signal_strength_reporting_interval;

    uint16_t bearer_list_current_calls_len;
    struct tbs_bearer_list_current_calls bearer_list_current_calls[BLE_GTBS_MAX_CALLS_COUNT];

    uint16_t content_control_id;           /** < Content Control ID */
    struct tbs_status_flags status_flags;   /** < Status Flags */

    uint16_t incoming_call_target_bearer_uri_len;
    struct  tbs_incoming_call_target_bearer_uri incoming_call_target_bearer_uri;

    uint16_t call_state_len;
    struct tbs_call_state call_state[BLE_GTBS_MAX_CALLS_COUNT];

    struct tbs_call_control_point_optional_opcodes call_control_point_optional_opcodes;

    uint16_t termination_reason_len;
    struct tbs_termination_reason termination_reason[BLE_GTBS_MAX_CALLS_COUNT];

    uint16_t incoming_call_len;
    struct tbs_incoming_call incoming_call[BLE_GTBS_MAX_CALLS_COUNT];

    uint16_t call_friendly_name_len;
    struct tbs_friendly_name call_friendly_name[BLE_GTBS_MAX_CALLS_COUNT];
};

struct ble_gtbs_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_gtbs_client *p_gtbs_client[BLE_GTBS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_GTBS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(gtbs, uuid, characteristic)
#define BLE_GTBS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(gtbs, uuid, characteristic)
#define BLE_GTBS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(gtbs, uuid, characteristic)

#define BLE_FUNC_GTBS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(gtbs, GTBS, characteristic)

#define BLE_FUNC_GTBS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(gtbs, GTBS, characteristic)
#define BLE_FUNC_GTBS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(gtbs, GTBS, characteristic)

