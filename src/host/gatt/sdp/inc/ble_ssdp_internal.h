/********************************************************************************************************
 * @file    ble_ssdp_internal.h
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

struct ble_host_gatt_ssdp_wait_service {
    STAILQ_ENTRY(ble_host_gatt_ssdp_wait_service) next;
    bool include_service;
    const void *list;
};

struct ble_host_gatt_disc_last_characteristic_info {
    union characteristic_properties properties;
    uint16_t handle;
    const struct gatt_ssdp_characteristic *characteristic;
};

struct ble_host_gatt_ssdp_disc_service {
    bool include_service;
    uint8_t found_service_count;
    uint16_t end_group_handle;
    struct ble_host_gatt_disc_last_characteristic_info last_char_info;

    union {
        const struct ble_host_gatt_ssdp_list *ssdp_list;
        const struct ble_gatt_ssdp_no_include_list *no_include_list;
        const void *list;
    };
    SLIST_HEAD(, ble_host_gatt_ssdp_message) message_list;
};

/** @brief GATT request message queue */
struct ble_host_gatt_ssdp_context {
    uint16_t channel_id;                     /** < Channel ID. */
    struct ble_host_gatt_ssdp_disc_service *disc_service_node;
};

/** @brief GATT client connection information */
struct ble_host_gatt_ssdp_conn_info {
    STAILQ_HEAD(, ble_host_gatt_ssdp_wait_service) wait_list;  /** < Wait discover service list. */
    struct ble_host_gatt_ssdp_context att_ctx;  /** < ATT request context */
    /** < EATT request context array. */
    struct ble_host_gatt_ssdp_context eatt_ctx[BLE_GATT_MAX_EATT_CHANNELS];
};

/********** GATT SSDP message type */
enum ble_host_gatt_ssdp_message_type {
    SSDP_TYPE_DISC_PRIMARY = 0,
    SSDP_TYPE_FIND_INCLUDE,
    SSDP_TYPE_DISC_INCLUDE_ALL_CHAR,
    SSDP_TYPE_DISC_INCLUDE_CHAR_DESC,
    SSDP_TYPE_SUBSCRIBE_INCLUDE_CCC,
    SSDP_TYPE_READ_INCLUDE_CHAR_VALUE,
    SSDP_TYPE_READ_INCLUDE_CHAR_VALUE_DONE,

    SSDP_TYPE_DISC_PRIMARY_ALL_CHAR,
    SSDP_TYPE_DISC_PRIMARY_CHAR_DESC,
    SSDP_TYPE_SUBSCRIBE_PRIMARY_CCC,
    SSDP_TYPE_READ_PRIMARY_CHAR_VALUE,
    SSDP_TYPE_READ_PRIMARY_CHAR_VALUE_DONE,

    SSDP_TYPE_DONE,
};

struct gatt_ssdp_disc_primary {
    const struct att_uuid *uuid;
};

struct gatt_ssdp_find_include {
    uint16_t start_handle;
    uint16_t end_handle;
};

struct gatt_ssdp_disc_all_char {
    uint16_t start_handle;
    uint16_t end_handle;
    const struct gatt_ssdp_characteristic_info *info;
};

struct gatt_ssdp_disc_char_desc {
    uint16_t start_handle;
    uint16_t end_handle;
    union characteristic_properties properties;
    const struct gatt_ssdp_characteristic *characteristic;
};

struct gatt_ssdp_subscribe_ccc {
    bool enable_notification;
    bool enable_indication;
    uint16_t ccc_handle;
    const struct gatt_ssdp_characteristic *characteristic;
};

struct gatt_ssdp_read_value {
    uint16_t handle;
    uint16_t max_buffer_len;
    uint8_t *write_buffer;
    uint16_t *write_buffer_len;
};

struct gatt_ssdp_read_value_done {
    uint16_t handle;
    const struct gatt_ssdp_characteristic *characteristic;
};

struct ble_host_gatt_ssdp_message {
    SLIST_ENTRY(ble_host_gatt_ssdp_message) next;
    uint8_t type;
    uint8_t service_count;
    union {
        struct gatt_ssdp_disc_primary disc_primary;
        struct gatt_ssdp_find_include find_include;
        struct gatt_ssdp_disc_all_char disc_all_char;
        struct gatt_ssdp_disc_char_desc disc_char_desc;
        struct gatt_ssdp_subscribe_ccc subscribe_ccc;
        struct gatt_ssdp_read_value read_value;
        struct gatt_ssdp_read_value_done read_value_done;
    };
};

