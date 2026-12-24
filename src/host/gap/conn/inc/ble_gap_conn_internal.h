/********************************************************************************************************
 * @file    ble_gap_conn_internal.h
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

/**
 * @brief       BLE host GAP connection information structure.
 */
struct ble_host_gap_connection_info {
    uint16_t cis : 1;              /**< CIS connection flag. */
    uint16_t acl : 1;              /**< ACL connection flag. */
    uint16_t acl_central : 1;      /**< ACL central role flag. */
    uint16_t acl_peripher : 1;     /**< ACL peripheral role flag. */
    uint16_t cis_central : 1;     /**< CIS central role flag. */
    uint16_t cis_peripher : 1;     /**< CIS peripheral role flag. */
};

/**
 * @brief       Initialize the BLE host GAP connection manager.
 * @return      none.
 */
void ble_host_gap_connection_manager_init(void);

/**
 * @brief       Remove a connection from the connection manager.
 * @param[in]   conn_handle    - the connection handle to remove.
 * @return      the connection information of the removed connection.
 */
struct ble_host_gap_connection_info ble_host_gap_connection_manager_remove(uint16_t conn_handle);

/**
 * @brief       Add an ACL connection to the connection manager.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   peripheral     - true if peripheral role, false if central role.
 * @return      none.
 */
void ble_host_gap_connection_manager_add_acl(uint16_t conn_handle, bool peripheral);

/**
 * @brief       Add a CIS connection to the connection manager.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   peripheral     - true if peripheral role, false if central role.
 * @return      none.
 */
void ble_host_gap_connection_manager_add_cis(uint16_t conn_handle, bool peripheral);

/**
 * @brief       Disconnect a BLE connection.
 * @param[in]   conn_handle    - the connection handle to disconnect.
 * @param[in]   reason          - the disconnect reason code.
 * @return      status code, 0 for success, negative for error.
 */
int ble_host_gap_connection_disconnect(uint16_t conn_handle, uint8_t reason);
