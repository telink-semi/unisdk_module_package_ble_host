/********************************************************************************************************
 * @file    gatt_internal.h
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

#define BLE_GATT_MAX_EATT_CHANNELS          (5)

#define GATT_ATTR_HANDLE_NONE               0x0000   /** refer to ATTR_HANDLE_NONE in att.h */
#define GATT_ATTR_HANDLE_START              0x0001   /** refer to ATTR_HANDLE_START in att.h */
#define GATT_ATTR_HANDLE_END                0xFFFF   /** refer to ATTR_HANDLE_END_MAX in att.h */

#define GET_GATT_CONN_INFO(conn)           ((struct ble_gatt_conn_info *)(conn->user_data[BLE_HOST_GATT_USER_ID]))
#define GATT_CONN_INFO_CHECK(conn)         ((conn) == NULL || GET_GATT_CONN_INFO(conn) == NULL)

enum {
    BLE_HOST_GATT_MALLOC_TYPE = 0x100,
    BLE_HOST_GATT_MALLOC_CONN_INFO,
    BLE_HOST_GATT_MALLOC_CLIENT_CONN_INFO,
    BLE_HOST_GATT_MALLOC_SERVER_CONN_INFO,
    BLE_HOST_GATT_MALLOC_SDP_INFO,      // SDP is service discovery protocol.
    BLE_HOST_GATT_MALLOC_SSDP_INFO,      // SSDP is single service discovery.
    BLE_HOST_GATT_MALLOC_SSDP_MESSAGE,
    BLE_HOST_GATT_MALLOC_SSDP_WAIT,
    BLE_HOST_GATT_MALLOC_SSDP_DISC,

    BLE_HOST_GATT_MALLOC_CLIENT_REQ_PARAMS,
    BLE_HOST_GATT_MALLOC_CLIENT_REQ_CONTEXT,
};

enum ble_gatt_event {
    GATT_EVT_ACL_CONNECTED,        /** < param is NULL */
    GATT_EVT_ACL_DISCONNECTED,     /** < param is disconnected reason, uint8_t */
    GATT_EVT_EATT_CONNECTED,      /** < param: refer to struct ble_gatt_evt_eatt_param */
    GATT_EVT_EATT_DISCONNECTED,    /** < param: refer to struct ble_gatt_evt_eatt_param */
    GATT_EVT_EATT_MTU_EXCHANGED,       /** < param: refer to struct ble_gatt_evt_eatt_param */
};

// 
struct ble_gatt_evt_eatt_param {
    uint16_t conn_handle;
    uint16_t channel_id;            /** < channel ID for EATT connection */
    uint16_t mtu;
};

enum ble_gatt_user_id {
    GATT_CLIENT_USER_ID = 0,
    GATT_SERVER_USER_ID,
    GATT_SDP_USER_ID,   // SDP is service discovery protocol.
    GATT_SSDP_USER_ID = GATT_SDP_USER_ID,   // SSDP is single service discovery.
    GATT_MAX_USER_ID
};

typedef void (*gatt_ctrl_callback_t)(struct ble_host_conn *conn, uint8_t event, const void *param);

struct ble_gatt_conn_info {
    void *gatt_client_info;
    void *gatt_server_info;
    union {
        void *gatt_sdp_info;        // SDP is service discovery protocol.
        void *gatt_ssdp_info;        // SSDP is single service discovery.
    };
};

/**
 *   @brief this function is used to allocate memory from GATT memory pool.
 *
 *   @param[in] size: size of the memory to be allocated.
 *   @param[in] type_id: type ID of the memory to be allocated.
 *
 *   @return pointer to the allocated memory.
 */
void *ble_host_gatt_malloc(uint32_t size, uint16_t type_id);

/**
 *   @brief this function is used to free memory from GATT memory pool.
 *
 *   @param[in] ptr: pointer to the memory to be freed.
 *
 *   @return none.
 */
void ble_host_gatt_free(void *ptr);

/**
 *   @brief Register a control callback function.
 *
 *   @param[in] user_id The user ID.
 *   @param[in] callback The callback function.
 *
 *   @return none.
 */
void ble_host_gatt_register_ctrl_callback(enum ble_gatt_user_id user_id, gatt_ctrl_callback_t callback);

/**
 *   @brief Unregister a control callback function.
 *
 *   @param[in] user_id The user ID.
 *
 *   @return none.
 */
void ble_host_gatt_unregister_ctrl_callback(enum ble_gatt_user_id user_id);

#if BLE_GATT_MAX_EATT_CHANNELS > 5
#error "BLE_GATT_MAX_EATT_CHANNELS should be less than or equal to 5"
#endif
