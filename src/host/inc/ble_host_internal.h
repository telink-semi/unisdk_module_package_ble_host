/********************************************************************************************************
 * @file    ble_host_internal.h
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

enum {
    BLE_HOST_MALLOC_TYPE = 0x0100,
    BLE_HOST_MALLOC_ACL_MANAGER,
    BLE_HOST_MALLOC_P256_CRYPTO,
};

struct ble_acl_conn_complete {
    /** ACL connect handle */
    uint16_t conn_handle;
    /** Connected role, 0x00 is central, 0x01 is peripheral */
    uint8_t role;
    /** peer device address type, 0x00 public, 0x01 random */
    uint8_t peer_addr_type;
    /** peer device address */
    uint8_t peer_addr[6];
    /** local rpa address */
    uint8_t local_rpa[6];
    /** peer rpa address */
    uint8_t peer_rpa[6];
    /** connection interval , range 0x0006 to 0x0C80, unit 1.25ms */
    uint16_t conn_interval;
    /** connection latency , range 0x0000 to 0x01F3 */
    uint16_t conn_latency;
    /** supervision timeout, range 0x000A to 0x0C80, unit 10ms */
    uint16_t supervision_timeout;
    /** master clock accuracy, 0x00: 500ppm, 0x01: 250ppm, 0x02: 150ppm, 0x03: 100ppm
                               0x04: 75ppm, 0x05: 50ppm, 0x06: 30ppm, 0x07: 20ppm */
    uint8_t central_clock_accuracy;
};

/* HCI information, shared between host and controller, and used by all Host layers. */
struct ble_host_info {
    uint16_t hci_subversion;
    // No Care LMP version, it is not used in the stack.
    // uint8_t lmp_version;
    uint16_t company_id;
    // No Care LMP subversion, it is not used in the stack.
    // uint16_t lmp_subversion;

    // Local Version Information.
    uint8_t hci_version;

    // check controller support LE
    bool le_supported_controller;
    // Controller supported Commands. defined in Information parameters.
    // uint8_t supported_commands[64];

    /* identity address */
    uint8_t controller_bd_addr[6];
    uint8_t own_address_type;
    uint8_t host_addr[6];

    // le supported features. 
    uint8_t le_features[10]; /** < Core v6.2, only used for bit 74. LE Flushable ACL Data. */
};

/**
 *   @brief this function is used to allocate memory from Host memory pool.
 *
 *   @param[in] size: size of the memory to be allocated.
 *   @param[in] type_id: type ID of the memory to be allocated.
 *
 *   @return pointer to the allocated memory.
 */
void *ble_host_malloc(uint32_t size, uint16_t type_id);

/**
 *   @brief this function is used to free memory from Host memory pool.
 *
 *   @param[in] ptr: pointer to the memory to be freed.
 *
 *   @return none.
 */
void ble_host_free(void *ptr);


/**
 *   @brief this function is used to lock the BLE host.
 *
 *   @return none.
 */
void ble_host_lock(void);

/**
 *   @brief this function is used to unlock the BLE host.
 *
 *   @return none.
 */
void ble_host_unlock(void);

/**
 *   @brief this function is used to reset the BLE host.
 *
 *   @param[in] reason: reason for the reset.
 *
 *   @return none.
 */
void ble_host_reset(int reason);

/**
 *   @brief this function is used to insert a connection complete event into the list of active connections.
 *
 *   @param[in] conn_complete: pointer to the connection complete event.
 *
 *   @return none.
 */
void ble_host_conn_insert_conn_complete(struct ble_acl_conn_complete *conn_complete);

/**
 *   @brief this function is used to remove a connection from the list of active connections.
 *
 *   @param[in] conn_handle: connection handle of the connection to be removed.
 *   @param[in] reason: reason for the disconnection.
 *
 *   @return none.
 */
void ble_host_conn_remove_conn(uint16_t conn_handle, uint8_t reason);

/**
 * @brief       Set the own address to a random address.
 * @param[in]   addr    - pointer to the 6-byte address.
 * @return      none.
 */
void ble_host_set_owm_addr(const uint8_t addr[6]);

/**
 * @brief       Update the connection parameters for a connection.
 * @param[in]   conn_handle         - the connection handle.
 * @param[in]   conn_interval        - the connection interval, unit 1.25ms.
 * @param[in]   conn_latency        - the connection latency, unit connection interval.
 * @param[in]   supervision_timeout - the supervision timeout, unit 10ms.
 * @return      none.
 */
void ble_host_conn_update_conn_params(uint16_t conn_handle, uint16_t conn_interval, uint16_t conn_latency, uint16_t supervision_timeout);

/**
 * @brief       Update the data length parameters for a connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   tx_octets       - the maximum number of payload octets that can be sent in a LLData PDU.
 * @param[in]   tx_time         - the maximum time to send a packet.
 * @param[in]   rx_octets       - the maximum number of payload octets that can be received in a LLData PDU.
 * @param[in]   rx_time         - the maximum time to receive a packet.
 * @return      none.
 */
void ble_host_conn_update_data_length(uint16_t conn_handle, uint16_t tx_octets, uint16_t tx_time, uint16_t rx_octets, uint16_t rx_time);

/**
 * @brief       Update the PHY parameters for a connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   tx_phy          - the transmitter PHY. BLE_HOST_ACL_PHY_LE_1M - LE 1M, BLE_HOST_ACL_PHY_LE_2M - LE 2M, BLE_HOST_ACL_PHY_LE_CODED - LE Coded.
 * @param[in]   rx_phy          - the receiver PHY. BLE_HOST_ACL_PHY_LE_1M - LE 1M, BLE_HOST_ACL_PHY_LE_2M - LE 2M, BLE_HOST_ACL_PHY_LE_CODED - LE Coded.
 * @return      none.
 */
void ble_host_conn_update_phy(uint16_t conn_handle, uint8_t tx_phy, uint8_t rx_phy);

/**
 * @brief       Update the SMP information for an ACL connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   smp_index      - the SMP pairing index.
 * @param[in]   enc_key_size   - the encryption key size.
 * @param[in]   pairing_mode   - the pairing mode.
 * @return      none.
 */
void ble_host_acl_conn_update_smp_info(uint16_t conn_handle, uint32_t smp_index, uint8_t enc_key_size, uint8_t pairing_mode);

/**
 * @brief       Update the SMP information for an ACL connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   stk            - pointer to the 16-byte Long Term Key or short term key(only legacy pairing).
 * @return      none.
 */
void ble_host_acl_conn_update_smp_stk(uint16_t conn_handle, const uint8_t stk[16]);

/**
 * @brief       Update the SMP information for an ACL connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   ltk            - pointer to the 16-byte Long Term Key.
 * @return      none.
 */
void ble_host_acl_conn_update_smp_ltk(uint16_t conn_handle, const uint8_t ltk[16]);

/**
 * @brief       Update the SMP information for an ACL connection.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   encrypt_enable - True if encryption is enabled, False otherwise.
 * @return      none.
 */
void ble_host_acl_conn_update_encrypt_state(uint16_t conn_handle, bool encrypt_enable);
