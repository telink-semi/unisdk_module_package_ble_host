/********************************************************************************************************
 * @file    otsc_internal.h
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

#define BLE_OTS_CLIENT_SUPPORT_MAX_COUNT        PRF_CONNECT_MAX_COUNT
#define OTS_CLIENT_UTC_MAX_SIZE 7

#ifndef BLE_OTS_CLIENT_MAX_OBJECT_NAME_SIZE
#define BLE_OTS_CLIENT_MAX_OBJECT_NAME_SIZE 0x40
#endif

#ifndef BLE_OTS_CLIENT_MAX_OBJECT_LIST_FILTER_SIZE
#define BLE_OTS_CLIENT_MAX_OBJECT_LIST_FILTER_SIZE 0x40
#endif

typedef enum
{
    BLT_OTSC_L2CAP_STATE_IDLE = 0,
    BLT_OTSC_L2CAP_STATE_CONNECTING,
    BLT_OTSC_L2CAP_STATE_CONNECTED,
} blt_otsc_l2cap_state_t;

/***** BAS Client defines *****/
struct ble_ots_client {
    struct ble_gattc_ccc_message ccc_msg;

    uint16_t ots_feature_handle;
    uint16_t ots_object_name_handle;
    uint16_t ots_object_type_handle;
    uint16_t ots_object_size_handle;
    uint16_t ots_object_first_created_handle;
    uint16_t ots_object_last_modified_handle;
    uint16_t ots_object_id_handle;
    uint16_t ots_object_properties_handle;
    uint16_t ots_object_action_control_point_handle;
    uint16_t ots_object_action_control_point_ccc_handle;
    uint16_t ots_object_list_control_point_handle;
    uint16_t ots_object_list_control_point_ccc_handle;
    uint16_t ots_object_list_filter_handle[3];
    uint16_t ots_object_changed_handle;
    uint16_t ots_object_changed_ccc_handle;

    uint16_t conn_handle;

    // Characteristics properties
    uint8_t ots_object_name_properties;
    uint8_t ots_object_properties_properties;
    uint8_t ots_object_first_created_properties;
    uint8_t ots_object_last_modified_properties;

    uint8_t ots_feature[8];

    uint8_t ots_object_name[BLE_OTS_CLIENT_MAX_OBJECT_NAME_SIZE];
    uint16_t ots_object_name_len;

    /*
     * "The Client can detect whether a UUID using the 16-bit format (2octets) or
     * 128-bit format (16 octets) has been received by checking the length of the Object Type
     * characteristic value." OTS specification 3.2.3.1 Object Type Characteristic Behavior
     */
    uint8_t ots_object_type[16];
    uint16_t ots_object_type_len;

    uint8_t ots_object_size[8];
    uint16_t ots_object_size_len;

    uint8_t ots_object_first_created[OTS_CLIENT_UTC_MAX_SIZE];
    uint16_t ots_object_first_created_len;

    uint8_t ots_object_last_modified[OTS_CLIENT_UTC_MAX_SIZE];
    uint16_t ots_object_last_modified_len;

    uint8_t ots_object_id[6];
    uint16_t ots_object_id_len;

    uint8_t ots_object_properties[4];
    uint16_t ots_object_properties_len;

    uint8_t ots_object_list_filter_num;
    uint8_t ots_object_list_filter[3][BLE_OTS_CLIENT_MAX_OBJECT_LIST_FILTER_SIZE];
    uint16_t ots_object_list_filter_len[3];

    uint8_t ots_oacp_write_in_progress : 1;
    uint8_t ots_oacp_indication_in_progress : 1;
    uint8_t ots_olcp_write_in_progress : 1;
    uint8_t ots_olcp_indication_in_progress : 1;

    ble_host_sal_timer_handle_t ots_oacp_timer_hdl;
    ble_host_sal_timer_handle_t ots_olcp_timer_hdl;

    blt_otsc_l2cap_state_t l2cap_state;
    uint16_t mtu;
    uint16_t scid;
};

struct ble_ots_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_ots_client *p_ots_client[BLE_OTS_CLIENT_SUPPORT_MAX_COUNT];
};

//client
#define BLE_OTS_DISC_CHAR(uuid, characteristic)                BLE_PRF_DISC_CHAR(ots, uuid, characteristic)
#define BLE_OTS_DISC_INDICATE_CHAR(uuid, characteristic)       BLE_PRF_DISC_INDICATE_CHAR(ots, uuid, characteristic)
#define BLE_OTS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(ots, uuid, characteristic)

#define BLE_FUNC_OTS_DISC_FOUND_CHAR(characteristic)           BLE_FUNC_PRF_DISC_FOUND_CHAR(ots, OTS, characteristic)
#define BLE_FUNC_OTS_DISC_START_READ_FIX_LEN(characteristic)   BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(ots, OTS, characteristic)
#define BLE_FUNC_OTS_DISC_START_READ(characteristic)           BLE_FUNC_PRF_DISC_START_READ(ots, OTS, characteristic)

#define BLE_OTS_READ_ATTR_VALUE_FIX_LEN(charName)              BLE_PRF_READ_ATTR_VALUE_FIX_LEN(ots, charName)
#define BLE_OTS_READ_ATTR_VALUE(characteristic)                BLE_PRF_READ_ATTR_VALUE(ots, characteristic)

#define BLE_OTS_GET_ATTR_VALUE_FIX_LEN(characteristic)         BLE_PRF_GET_ATTR_VALUE_FIX_LEN(ots, characteristic)
#define BLE_OTS_GET_ATTR_VALUE(characteristic)                 BLE_PRF_GET_ATTR_VALUE(ots, characteristic)
