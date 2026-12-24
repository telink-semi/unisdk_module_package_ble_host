/********************************************************************************************************
 * @file    otsc.h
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
// OTSC: Object Transfer Service Client.

#ifndef OTSC_L2CAP_COC_INITIAL_CREDIT
#define OTSC_L2CAP_COC_INITIAL_CREDIT 20
#endif

#ifndef OTSC_L2CAP_COC_MTU
#define OTSC_L2CAP_COC_MTU 0x100
#endif

#ifndef OTSC_L2CAP_COC_MPS
#define OTSC_L2CAP_COC_MPS 0x100
#endif

enum ble_otsc_event_id {
    BLE_OTSC_EVENT_ID_OBJECT_ACTION_CONTROL_POINT,
    BLE_OTSC_EVENT_ID_OBJECT_ACTION_CONTROL_POINT_TIMEOUT,
    BLE_OTSC_EVENT_ID_OBJECT_LIST_CONTROL_POINT,
    BLE_OTSC_EVENT_ID_OBJECT_LIST_CONTROL_POINT_TIMEOUT,
    BLE_OTSC_EVENT_ID_OBJECT_CHANGED,
    BLE_OTSC_EVENT_ID_OBJECT_TRANSFER_CHANNEL_CONNECTED,
    BLE_OTSC_EVENT_ID_OBJECT_TRANSFER_CHANNEL_DISCONNECTED,
    BLE_OTSC_EVENT_ID_OBJECT_TRANSFER_CHANNEL_RECEIVED,
    BLE_OTSC_EVENT_ID_OBJECT_TRANSFER_CHANNEL_MTU_UPDATE,
};

typedef struct __attribute__((packed))
{
    ble_otsc_olcp_response_hdr_t rsp[1];
} ble_otsc_object_list_control_point_event_t;

typedef struct __attribute__((packed))
{
    ble_otsc_oacp_response_hdr_t rsp[1];
} ble_otsc_object_action_control_point_event_t;

typedef struct __attribute__((packed))
{
    uint8_t flags;
    struct ble_ots_object_id id;
} ble_otsc_object_changed_event_t;

typedef struct __attribute__((packed))
{
    bool status;
    uint16_t mtu;
} ble_otsc_object_channel_transfer_connected_event_t;

typedef struct __attribute__((packed))
{
    uint16_t mtu;
} ble_otsc_object_channel_transfer_mtu_update_event_t;

typedef struct __attribute__((packed))
{
    const uint8_t *data;
    uint16_t len;
} ble_otsc_object_channel_transfer_received_event_t;

enum ble_otsc_err_code {
    BLE_OTSC_ERR_START = 0x80,
    BLE_OTSC_ERR_OPERATION_IN_PROGRESS,
    BLE_OTSC_ERR_INVALID_PARAM,
    BLE_OTSC_ERR_INVALID_STATE,
};

typedef void (*ble_otsc_event_callback)(uint16_t conn_handle, enum ble_otsc_event_id event_id, const void *event_msg, uint16_t length);

struct ble_otsc_register_param {
};

#define BLE_OTSC_INITIAL_PARAMS   NULL

/**
 *   @brief Register the object transfer service client control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the OTSC module.
 *
 *   @return None.
 */
void ble_otp_register_OTS_control_client(const struct ble_otsc_register_param *param);

/**
 *   @brief Register the event callback function for the object transfer service client control.
 *
 *   @param[in] event_callback Pointer to the callback function to be called when an event occurs.
 *
 *   @return None.
 */
void ble_otp_register_OTS_client_event_callback(ble_otsc_event_callback event_callback);

int ble_otsc_read_ots_feature(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_name(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_type(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_size(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_first_created(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_last_modified(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_id(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_properties(uint16_t conn_handle, prf_read_callback callback);
int ble_otsc_read_object_list_filter(uint16_t conn_handle, uint8_t id, prf_read_callback callback);

int ble_otsc_get_ots_feature(uint16_t conn_handle, struct ble_ots_feature *ots_feature);
int ble_otsc_get_object_name(uint16_t conn_handle, uint8_t *ots_object_name, uint16_t *ots_object_name_len);
int ble_otsc_get_object_type(uint16_t conn_handle, struct att_uuid *type);
int ble_otsc_get_object_size(uint16_t conn_handle, struct ble_ots_object_size *size);
int ble_otsc_get_object_first_created(uint16_t conn_handle, struct ble_ots_utc *date_time);
int ble_otsc_get_object_last_modified(uint16_t conn_handle, struct ble_ots_utc *date_time);
int ble_otsc_get_object_id(uint16_t conn_handle, struct ble_ots_object_id *object_id);
int ble_otsc_get_object_properties(uint16_t conn_handle, uint32_t *properties);
int ble_otsc_get_object_list_filter(uint16_t conn_handle, uint8_t id, struct ble_ots_object_filter_hdr *filter, uint16_t *filter_len);

int ble_otsc_write_object_name(uint16_t conn_handle, uint8_t *ots_object_name, uint16_t ots_object_name_len, prf_write_callback cb);
int ble_otsc_write_object_first_created(uint16_t conn_handle, struct ble_ots_utc *utc, prf_write_callback cb);
int ble_otsc_write_object_last_modified(uint16_t conn_handle, struct ble_ots_utc *utc, prf_write_callback cb);
int ble_otsc_write_object_properties(uint16_t conn_handle, uint32_t properties, prf_write_callback cb);
int ble_otsc_write_object_filter_list(uint16_t conn_handle, uint8_t id, struct ble_ots_object_filter_hdr *cmd, uint16_t length, prf_write_callback cb);
int ble_otsc_write_object_list_control_point(uint16_t conn_handle, ble_ots_olcp_cmd_hdr_t *cmd, prf_write_callback cb);
int ble_otsc_write_object_action_control_point(uint16_t conn_handle, ble_ots_oacp_cmd_hdr_t *cmd, prf_write_callback cb);

int ble_otsc_open_object_transfer_channel(uint16_t conn_handle);
int ble_otsc_close_object_transfer_channel(uint16_t conn_handle);
int ble_otsc_write_object_transfer_channel(uint16_t conn_handle, const uint8_t *data, uint16_t length, ble_host_coc_send_data_callback callback, void *arg);
bool ble_otsc_is_opened_object_transfer_channel(uint16_t conn_handle);
