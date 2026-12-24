/********************************************************************************************************
 * @file    ble_gap_evt_dispatch_internal.h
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

#define BLE_HOST_GAP_DST_EVENT_ID_START 0x10000

enum ble_host_gap_dst_id {
    BLE_HOST_GAP_DST_ID_START,
    BLE_HOST_GAP_DST_L2CAP_SMP,
    BLE_HOST_GAP_DST_CIS_PERIPHERAL,
    BLE_HOST_GAP_DST_CIS,
    BLE_HOST_GAP_DST_ACL_PERIPHERAL,
    BLE_HOST_GAP_DST_ACL_CENTRAL,
    BLE_HOST_GAP_DST_SCAN,       /** < Include legacy scan and extended scan events. */
    BLE_HOST_GAP_DST_PA_SYNC,    /** < Include periodic advertising events. */
    BLE_HOST_GAP_DST_BIG,        /** < Include BIG Broadcast events. */
    BLE_HOST_GAP_DST_BIG_SYNC,   /** < Include big info and BIG Synchronization events. */
    BLE_HOST_GAP_DST_ID_MAX,
};

/******** BLE SMP internal events **********/
enum ble_host_gap_smp_evt_type {
    BLE_HOST_GAP_SMP_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_EVT_LE_LTK_REQUEST,     /** < Controller report HCI LE Long Term Key Request event. */
    /** < Controller report HCI Encryption Change event, data refer to struct ble_host_gap_evt_le_encrypt_change */
    BLE_GAP_SMP_EVT_LE_ENCRYPT_CHANGE,
};

struct ble_host_gap_evt_le_ltk_request {
    uint16_t conn_handle;       /** < Connection handle. */
    uint64_t rand;              /** < Random number. */
    uint16_t ediv;              /** < Encrypted Diversifier. */
};

/********** BLE ACL central internal events **********/
enum ble_gap_acl_evt_type {
    BLE_HOST_GAP_ACL_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_ACL_EVT_ACL_CONNECT,             /** < Controller report HCI LE ACL Established event. */
};

struct ble_host_gap_evt_acl_evt_connect {
    /** ACL connect handle */
    uint16_t conn_handle;
    uint8_t status;             /** < Status of connection establishment. BT_ERR_SUCCESS. */
};
/********** BLE CIS peripheral internal events **********/
enum ble_host_gap_cis_evt_type {
    BLE_HOST_GAP_CIS_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_CIS_EVT_CIS_PERIPHERAL_REQUEST,  /** < Controller report HCI LE CIS Request event. */
    BLE_HOST_GAP_CIS_EVT_CIS_ESTABLISHED,         /** < Controller report HCI LE CIS Established event. */
    BLE_HOST_GAP_CIS_EVT_DISCONNECT,              /** < Controller report HCI Disconnect event. */
};

// must == struct ble_host_gap_cis_peripheral_evt_established
struct ble_host_gap_evt_cis_established {
    uint16_t cis_conn_handle;   /** < CIS connection handle. */
    uint8_t status;             /** < Status of CIS establishment. 0x00 - success, other - failure. */
    uint8_t nse;                /** < Maximum number of subevents in each CIS. */
    uint16_t iso_interval;      /** < ISO interval. range 0x0004 to 0x0C80, unit 1.25ms. */
    uint32_t cig_sync_delay;    /** < CIG synchronization delay. range 0x0000EA to 0x7FFFFF, unit 1us. */
    uint32_t cis_sync_delay;    /** < CIS synchronization delay. range 0x0000EA to 0x7FFFFF, unit 1us. */
    struct transmit_param_temp {
        uint8_t phy;                /** < PHY. 0x01 - BLE 1M, 0x02 - BLE 2M, 0x03 - BLE Coded. */
        uint8_t bn;                 /** < The Burst Number. range 0x01 to 0x0F, 0x00 mean no isochronous data. */
        uint8_t ft;                 /** < The Flush Timeout. range 0x01 to 0xFF. */
        uint16_t max_pdu_size;      /** < Maximum PDU size. range 0x0000 to 0x00FB. */
        uint32_t transport_latency; /** < Transport latency. range 0x0000EA to 0x7FFFFF, unit 1us. */
    }c_to_p, p_to_c;
};

// must == struct ble_host_gap_cis_peripheral_evt_central_request
struct ble_host_gap_evt_cis_peripheral_request {
    uint16_t acl_conn_handle;   /** < ACL connection handle. */
    uint16_t cis_conn_handle;   /** < CIS connection handle. */
    uint8_t cig_id;             /** < CIG ID. */
    uint8_t cis_id;             /** < CIS ID. */
};

// must == ble_host_gap_cis_peripheral_evt_cis_disconnected
struct ble_host_gap_evt_disconnect {
    uint16_t conn_handle;   /** < Connection handle. */
    uint8_t reason;          /** < Reason of disconnection. */
};

enum ble_host_gap_scan_evt_type {
    BLE_HOST_GAP_SCAN_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_SCAN_EVT_ADV_REPORT,            /** < Controller report HCI LE Advertising Report event. */
    BLE_HOST_GAP_SCAN_EVT_DIRECTED_ADV_REPORT,   /** < Controller report HCI LE Directed Advertising Report event. */
    BLE_HOST_GAP_SCAN_EVT_EXT_ADV_REPORT,        /** < Controller report HCI LE Extended Advertising Report event. */
};

struct ble_host_gap_evt_adv_report {
    uint8_t type;              /** < Event type. */
    uint8_t addr_type;          /** < Address type. */
    uint8_t addr[6];            /** < Address. */
    uint8_t direct_addr_type;
    uint8_t direct_addr[6];
    int8_t rssi;                /** < RSSI. */
    uint8_t data_len;           /** < Length of AD data that includes the advertising data amd scan response data. */
    const uint8_t *data;
};

struct ble_host_gap_evt_ext_adv_report {
    uint16_t type;              /** < Event type. */
    uint8_t addr_type;          /** < Address type. */
    uint8_t addr[6];            /** < Address. */
    uint8_t primary_phy;        /** < Primary PHY. */
    uint8_t secondary_phy;      /** < Secondary PHY. */
    uint8_t adv_sid;            /** < Advertising SID. */
    int8_t tx_power;            /** < Transmit power. */
    int8_t rssi;                /** < RSSI. */
    uint16_t pa_interval;       /** < Periodic advertising interval. */
    uint8_t direct_addr_type;   /** < Direct address type. */
    uint8_t direct_addr[6];     /** < Direct address. */
    uint8_t data_len;           /** < Length of AD data that includes the advertising data amd scan response data. */
    const uint8_t *data;
};

/********** BLE Periodic Advertising Sync internal events **********/
enum ble_host_gap_pa_sync_evt_type {
    BLE_HOST_GAP_PA_SYNC_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_PA_SYNC_ESTAB,                   /** < Controller report HCI LE Periodic Advertising Sync Established event. */
    BLE_HOST_GAP_PA_SYNC_LOST,                    /** < Controller report HCI LE Periodic Advertising Sync Lost event. */
    BLE_HOST_GAP_PA_SYNC_ADV_REPORT,              /** < Controller report HCI LE Periodic Advertising Report event. */
    BLE_HOST_GAP_PA_SYNC_PAST_RECV,               /** < Controller report HCI LE Periodic Advertising Sync Transfer Received event. */
    BLE_HOST_GAP_PA_SYNC_ESTAB_V2,                /** < Controller report HCI LE Periodic Advertising Sync Established V2 event. */
    BLE_HOST_GAP_PA_SYNC_ADV_REPORT_V2,           /** < Controller report HCI LE Periodic Advertising Report V2 event. */
    BLE_HOST_GAP_PA_SYNC_PAST_RECV_V2,            /** < Controller report HCI LE Periodic Advertising Sync Transfer Received V2 event. */
};

struct ble_host_gap_pa_sync_estab {
    uint8_t status;             /** < Status of periodic advertising synchronization establishment. */
    uint16_t sync_handle;       /** < Periodic advertising synchronization handle. */
    uint8_t addr_type;          /** < Address type. */
    uint8_t addr[6];            /** < Address. */
    uint8_t sid;                /** < SID. */
    uint8_t phy;                /** < PHY. */
    uint16_t interval;          /** < Periodic advertising interval. */
    uint8_t clock_accuracy;     /** < Advertising clock accuracy. */
};

struct ble_host_gap_pa_sync_lost {
    uint16_t sync_handle;       /** < Periodic advertising synchronization handle. */
};

struct ble_host_gap_pa_sync_adv_report {
    uint16_t sync_handle;       /** < Periodic advertising synchronization handle. */
    int8_t tx_power;            /** < TX power. */
    int8_t rssi;                /** < RSSI. */
    uint8_t data_status;        /** < Data status. */
    uint8_t data_len;           /** < Length of the data field. */
    const uint8_t *data;        /** < Data field. */
};

struct ble_host_gap_pa_sync_past_recv {
    uint8_t status;             /** < Status of periodic advertising synchronization establishment. */
    uint16_t acl_conn_handle;   /** < ACL connection handle. */
    uint16_t service_data;      /** < Service data. */
    uint16_t sync_handle;       /** < Periodic advertising synchronization handle. */
    uint8_t addr_type;          /** < Address type. */
    uint8_t addr[6];            /** < Address. */
    uint8_t sid;                /** < SID. */
    uint8_t phy;                /** < PHY. */
    uint16_t interval;          /** < Periodic advertising interval. */
    uint8_t clock_accuracy;     /** < Advertising clock accuracy. */
};

/********** BEI Broadcast internal events **********/
enum ble_host_gap_big_evt_type {
    BLE_HOST_GAP_BIG_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_BIG_EVT_CREATE_COMPLETE,
    BLE_HOST_GAP_BIG_EVT_TERMINATE_COMPLETE,
};

struct ble_host_gap_big_evt_create_complete {
    uint8_t status;             /** < Status of BIG creation. */
    uint8_t big_handle;         /** < BIG handle. */
    uint32_t sync_delay;        /** < BIG synchronization delay, unit 1us. */
    uint32_t transport_latency; /** < Transport latency BIG, unit 1us. */
    uint8_t phy;                /** < PHY. */
    uint8_t nse;                /** < Number of SubEvents. */
    uint8_t bn;                 /** < Burst number. */
    uint8_t pto;                /** < Previous Transmission Offset. */
    uint8_t irc;                /** < Immediate Repetition Count. */
    uint16_t max_pdu_size;      /** < Maximum PDU size. */
    uint16_t iso_interval;      /** < ISO interval, unit 1.25ms. */
    uint8_t num_bis;            /** < Number of BIS instances. */
    uint16_t bis_handles[31];   /** < BIS handle. */
};

struct ble_host_gap_big_evt_terminate_complete {
    uint8_t reason;             /** < Reason of BIG termination. */
    uint8_t big_handle;         /** < BIG handle. */
};

/********** BLE BIG Sync internal events **********/
enum ble_host_gap_big_sync_evt_type {
    BLE_HOST_GAP_BIG_SYNC_EVT_START = BLE_HOST_GAP_DST_EVENT_ID_START,
    BLE_HOST_GAP_BIG_SYNC_BIG_INFO,
    BLE_HOST_GAP_BIG_SYNC_ESTAB,
    BLE_HOST_GAP_BIG_SYNC_LOST,
};

struct ble_host_gap_big_sync_big_info {
    uint16_t sync_handle;       /** < PA synchronization handle. */
    uint8_t num_bis;            /** < Number of BIS instances. */
    uint8_t nse;                /** < Number of SubEvents. */
    uint16_t iso_internval;     /** < ISO interval, unit 1.25ms. */
    uint8_t bn;                 /** < Burst number. */
    uint8_t pto;                /** < Previous Transmission Offset. */
    uint8_t irc;                /** < Immediate Repetition Count. */
    uint16_t max_pdu_size;      /** < Maximum PDU size. */
    uint32_t sdu_interval;      /** < SDU interval, unit 1us. */
    uint16_t max_sdu_size;      /** < Maximum SDU size. */
    union {
        struct {
            uint8_t le_1M_PHY : 1;
            uint8_t le_2M_PHY : 1;
            uint8_t le_Coded_PHY : 1;
            uint8_t phy_rfu : 5;
        };
        uint8_t phy_mask;
    };

    bool framed;                /** < Framed or unframed. */
    bool encrypted;             /** < Encrypted or not. */
};

struct ble_host_gap_big_sync_estab {
    uint8_t status;             /** < Status of BIG synchronization establishment. */
    uint16_t big_handle;        /** < BIG synchronization handle. */
    uint32_t transport_latency; /** < Transport latency BIG, unit 1us. */
    uint8_t nse;                /** < Number of SubEvents. */
    uint8_t bn;                 /** < Burst number. */
    uint8_t pto;                /** < Previous Transmission Offset. */
    uint8_t irc;                /** < Immediate Repetition Count. */
    uint16_t max_pdu_size;      /** < Maximum PDU size. */
    uint16_t iso_internval;     /** < ISO interval, unit 1.25ms. */
    uint8_t num_bis;            /** < Number of BIS instances. */
    uint16_t bis_handles[31];   /** < BIS handle. */
};

struct ble_host_gap_big_sync_lost {
    uint8_t big_handle;         /** < BIG synchronization handle. */
    uint8_t reason;             /** < Reason of BIG synchronization lost. */
};

/**
 * @brief       BLE host GAP directed event handler function pointer type.
 * @param[in]   event_id    - the event ID.
 * @param[in]   data        - the event data pointer.
 * @return      none.
 */
typedef void (*ble_host_gap_dir_evt_handler)(uint32_t event_id, const void *data);

/**
 * @brief       Dispatch BLE host GAP event to all subscribers.
 * @param[in]   type        - the event type.
 * @param[in]   event_id    - the event ID.
 * @param[in]   data        - the event data pointer.
 * @return      none.
 */
void ble_host_gap_evt_dispatch(enum ble_host_gap_evt_type type, uint32_t event_id, const void *data);

/**
 * @brief       Dispatch BLE host GAP directed event to the registered handler.
 * @param[in]   dst_id      - the destination ID.
 * @param[in]   event_id    - the event ID.
 * @param[in]   data        - the event data pointer.
 * @return      none.
 */
void ble_host_gap_dir_evt_dispatch(enum ble_host_gap_dst_id dst_id, uint32_t event_id, const void *data);

/**
 * @brief       Register a directed event handler for a specific destination ID.
 * @param[in]   dst_id      - the destination ID.
 * @param[in]   handler     - the event handler function pointer.
 * @return      none.
 */
void ble_host_gap_register_dir_evt(enum ble_host_gap_dst_id dst_id, ble_host_gap_dir_evt_handler handler);

/**
 * @brief       Unregister the directed event handler for a specific destination ID.
 * @param[in]   dst_id      - the destination ID.
 * @return      none.
 */
void ble_host_gap_unregister_dir_evt(enum ble_host_gap_dst_id dst_id);
