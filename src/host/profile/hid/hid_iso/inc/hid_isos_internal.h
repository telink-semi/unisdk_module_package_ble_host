/********************************************************************************************************
 * @file    hid_isos_internal.h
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
struct hid_iso_hybrid_mode_iso_report_enable {
    uint8_t index : 3;
    uint8_t rfu : 3;
    uint8_t confirmation_enable : 1;
    uint8_t repetition_enable : 1;
} __attribute__((packed));

struct hybrid_mode_ull_reports {
    uint8_t report_id;               //0 mean the end.
    struct {                          //additional_info
        uint8_t report_type : 1; //0x00:Input,   0x01:Output
        uint8_t confirmation_supp : 1;
        uint8_t repetition_supp : 1;
        uint8_t rfu : 5;
    };
} __attribute__((packed));

struct ble_hid_iso_operation_mode_default_mode_value_format {
    uint8_t opcode;
    uint8_t parameters[0];
}__attribute__((packed));

struct ble_hid_iso_operation_mode_hybrid_mode_value_format {
    uint8_t opcode; //ble_hid_iso_opcode_enum
    uint8_t CIG_ID;
    uint8_t CIS_ID;
    union hid_iso_supp_report_intervals suppInterval;
    uint8_t max_sdu_size_for_input;
    uint8_t max_sdu_size_for_output;
    struct hid_iso_hybrid_mode_iso_report_enable indices[HID_ISO_HYBRID_MODE_ULL_REPORT_ENABLE_COUNT];
}__attribute__((packed));

#define HID_ISO_SELECT_HYBRID_MODE_MAX_ENABLE_SIZE   (sizeof(struct hid_iso_hybrid_mode_iso_report_enable) * HID_ISO_HYBRID_MODE_ULL_REPORT_ENABLE_COUNT)
#define HID_ISO_SELECT_HYBRID_MODE_HEAD_SIZE \
    (sizeof(struct ble_hid_iso_operation_mode_hybrid_mode_value_format) \
    - HID_ISO_SELECT_HYBRID_MODE_MAX_ENABLE_SIZE)

struct hid_iso_properties {

    uint8_t device_mode_change_supp : 1;
    uint8_t feature_RFU : 7;
    union hid_iso_supp_report_intervals supp_interval;
    uint8_t max_sdu_size_for_input;
    uint8_t prefer_sdu_size_for_input;
    uint8_t max_sdu_size_for_output;
    uint8_t prefer_sdu_size_for_output;

    struct hybrid_mode_ull_reports reports[HID_ISO_HYBRID_MODE_ULL_REPORT_COUNT];
} __attribute__((packed));

#define HID_ISO_PROPERTIES_MAX_SUPPORT_REPORT_SIZE   (sizeof(struct hybrid_mode_ull_reports) * HID_ISO_HYBRID_MODE_ULL_REPORT_COUNT)
#define HID_ISO_PROPERTIES_HEAD_SIZE \
    (sizeof(struct hid_iso_properties) \
    - HID_ISO_PROPERTIES_MAX_SUPPORT_REPORT_SIZE)

union hid_iso_operation_mode {
    uint8_t opcode;
    struct ble_hid_iso_operation_mode_default_mode_value_format default_mode_value;
    struct ble_hid_iso_operation_mode_hybrid_mode_value_format hybrid_mode_value;
};

struct ble_hid_iso_server {
    // Handle definitions
    uint16_t properties_handle;
    uint16_t operation_mode_handle;
    uint16_t operation_mode_ccc_handle;
    // characteristic value
    uint8_t properties_reports_cnt;
    struct hid_iso_properties properties;

    union hid_iso_operation_mode operation_mode;
    uint8_t peer_indices_cnt;
    uint8_t current_operation_mode;
    uint16_t operation_mode_ccc;

    uint8_t *sdu_for_input;
};

enum ble_hid_iso_opcode_enum {
    OPCODE_SELECT_HYBRID_MODE = 0x01,
    OPCODE_SELECT_DEFAULT_MODE,
};

enum {
    HID_ISO_ERR_OPCODE_OUTSIDE_RANGE = 0x81,
    HID_ISO_ERR_DEVICE_ALREADY_IN_REQUESTED_STATE = 0x82,
    HID_ISO_ERR_UNSUPPORTED_FEATURE = 0x83,
};


struct ble_hid_iso_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_hid_iso_server hid_iso_server;
};

int ble_hid_isos_check_operation_mode_param(union hid_iso_supp_report_intervals         report_interval,
    struct hid_iso_hybrid_mode_iso_report_enable *hybridModeReport,
    uint8_t                                      hybridModeReportSize);