/********************************************************************************************************
 * @file    ble_hci_conn_internal.h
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

enum ble_hci_acl_connection_state {
    BLE_HCI_CONN_STATE_IDLE = 0x00,
    BLE_HCI_CONNECT_UPDATE,
    BLE_HCI_FEATURES_EXCHANGE,
    BLE_HCI_VERSION_EXCHANGE,
    BLE_HCI_PHY_UPDATE,
};

typedef void (*ble_hci_le_connect_update_callback)(uint16_t conn_handle, uint16_t interval, uint16_t latency, uint16_t timeout);

typedef void (*ble_hci_read_remote_version_callback)(uint16_t conn_handle, uint8_t version, uint16_t company_id, uint16_t subversion);

typedef void (*ble_hci_le_read_remote_features_callback)(uint16_t conn_handle, uint64_t features);

typedef void (*ble_hci_le_phy_update_callback)(uint16_t conn_handle, uint8_t tx_phy, uint8_t rx_phy);


/**
 * @brief       Read remote version information for a connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   callback        - the callback function to be called when the version information is received.
 * @return      BLE_HOST_ERR_SUCC if successful, otherwise an error code.
 */
int ble_host_hci_read_remote_version(uint16_t conn_handle, ble_hci_read_remote_version_callback callback);

/**
 * @brief       Read remote LE features for a connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   callback        - the callback function to be called when the remote features are received.
 * @return      BLE_HOST_ERR_SUCC if successful, otherwise an error code.
 */
int ble_host_hci_le_read_remote_features(uint16_t conn_handle, ble_hci_le_read_remote_features_callback callback);

/**
 * @brief       Update the data length for a LE connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   tx_octets       - the maximum number of payload octets that the local Controller can send.
 * @param[in]   tx_time         - the maximum time that the local Controller will take to send a packet.
 * @return      BLE_HOST_ERR_SUCC if successful, otherwise an error code.
 */
int ble_host_hci_le_data_len_update(uint16_t conn_handle, uint16_t tx_octets, uint16_t tx_time);

/**
 * @brief       Update the PHY for a LE connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   tx_phy          - the transmitter PHY. BLE_HOST_ACL_PHY_LE_1M - LE 1M, BLE_HOST_ACL_PHY_LE_2M - LE 2M, BLE_HOST_ACL_PHY_LE_CODED - LE Coded.
 * @param[in]   rx_phy          - the receiver PHY. BLE_HOST_ACL_PHY_LE_1M - LE 1M, BLE_HOST_ACL_PHY_LE_2M - LE 2M, BLE_HOST_ACL_PHY_LE_CODED - LE Coded.
 * @param[in]   callback        - the callback function to be called when the PHY update is complete.
 * @return      BLE_HOST_ERR_SUCC if successful, otherwise an error code.
 */
int ble_host_hci_le_phy_update(uint16_t conn_handle, uint8_t tx_phy, uint8_t rx_phy, ble_hci_le_phy_update_callback callback);
