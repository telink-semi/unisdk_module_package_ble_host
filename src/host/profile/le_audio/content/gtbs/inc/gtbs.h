/********************************************************************************************************
 * @file    gtbs.h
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

#define BLC_GTBS_BEARER_SIGNAL_STRENGHT_UNAVAILABLE 255

 /* Bearer Technology */
enum blc_gtbs_bearer_technology
{
    BLC_GTBS_BEARER_TECHNOLOGY_3G    = 0x01,
    BLC_GTBS_BEARER_TECHNOLOGY_4G    = 0x02,
    BLC_GTBS_BEARER_TECHNOLOGY_LTE   = 0x03,
    BLC_GTBS_BEARER_TECHNOLOGY_WIFI  = 0x04,
    BLC_GTBS_BEARER_TECHNOLOGY_5G    = 0x05,
    BLC_GTBS_BEARER_TECHNOLOGY_GSM   = 0x06,
    BLC_GTBS_BEARER_TECHNOLOGY_CDMA  = 0x07,
    BLC_GTBS_BEARER_TECHNOLOGY_2G    = 0x08,
    BLC_GTBS_BEARER_TECHNOLOGY_WCDMA = 0x09,
    BLC_GTBS_BEARER_TECHNOLOGY_IP    = 0x0a,
};

enum blc_gtbs_term_reason {
    BLC_GTBS_TERM_REASON_URI_ERROR          = 0x00,
    BLC_GTBS_TERM_REASON_CALL_FAILED        = 0x01,
    BLC_GTBS_TERM_REASON_REMOTE_ENDED_CALL  = 0x02,
    BLC_GTBS_TERM_REASON_SERVER_ENDED_CALL  = 0x03,
    BLC_GTBS_TERM_REASON_LINE_BUSY          = 0x04,
    BLC_GTBS_TERM_REASON_NETWORK_CONGESTION = 0x05,
    BLC_GTBS_TERM_REASON_CLIENT_TERM_CALL   = 0x06,
    BLC_GTBS_TERM_REASON_NO_SERVICE         = 0x07,
    BLC_GTBS_TERM_REASON_NO_ANSWER          = 0x08,
    BLC_GTBS_TERM_REASON_UNSPECIFIED        = 0x09,
};

enum blc_gtbs_call_control_point_result_code {
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_SUCCESS                = 0x00,
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_OPCODE_NOT_SUPP        = 0x01,
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_OPERATION_NOT_POSSIBLE = 0x02,
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_INVALID_CALL_INDEX     = 0x03,
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_STATE_MISMATCH         = 0x04,
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_LACK_OF_RESOURCES      = 0x05,
    BLC_GTBS_CALL_CONTROL_POINT_RESULT_CODE_INVALID_OUTGOING_URI   = 0x06,
};

enum blc_gtbs_call_state_value {
    BLC_GTBS_CALL_STATE_VALUE_INCOMING = 0x00,
    BLC_GTBS_CALL_STATE_VALUE_DIALING = 0x01,
    BLC_GTBS_CALL_STATE_VALUE_ALERTING = 0x02,
    BLC_GTBS_CALL_STATE_VALUE_ACTIVE = 0x03,
    BLC_GTBS_CALL_STATE_VALUE_LOCALLY_HELD = 0x04,
    BLC_GTBS_CALL_STATE_VALUE_REMOTELY_HELD = 0x05,
    BLC_GTBS_CALL_STATE_VALUE_LOCALLY_AND_REMOTELY_HELD = 0x06,
};

enum blc_tbs_call_control_point_opcode {
    BLC_TBS_CALL_CONTROL_POINT_OPCODE_ACCEPT = 0x00,
    BLC_TBS_CALL_CONTROL_POINT_OPCODE_TERMINATE = 0x01,
    BLC_TBS_CALL_CONTROL_POINT_OPCODE_LOCAL_HOLD = 0x02,
    BLC_TBS_CALL_CONTROL_POINT_OPCODE_LOCAL_RETRIEVE = 0x03,
    BLC_TBS_CALL_CONTROL_POINT_OPCODE_ORIGINATE = 0x04,
    BLC_TBS_CALL_CONTROL_POINT_OPCODE_JOIN = 0x05,
};

enum ble_tbs_error_code {
    TBS_ERROR_CODE_VALUE_CHANGED_DURING_LONG_READ = 0x80,
};

struct blc_gtbs_uri_scheme {
    const uint8_t *uri;
    uint8_t uri_length;
};

struct blc_gtbs_call_state {
    uint8_t call_index;
    uint8_t state;
    union {
        uint8_t call_flags;
        struct {
            uint8_t outgoing : 1;
            uint8_t withheld_by_server : 1;
            uint8_t withheld_by_network : 1;
            uint8_t rfu : 5;
        };
    };
};

struct blc_gtbs_current_call {
    struct blc_gtbs_call_state state;
    struct blc_gtbs_uri_scheme uri;
};

union blc_gtbs_status_flags {
    uint16_t status_flags;
    struct {
        uint16_t inband_ringtone_enabled : 1;
        uint16_t silent_mode_enabled : 1;
        uint16_t rfu : 14;
    };
};

union blc_gtbs_call_control_point_optional_opcodes {
    uint16_t opcodes;
    struct {
        uint16_t local_hold_supported : 1;
        uint16_t join_supported : 1;
        uint16_t rfu : 14;
    };
};

struct gtbs_write_bearer_signal_strength_reporting_interval_event {
    uint8_t interval;
};

struct gtbs_write_call_control_point_hdr {
    enum blc_tbs_call_control_point_opcode opcode;
};

/*
 * BLC_TBS_CALL_CONTROL_POINT_OPCODE_ACCEPT
 * BLC_TBS_CALL_CONTROL_POINT_OPCODE_TERMINATE
 * BLC_TBS_CALL_CONTROL_POINT_OPCODE_LOCAL_HOLD
 * BLC_TBS_CALL_CONTROL_POINT_OPCODE_LOCAL_RETRIEVE
 */
struct gtbs_write_call_control_point_call_index {
    struct gtbs_write_call_control_point_hdr hdr;
    uint8_t call_index;
};

/*
 * BLC_TBS_CALL_CONTROL_POINT_OPCODE_ORIGINATE
 */
struct gtbs_write_call_control_point_originate {
    struct gtbs_write_call_control_point_hdr hdr;
    uint16_t uri_length;
    uint8_t uri[];
};

/*
 * BLC_TBS_CALL_CONTROL_POINT_OPCODE_JOIN
 */
struct gtbs_write_call_control_point_join {
    struct gtbs_write_call_control_point_hdr hdr;
    uint16_t call_indexes_num;
    uint8_t call_indexes[];
};