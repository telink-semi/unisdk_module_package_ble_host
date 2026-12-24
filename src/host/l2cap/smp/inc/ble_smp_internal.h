/********************************************************************************************************
 * @file    ble_smp_internal.h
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
/** < Defined in core_v5.4 Vol 3, Part H, 3.4 SMP Timeout. Security Manager Timer reaches 30 seconds. */
#define BLE_HOST_SMP_PAIRING_TIMEOUT_MS          (30000)

/** < Defined in Core_V5.4 Vol 3, Part H, 2.3.2 IO Capabilities */
enum ble_host_smp_input_capability {
    BLE_HOST_SMP_INPUT_CAP_NO = 0x00,       /** < No input capability */
    BLE_HOST_SMP_INPUT_CAP_YES_NO = 0x01,   /** < Yes/No input capability */
    BLE_HOST_SMP_INPUT_CAP_KEYBOARD = 0x02, /** < Keyboard input capability */
};

enum ble_host_smp_output_capability {
    BLE_HOST_SMP_OUTPUT_CAP_NO = 0x00,      /** < No output capability */
    BLE_HOST_SMP_OUTPUT_CAP_NUMERIC = 0x01, /** < Numeric output capability */
};

/**
 *  @brief Definition SMP IO capability values,
 * core_v5.4 Vol 3, Part H, 3.5.1(table 3.4).
*/
enum ble_host_smp_io_capacity {
    BLE_HOST_SMP_IO_DISPLAY_ONLY = 0x00,
    BLE_HOST_SMP_IO_DISPLAY_YESNO = 0x01,
    BLE_HOST_SMP_IO_KEYBOARD_ONLY = 0x02,
    BLE_HOST_SMP_IO_NO_INPUT_NO_OUTPUT = 0x03,
    BLE_HOST_SMP_IO_KEYBOARD_DISPLAY = 0x04,
    BLE_HOST_SMP_IO_RFU,
};

#define BLE_HOST_SMP_CHECK_IO_CAPABILITY_VALID(ioCap)         ((ioCap) < BLE_HOST_SMP_IO_RFU)

/**
 *  @brief Definition SMP OOB data present values,
 * core_v5.4 Vol 3, Part H, 3.5.1(table 3.5).
*/
enum ble_host_smp_oob_data_flag {
    BLE_HOST_SMP_OOB_NOT_PRESENT = 0x00,   /** < OOB Authentication data not present */
    BLE_HOST_SMP_OOB_REMOTE_PRESENT = 0x01,/** < OOB Authentication data from remote device present */
};

#define BLE_HOST_SMP_CHECK_OOB_DATA_VALID(oob)         (((oob) == BLE_HOST_SMP_OOB_NOT_PRESENT || ((oob) == BLE_HOST_SMP_OOB_REMOTE_PRESENT)))

/**
 *  @brief Definition bonding flags in authentication requirements flags,
 * core_v5.4 Vol 3, Part H, 3.5.1(table 3.6).
*/
enum ble_host_smp_bonding_flags {
    BLE_HOST_SMP_BONDING_FLAG_NO_BONDING = 0x00,     /** < No bonding */
    BLE_HOST_SMP_BONDING_FLAG_BONDING = 0x01,        /** < bonding */
    BLE_HOST_SMP_BONDING_FLAG_RFU1 = 0x02,           /** < Reserved for future use */
    BLE_HOST_SMP_BONDING_FLAG_RFU2 = 0x03,           /** < Reserved for future use */
};

#define BLE_HOST_SMP_CHECK_BONDING_FLAG_VALID(bonding_flags)         (((bonding_flags) == BLE_HOST_SMP_BONDING_FLAG_NO_BONDING) || ((bonding_flags) == BLE_HOST_SMP_BONDING_FLAG_BONDING))


struct ble_host_smp_config_info {
    uint8_t security_level;

    struct { /** < SMP pairing parameters */
        uint8_t io_capability;
        uint8_t oob_data_flag;
        union {
            struct smp_auth_req auth_req;
            uint8_t auth_req_raw;
        };
        uint8_t max_key_size;
        uint8_t initiator_key_distribution;
        uint8_t responder_key_distribution;
    };

    uint8_t address_type;
    uint8_t address[6];

    uint8_t oob_value[16];
    uint8_t irk[16];
    struct ble_host_smp_callbacks callbacks;
};

/**
 * @brief       Calls the pairing start callback if registered.
 * @param[in]   conn_handle - the connection handle.
 * @param[in]   params      - pointer to the pairing parameters.
 * @return      none.
 */
void ble_host_smp_call_pairing_start(uint16_t conn_handle, const struct ble_host_smp_pairing_params *params);

/**
 * @brief       Calls the pairing failed callback if registered.
 * @param[in]   conn_handle - the connection handle.
 * @param[in]   reason      - the reason for pairing failure.
 * @return      none.
 */
void ble_host_smp_call_pairing_failed(uint16_t conn_handle, uint8_t reason);

/**
 * @brief       Calls the IO input callback if registered.
 * @param[in]   conn_handle - the connection handle.
 * @return      none.
 */
void ble_host_smp_call_io_input(uint16_t conn_handle);

/**
 * @brief       Calls the IO output callback if registered.
 * @param[in]   conn_handle - the connection handle.
 * @param[in]   tk          - the temporary key (passkey) value.
 * @param[in]   numeric     - true if the output is numeric, false otherwise.
 * @return      none.
 */
void ble_host_smp_call_io_output(uint16_t conn_handle, uint32_t tk, bool numeric);

/**
 * @brief       Calls the OOB request callback if registered.
 * @param[in]   conn_handle        - the connection handle.
 * @param[in]   secure_connections - true if secure connections pairing is used, false otherwise.
 * @return      none.
 */
void ble_host_smp_call_oob_request(uint16_t conn_handle, bool secure_connections);

/**
 * @brief       Allocates and initializes SMP connection information for a connection.
 * @param[in]   conn    - pointer to the BLE host connection structure.
 * @return      Pointer to the allocated SMP connection information structure, or NULL if allocation failed.
 */
struct ble_host_smp_conn_info *ble_host_smp_malloc_conn_info(struct ble_host_conn *conn);


struct ble_host_smp_key_distribution_packet {
    uint8_t encryption_information : 1;
    uint8_t central_identification : 1;
    uint8_t identity_information : 1;
    uint8_t identity_address_information : 1;
    uint8_t signing_information : 1;
    uint8_t link_key : 1;
    uint8_t rfu : 2;
};

struct ble_host_mp_secure_connections_info {
    union {
        // this tag for easy copy code.
        uint8_t peer_public_key_be[64];
        struct {
        // big-endian.
            uint8_t peer_public_key_x_be[32];
            union {
                uint8_t local_private_key_be[32];
                uint8_t peer_dhkey_be[32];
                uint8_t peer_public_key_y_be[32];
            };
        };
    };

    struct {
        // this tag for easy copy code.
        uint8_t local_public_key_be[0];
        // big-endian.
        uint8_t local_public_key_x_be[32];
        union {
            uint8_t local_public_key_y_be[32];
            struct {
                uint8_t local_dhkey_check_be[16];
                uint8_t peer_dhkey_check_be[16];
            };
        };

    };

    uint8_t repeat_index;
    uint8_t curr_rai;
};

typedef unsigned char      sm_pair_state_t;

struct ble_host_smp_conn_info {
    uint16_t conn_handle;
    uint8_t enc_key_size;
    uint8_t ct2_flag;
    sm_pair_state_t smp_state;

    bool bonding;
    bool secure_connections;
    uint8_t pairing_mode;

    ble_host_sal_timer_handle_t timer_hdl;
    uint8_t ltk[16];

    // in legacy mode, pairing request and response are used for generation function.
    // in secure connections mode, pairing request and response are used for generate check value.
    union {
        struct { // legacy mode, pairing request and response are used for generation function.
            struct smp_pairing_request_format pairing_req;
            struct smp_pairing_response_format pairing_rsp;
        };
        struct { // secure connections mode, only used IO Capability, OOB data flags and Auth Req, and big-endian.
            uint32_t io_capability_peer; // peripheral role is IO A, central role is IO B.
            uint32_t io_capability_local; // peripheral role is IO B, central role is IO A.
        };
    };

    uint32_t tk_display;
    union {
        uint8_t tk_be[16];  // secure connections mode use big-endian.
        uint8_t tk[16];     // legacy mode use little-endian.
    };

    union {
        uint8_t random_nbi_per[16];
        uint8_t random_nai_cen[16];
        uint8_t random_nb[16];
        uint8_t local_random[16];
    };

    union {
        uint8_t confirm_cbi_per[16];
        uint8_t confirm_cai_cen[16];
        uint8_t confirm_cb[16];
        uint8_t local_confirm[16];
    };

    union {
        uint8_t confirm_cai_per[16];
        uint8_t confirm_cbi_cen[16];
        uint8_t confirm_ca[16];
        uint8_t peer_confirm[16];
    };

    union {
        uint8_t random_nai_per[16];
        uint8_t random_nbi_cen[16];
        uint8_t random_na[16];
        uint8_t peer_random[16];
    };

    union {
        struct ble_host_mp_secure_connections_info secure_connections_info;
        struct {
            uint8_t peer_ltk[16];
            uint8_t local_ltk[16];
            uint8_t peer_irk[16];
            uint8_t peer_addr_type;
            uint8_t peer_addr[6];
            uint16_t peer_ediv;
            uint16_t local_ediv;
            uint64_t peer_rand;
            uint64_t local_rand;
        }store_info;
    };

    struct {
        uint8_t peer_addr_type[0];
        uint8_t initiating_addr_type;
        union {
            // legacy mode use little-endian.
            uint8_t initiating_addr[6];
            // secure connections mode use big-endian.
            uint8_t initiating_addr_be[6];
        };
    };

    struct {
        uint8_t local_addr_type[0];
        uint8_t responding_addr_type;
        union {
            // legacy mode use little-endian.
            uint8_t responding_addr[6];
            // secure connections mode use big-endian.
            uint8_t responding_addr_be[6];
        };
    };

    union {
        struct ble_host_smp_key_distribution_packet receive_key_distribution;
        uint8_t receive_key_distribution_raw;
    };

    union {
        struct ble_host_smp_key_distribution_packet send_key_distribution;
        uint8_t send_key_distribution_raw;
    };
};

struct ble_host_smp_process_handle {
    uint8_t expect_length;      /** < expect SMP PDU length */
    /** < SMP RX handler, return ack response length. */
    uint16_t(*smp_rx_handler)(const struct ble_host_smp_deal_info *, const struct ble_smp_pdu_format *);
};

/**
 * @brief       Packages a pairing failed message into the transmit buffer.
 * @param[in]   reason      - the reason for pairing failure.
 * @param[out]  tx_buffer   - pointer to the transmit buffer where the message will be packaged.
 * @return      The length of the packaged message in bytes.
 */
uint16_t ble_host_smp_package_pairing_failed(enum smp_pairing_failed_reason reason, void *tx_buffer);

/**
 * @brief       Prepares the pairing value by copying IO capability and related information.
 * @param[out]  p_value     - pointer to the buffer where the pairing value will be stored (6 bytes).
 * @return      none.
 */
void ble_host_smp_prepare_pairing_value(uint8_t *p_value);

/**
 * @brief       Gets the local secure connections feature status.
 * @return      true if secure connections is supported, false otherwise.
 */
bool ble_host_smp_get_local_sc_feature(void);

/**
 * @brief       Gets the SMP package handler for a given role and code.
 * @param[in]   role    - the BLE ACL role (central or peripheral).
 * @param[in]   code    - the SMP opcode.
 * @return      A function pointer to the handler, or NULL if not found.
 */
ble_host_smp_handler ble_host_smp_get_package_handler(uint8_t role, uint8_t code);

/**
 * @brief       Sends SMP data through a connection handle.
 * @param[in]   conn_handle - the connection handle.
 * @param[in]   p_data      - pointer to the data to send.
 * @param[in]   data_len    - the length of the data in bytes.
 * @return      BLE_HOST_ERR_SUCC if successful, otherwise an error code.
 */
int ble_host_smp_send_data_by_conn_handle(uint16_t conn_handle, const uint8_t *p_data, uint16_t data_len);

enum ble_host_smp_pair_state {
    BLE_HOST_SMP_PAIR_STATE_IDLE = 0x00,

    BLE_HOST_SMP_PAIR_STATE_START,

    BLE_HOST_SMP_PAIR_STATE_CEN_WAIT_CONFIRM = BLE_HOST_SMP_PAIR_STATE_START, // send confirm to remote.
    BLE_HOST_SMP_PAIR_STATE_PER_WAIT_RANDOM, // send confirm to remote.
    // central legacy mode only.
    BLE_HOST_SMP_PAIR_STATE_CEN_WAIT_RANDOM,
    // peripheral legacy mode only.
    BLE_HOST_SMP_PAIR_STATE_PER_WAIT_CONFIRM,

    // peripheral secure connections mode only.
    BLE_HOST_SMP_PAIR_STATE_PER_SC_WAIT_PUBLIC_KEY = BLE_HOST_SMP_PAIR_STATE_START,
    BLE_HOST_SMP_PAIR_STATE_PER_SC_RECV_PUBLIC_KEY,
    BLE_HOST_SMP_PAIR_STATE_PER_SC_WAIT_RANDOM,
    BLE_HOST_SMP_PAIR_STATE_PER_SC_WAIT_DHKEY,
    // peripheral secure connections passkey entry only.
    BLE_HOST_SMP_PAIR_STATE_PER_SC_WAIT_CONFIRM_I,
    BLE_HOST_SMP_PAIR_STATE_PER_SC_WAIT_RANDOM_I,
    // central secure connections mode only.
    BLE_HOST_SMP_PAIR_STATE_CEN_SC_SEND_PUBLIC_KEY,
    BLE_HOST_SMP_PAIR_STATE_CEN_SC_WAIT_CONFIRM,
    BLE_HOST_SMP_PAIR_STATE_CEN_SC_WAIT_RANDOM,
    BLE_HOST_SMP_PAIR_STATE_CEN_SC_WAIT_DHEKY_CHECK,
    BLE_HOST_SMP_PAIR_STATE_CEN_SC_WAIT_CONFIRM_I,
    BLE_HOST_SMP_PAIR_STATE_CEN_SC_WAIT_RANDOM_I,

    // central all mode used.
    BLE_HOST_SMP_PAIR_STATE_CEN_WAIT_RSP,

    BLE_HOST_SMP_PAIR_STATE_DONE,           // pairing done.
    BLE_HOST_SMP_PAIR_STATE_ALL_STATE = 0x0F,

    BLE_HOST_SMP_PAIR_STATE_WAIT_DHKEY = 1 << 4,   // wait dhkey.
    BLE_HOST_SMP_PAIR_STATE_WAIT_PUBLIC_KEY = 1 << 5,   // wait public key.
    BLE_HOST_SMP_PAIR_STATE_WAIT_INPUT = 1 << 7,   // wait user input.
    BLE_HOST_SMP_PAIR_STATE_WAIT_OOB = 1 << 6,   // wait oob data.
};

enum ble_host_smp_event_id {
    BLE_HOST_SMP_EVENT_NULL,
    BLE_HOST_SMP_EVENT_RECV_CONFIRM,
    BLE_HOST_SMP_EVENT_RECV_RANDOM,

    BLE_HOST_SMP_EVENT_RECV_PUBLIC_KEY,
    BLE_HOST_SMP_EVENT_RECV_DHKEY,
};

/**
 * @brief       Run the legacy pairing state function based on current state.
 * @param[in]   p_smp_conn_info    - pointer to the SMP connection information.
 * @return      none.
 */
void ble_host_smp_legacy_pair_state_func_run(struct ble_host_smp_conn_info *p_smp_conn_info);

/**
 * @brief       Run the secure connections pairing state function based on current state.
 * @param[in]   p_smp_conn_info    - pointer to the SMP connection information.
 * @return      none.
 */
void ble_host_smp_secure_connections_state_func_run(struct ble_host_smp_conn_info *p_smp_conn_info);

/**
 * @brief       Start encryption for central role using LTK.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   random          - the random number (not used, set to 0x00).
 * @param[in]   ediv            - the encrypted diversifier (not used, set to 0x00).
 * @param[in]   ltk             - pointer to the 16-byte Long Term Key.
 * @return      none.
 */
void ble_host_smp_central_start_encryption(uint16_t conn_handle, uint64_t random, uint16_t ediv, const uint8_t ltk[16]);

/**
 * @brief       Finish the pairing process and clean up resources.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   reason          - the pairing finish reason (SMP_PAIRING_SUCCESS or error code).
 * @return      none.
 */
void ble_host_smp_pairing_finish(uint16_t conn_handle, uint8_t reason);

/**
 * @brief       Send key distribution information to the peer.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   smp_info       - pointer to the SMP connection information.
 * @return      none.
 */
void ble_host_smp_key_distribution_send(uint16_t conn_handle, struct ble_host_smp_conn_info *smp_info);

/**
 * @brief       Process key distribution after encryption is established.
 * @param[in]   conn            - pointer to the connection structure.
 * @param[in]   smp_info        - pointer to the SMP connection information.
 * @return      none.
 */
void ble_host_smp_key_distribution(struct ble_host_conn *conn, struct ble_host_smp_conn_info *smp_info);

/**
 * @brief       Get the BD address and address type.
 * @param[in]   conn_handle    - the connection handle.
 * @param[out]  addr_type       - pointer to store the address type.
 * @param[out]  bd_addr         - pointer to store the 6-byte BD address.
 * @return      none.
 */
void ble_host_smp_get_bd_addr(uint16_t conn_handle, uint8_t *addr_type, uint8_t bd_addr[6]);

/**
 * @brief       Check if pairing is finished and perform necessary actions.
 * @param[in]   smp_info        - pointer to the SMP connection information.
 * @param[in]   is_central      - true if central role, false if peripheral role.
 * @return      none.
 */
void ble_host_smp_check_pairing_finish(struct ble_host_smp_conn_info *smp_info, bool is_central);

/**
 * @brief       Send pairing failed message to the peer.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   reason          - the pairing failed reason.
 * @return      BLE_HOST_ERR_SUCC if successful, otherwise an error code.
 */
int ble_host_smp_send_pairing_failed(uint16_t conn_handle, enum smp_pairing_failed_reason reason);

/**
 * @brief       Store a new pairing information.
 * @param[in]   smp_info        - pointer to the SMP connection information.
 * @return      pointer to the stored pairing key, or NULL if storage failed.
 */
struct ble_host_smp_store_key *ble_host_smp_store_new_pairing(const struct ble_host_smp_conn_info *smp_info);

/**
 * @brief       Get pairing information for peripheral role by address, EDIV, and random number.
 * @param[in]   addr_type       - the address type.
 * @param[in]   addr            - pointer to the 6-byte address.
 * @param[in]   ediv            - the encrypted diversifier.
 * @param[in]   rand            - the random number.
 * @return      pointer to the pairing key if found and matched, NULL otherwise.
 */
struct ble_host_smp_store_key *ble_host_smp_store_peripheral_get_pairing_info(uint8_t addr_type, const uint8_t addr[6], uint16_t ediv, uint64_t rand);
