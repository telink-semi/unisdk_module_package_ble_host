/********************************************************************************************************
 * @file    ots.h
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

#define OTS_L2CAP_SPSM 0x25

struct ble_ots_object_id {
    uint8_t object_id[6];
};

struct ble_ots_feature {
    uint32_t oacp_features;
    uint32_t olcp_features;
};

struct ble_ots_object_size {
    uint32_t current_size;
    uint32_t allocated_size;
};

struct __attribute__((packed)) ble_ots_utc {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
};

enum ble_ots_oacp_feature {
    BLE_OTS_OACP_FEATURE_OACP_CREATE_OPCODE_SUPPORTED = 0x00000001,
    BLE_OTS_OACP_FEATURE_OACP_DELETE_OPCODE_SUPPORTED = 0x00000002,
    BLE_OTS_OACP_FEATURE_OACP_CALCULATE_CHECKSUM_OPCODE_SUPPORTED = 0x00000004,
    BLE_OTS_OACP_FEATURE_OACP_EXECUTE_OPCODE_SUPPORTED = 0x00000008,
    BLE_OTS_OACP_FEATURE_OACP_READ_OPCODE_SUPPORTED = 0x00000010,
    BLE_OTS_OACP_FEATURE_OACP_WRITE_OPCODE_SUPPORTED = 0x00000020,
    BLE_OTS_OACP_FEATURE_APPENDING_ADD_DATA_TO_OBJECTS_SUPPORTED = 0x00000040,
    BLE_OTS_OACP_FEATURE_TRUNCATION_OF_OBJECTS_SUPPORTED = 0x00000080,
    BLE_OTS_OACP_FEATURE_PATCHING_OF_OBJECTS_SUPPORTED = 0x00000100,
    BLE_OTS_OACP_FEATURE_OACP_ABORT_OPCODE_SUPPORTED = 0x00000200,
};

enum ble_ots_olcp_feature {
    BLE_OTS_OLCP_FEATURE_OLCP_GO_TO_OPCODE_SUPPORTED = 0x00000001,
    BLE_OTS_OLCP_FEATURE_OLCP_ORDER_OPCODE_SUPPORTED = 0x00000002,
    BLE_OTS_OLCP_FEATURE_OLCP_REQUEST_NUMBER_OF_OBJECTS_OPCODE_SUPPORTED = 0x00000004,
    BLE_OTS_OLCP_FEATURE_OLCP_CLEAR_MARKING_OPCODE_SUPPORTED = 0x00000008,
};

enum ble_ots_object_properties {
    BLE_OTS_OBJECT_PROPERTIES_DELETE = 0x00000001,
    BLE_OTS_OBJECT_PROPERTIES_EXECUTE = 0x00000002,
    BLE_OTS_OBJECT_PROPERTIES_READ = 0x00000004,
    BLE_OTS_OBJECT_PROPERTIES_WRITE = 0x00000008,
    BLE_OTS_OBJECT_PROPERTIES_APPEND = 0x00000010,
    BLE_OTS_OBJECT_PROPERTIES_TRUNCATE = 0x00000020,
    BLE_OTS_OBJECT_PROPERTIES_PATCH = 0x00000040,
    BLE_OTS_OBJECT_PROPERTIES_MARK = 0x00000080,
};

enum ble_ots_filter {
    BLE_OTS_FILTER_NO_FILTER = 0x00,
    BLE_OTS_FILTER_NAME_STARTS_WITH = 0x01,
    BLE_OTS_FILTER_NAME_ENDS_WITH = 0x02,
    BLE_OTS_FILTER_NAME_CONTAINS = 0x03,
    BLE_OTS_FILTER_NAME_IS_EXACTLY = 0x04,
    BLE_OTS_FILTER_OBJECT_TYPE = 0x05,
    BLE_OTS_FILTER_CREATED_BETWEEN = 0x06,
    BLE_OTS_FILTER_MODIFIED_BETWEEN = 0x07,
    BLE_OTS_FILTER_CURRENT_SIZE_BETWEEN = 0x08,
    BLE_OTS_FILTER_ALLOCATED_SIZE_BETWEEN = 0x09,
    BLE_OTS_FILTER_MARKED_OBJECTS = 0x0A,
};

struct ble_ots_object_filter_hdr {
    enum ble_ots_filter filter;
} __attribute__((packed));

typedef struct __attribute__((packed))
{
    struct ble_ots_object_filter_hdr hdr;
} ble_ots_object_filter_no_filter_t, ble_ots_object_filter_marked_objects_t;

typedef struct __attribute__((packed))
{
    struct ble_ots_object_filter_hdr hdr;
    uint8_t data[0];
} ble_ots_object_filter_name_starts_with_t, ble_ots_object_filter_name_ends_with_t, ble_ots_object_filter_name_is_exactly_t, ble_ots_object_filter_name_contains_t;

typedef struct __attribute__((packed))
{
    struct ble_ots_object_filter_hdr hdr;
    struct att_uuid type;
} ble_ots_object_filter_object_type_t;

typedef struct __attribute__((packed))
{
    struct ble_ots_object_filter_hdr hdr;
    struct ble_ots_utc timestamp1;
    struct ble_ots_utc timestamp2;
} ble_ots_object_filter_created_between_t, ble_ots_object_filter_modified_between_t;

typedef struct __attribute__((packed))
{
    struct ble_ots_object_filter_hdr hdr;
    uint32_t size1;
    uint32_t size2;
} ble_ots_object_filter_current_size_between_t, ble_ots_object_filter_allocated_size_between_t;

enum ble_ots_olcp_opcode {
    BLE_OTS_OLCP_OPCODE_FIRST = 0x01,
    BLE_OTS_OLCP_OPCODE_LAST = 0x02,
    BLE_OTS_OLCP_OPCODE_PREVIOUS = 0x03,
    BLE_OTS_OLCP_OPCODE_NEXT = 0x04,
    BLE_OTS_OLCP_OPCODE_GOTO = 0x05,
    BLE_OTS_OLCP_OPCODE_ORDER = 0x06,
    BLE_OTS_OLCP_OPCODE_REQUEST_NUMBER_OF_OBJECTS = 0x07,
    BLE_OTS_OLCP_OPCODE_CLEAR_MARKING = 0x08,
    BLE_OTS_OLCP_OPCODE_RESPONSE = 0x70,
};

enum ble_ots_olcp_result_code {
    BLE_OTS_OLCP_RESULT_CODE_SUCCESS = 0x01,
    BLE_OTS_OLCP_RESULT_CODE_OP_CODE_NOT_SUPPORTED = 0x02,
    BLE_OTS_OLCP_RESULT_CODE_INVALID_PARAMETER = 0x03,
    BLE_OTS_OLCP_RESULT_CODE_OPERATION_FAILED = 0x04,
    BLE_OTS_OLCP_RESULT_CODE_OUT_OF_BOUNDS = 0x05,
    BLE_OTS_OLCP_RESULT_CODE_TOO_MANY_OBJECTS = 0x06,
    BLE_OTS_OLCP_RESULT_CODE_NO_OBJECT = 0x07,
    BLE_OTS_OLCP_RESULT_CODE_OBJECT_ID_NOT_FOUND = 0x08,
};

enum ble_ots_olcp_list_sort_order {
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_NAME_ASC = 0x01,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_TYPE_ASC = 0x02,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_CURRENT_SIZE_ASC = 0x03,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_FIRST_CREATED_TIMESTAMP_ASC = 0x04,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_LAST_MODIFIED_TIMESTAMP_ASC = 0x05,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_NAME_DESC = 0x11,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_TYPE_DESC = 0x12,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_CURRENT_SIZE_DESC = 0x13,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_FIRST_CREATED_TIMESTAMP_DESC = 0x14,
    BLE_OTS_OLCP_LIST_SORT_ORDER_BY_OBJECT_LAST_MODIFIED_TIMESTAMP_DESC = 0x15,
};

enum ble_ots_oacp_opcode {
    BLE_OTS_OACP_OPCODE_CREATE = 0x01,
    BLE_OTS_OACP_OPCODE_DELETE = 0x02,
    BLE_OTS_OACP_OPCODE_CALCULATE_CHECKSUM = 0x03,
    BLE_OTS_OACP_OPCODE_EXECUTE = 0x04,
    BLE_OTS_OACP_OPCODE_READ = 0x05,
    BLE_OTS_OACP_OPCODE_WRITE = 0x06,
    BLE_OTS_OACP_OPCODE_ABORT = 0x07,
    BLE_OTS_OACP_OPCODE_RESPONSE = 0x60,
};

enum ble_ots_oacp_result_code {
    BLE_OTS_OACP_RESULT_CODE_SUCCESS = 0x01,
    BLE_OTS_OACP_RESULT_CODE_OP_CODE_NOT_SUPPORTED = 0x02,
    BLE_OTS_OACP_RESULT_CODE_INVALID_PARAMETER = 0x03,
    BLE_OTS_OACP_RESULT_CODE_INSUFFICIENT_RESOURCES = 0x04,
    BLE_OTS_OACP_RESULT_CODE_INVALID_OBJECT = 0x05,
    BLE_OTS_OACP_RESULT_CODE_CHANNEL_UNAVAILABLE = 0x06,
    BLE_OTS_OACP_RESULT_CODE_UNSUPPORTED_TYPE = 0x07,
    BLE_OTS_OACP_RESULT_CODE_PROCEDURE_NOT_PEMITTED = 0x08,
    BLE_OTS_OACP_RESULT_CODE_OBJECT_LOCKED = 0x09,
    BLE_OTS_OACP_RESULT_CODE_OPERATION_FAILED = 0x0A,
};

enum ble_ots_application_error_code {
    BLE_OTS_APPLICATION_ERROR_CODE_WRITE_REQUEST_REJECTED = 0x80,
    BLE_OTS_APPLICATION_ERROR_CODE_OBJECT_NOT_SELECTED = 0x81,
    BLE_OTS_APPLICATION_ERROR_CODE_CONCURRENCY_LIMIT_EXCEEDED = 0x82,
    BLE_OTS_APPLICATION_ERROR_CODE_OBJECT_NAME_ALREAD_EXISTS = 0x83,
};

typedef struct __attribute__((packed))
{
    uint8_t opcode; // ble_ots_olcp_opcode
} ble_ots_olcp_cmd_hdr_t;

typedef struct __attribute__((packed))
{
    ble_ots_olcp_cmd_hdr_t hdr;
} ble_ots_olcp_first_t, ble_ots_olcp_last_t, ble_ots_olcp_previous_t, ble_ots_olcp_next_t, ble_ots_olcp_request_number_of_objects_t, ble_ots_olcp_clear_marking_t;

typedef struct __attribute__((packed))
{
    ble_ots_olcp_cmd_hdr_t hdr;
    struct ble_ots_object_id id;
} ble_ots_olcp_goto_t;

typedef struct __attribute__((packed))
{
    ble_ots_olcp_cmd_hdr_t hdr;
    enum ble_ots_olcp_list_sort_order order;
} ble_ots_olcp_order_t;

typedef struct __attribute__((packed))
{
    uint8_t op_code;
    uint8_t requested_op_code;
    uint8_t result_code;
    uint8_t params[];
} ble_otsc_olcp_response_hdr_t;

typedef enum
{
    BLE_OTS_OACP_WRITE_MODE_TRUNCATE = 0x02,
} ble_ots_oacp_write_mode_t;

typedef struct __attribute__((packed))
{
    uint8_t opcode;
} ble_ots_oacp_cmd_hdr_t;

typedef struct __attribute__((packed))
{
    ble_ots_oacp_cmd_hdr_t hdr;
    uint16_t size;
    struct att_uuid type;
} ble_ots_oacp_create_t;

typedef struct __attribute__((packed))
{
    ble_ots_oacp_cmd_hdr_t hdr;
} ble_ots_oacp_delete_t, ble_ots_oacp_abort_t;

typedef struct __attribute__((packed))
{
    ble_ots_oacp_cmd_hdr_t hdr;
    uint32_t offset;
    uint32_t len;
} ble_ots_oacp_calculate_checksum_t, ble_ots_oacp_read_t;

typedef struct __attribute__((packed))
{
    ble_ots_oacp_cmd_hdr_t hdr;
    uint16_t len;
    uint8_t data[];
} ble_ots_oacp_execute_t;

typedef struct __attribute__((packed))
{
    ble_ots_oacp_cmd_hdr_t hdr;
    uint32_t offset;
    uint32_t len;
    uint8_t mode;
} ble_ots_oacp_write_t;

typedef struct __attribute__((packed))
{
    uint8_t op_code;
    uint8_t requested_op_code;
    uint8_t result_code;
    uint8_t params[];
} ble_otsc_oacp_response_hdr_t;