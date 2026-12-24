/********************************************************************************************************
 * @file    ble_l2cap_internal.h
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

#define GET_L2CAP_CONN_INFO(conn)           ((struct ble_l2cap_conn_info *)(conn->user_data[BLE_HOST_L2CAP_USER_ID]))
#define L2CAP_CONN_INFO_CHECK(conn)         ((conn) == NULL || GET_L2CAP_CONN_INFO(conn) == NULL)

enum ble_host_tx_l2cap_status {
    BLE_HOST_TX_L2CAP_SUCCESS = 0,
    BLE_HOST_TX_L2CAP_ERROR_DISCONNECTED,
};

enum {
    BLE_HOST_L2CAP_MALLOC_TYPE = 0x100,
    BLE_HOST_L2CAP_MALLOC_RX_BUFFER,
    BLE_HOST_L2CAP_MALLOC_TX_BUFFER,
    BLE_HOST_L2CAP_MALLOC_CONN_INFO,
    BLE_HOST_L2CAP_MALLOC_ATT_CONN_INFO,
    BLE_HOST_L2CAP_MALLOC_ATT_PREPARE_WRITE,
    BLE_HOST_L2CAP_MALLOC_ATT_NTF_PARAM,
    BLE_HOST_L2CAP_MALLOC_SMP_CONN_INFO,
    BLE_HOST_L2CAP_MALLOC_SMP_STORE,
    BLE_HOST_L2CAP_MALLOC_SIGNALING_CONN_INFO,
    BLE_HOST_L2CAP_MALLOC_COC_CONN_INFO,
    BLE_HOST_L2CAP_MALLOC_COC_CONTROL,
    BLE_HOST_L2CAP_MALLOC_COC_RECEIVE,
    BLE_HOST_L2CAP_MALLOC_COC_SEND,
};

// status is only valid if send_finish_callback is not NULL
typedef void (*tx_l2cap_finish_callback_t)(uint16_t conn_handle, void *cb_arg, uint8_t status);

struct ble_host_l2cap_rx_packet {
    uint32_t total_length;
    uint32_t offset;
    uint8_t *packet;
};

struct ble_l2cap_conn_info {
    struct ble_host_l2cap_rx_packet rx_packet;
    void *att_info;
    void *sig_info;
    void *smp_info;
    void *coc_info;
};

struct ble_host_l2cap_packet {
    uint16_t data_length;
    uint16_t channel_id;
    const uint8_t *p_data;
    tx_l2cap_finish_callback_t cb;
    void *cb_arg;
};

typedef void (*ble_l2cap_tx_complete_cb)(uint16_t conn_handle, void *arg, uint16_t status);

struct ble_host_l2cap_tx_packet {
    uint16_t channel_id;
    uint16_t data_length;
    const uint8_t *p_data;    // pointer to the data buffer, global memory.
    ble_l2cap_tx_complete_cb tx_complete_cb;
    void *cb_arg;
};

int ble_host_hci_send_acl_data(struct ble_host_conn *conn, struct ble_host_l2cap_packet *l2cap_packet);

/**
 *   @brief this function is used to allocate memory from L2CAP memory pool.
 *
 *   @param[in] size: size of the memory to be allocated.
 *   @param[in] type_id: type ID of the memory to be allocated.
 *
 *   @return pointer to the allocated memory.
 */
void *ble_host_l2cap_malloc(uint32_t size, uint16_t type_id);

/**
 *   @brief this function is used to free memory from L2CAP memory pool.
 *
 *   @param[in] ptr: pointer to the memory to be freed.
 *
 *   @return none.
 */
void ble_host_l2cap_free(void *ptr);

/**
 *   @brief this function is used to send L2CAP data synchronously.
 *
 *   @param[in] conn: pointer to the connection object.
 *   @param[in] tx_packet: pointer to the L2CAP TX packet.
 *
 *   @return BLE_L2CAP_ERR_INVALID_PARAMS if the input parameter is invalid.
 *           BLE_L2CAP_ERR_INSUFFICIENT_RESOURCES if there is no memory to allocate the TX node.
 *           BLE_HOST_ERR_SUCC if the data is sent successfully.
 */
int ble_host_l2cap_send_l2cap_data_sync(struct ble_host_conn *conn, struct ble_host_l2cap_tx_packet *tx_packet);

/**
 *   @brief this function is used to send L2CAP data by connection handle.
 *
 *   @param[in] conn_handle: connection handle.
 *   @param[in] tx_packet: pointer to the L2CAP TX packet.
 *
 *   @return BLE_L2CAP_ERR_INVALID_CONN_HANDLE if the conn_handle is invalid.
 *           BLE_HOST_ERR_SUCC if the data is sent successfully.
 */
int ble_host_l2cap_send_l2cap_data_by_conn_handle(uint16_t conn_handle, struct ble_host_l2cap_tx_packet *tx_packet);

/**
 *   @brief this function is used to send L2CAP data by connection handle.
 *
 *   @param[in] conn_handle: connection handle.
 *   @param[in] tx_packet: pointer to the L2CAP TX packet.
 *
 *   @return BLE_L2CAP_ERR_INVALID_CONN_HANDLE if the conn_handle is invalid.
 *           BLE_HOST_ERR_SUCC if the data is sent successfully.
 */
int ble_host_l2cap_send_l2cap_data_sync_by_conn_handle(uint16_t conn_handle, struct ble_host_l2cap_tx_packet *tx_packet);
