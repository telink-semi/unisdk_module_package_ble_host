/********************************************************************************************************
 * @file    ascsc_internal.h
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

#ifndef BLE_ASCS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_ASCS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

#ifndef BLE_ASCS_CLIENT_MAX_SINK_ASE_COUNT
#define BLE_ASCS_CLIENT_MAX_SINK_ASE_COUNT      2
#endif

#ifndef BLE_ASCS_CLIENT_MAX_SOURCE_ASE_COUNT
#define BLE_ASCS_CLIENT_MAX_SOURCE_ASE_COUNT    2
#endif

/***** ASCS Client defines ******/
struct ble_ascsc_ase_info {
    uint8_t ase_id;
    uint8_t state; //Refer to AUDIO_ASE_STATE_ENUM
    uint8_t dir;   //Refer to Audio Direction in audio_define.h

    // Codec configure parameters

    uint8_t unframed_not_supp; /* 0: Unframed ISOAL PDUs supported; 1:Unframed ISOAL PDUs not supported */
    uint8_t preferred_rtn;    /* Server preferred value for the Retransmission_Number parameter */
    uint8_t preferred_phy;    //Formatted as a bitfield, the server may set multiple bits in the Preferred_PHY bitfield
    uint16_t max_transport_latency; /** < Max_Transport_Latency parameter value written by the client for this ASE */

    // CIG parameters decide use
    uint32_t pref_min_presentation_delay; //0: no preference
    uint32_t pref_max_presentation_delay; //0: no preference
    uint32_t min_presentation_delay;
    uint32_t max_presentation_delay;

    uint8_t cig_id;           // CIG_ID parameter value written by the client for this ASE
    uint8_t cis_id;           // CIS_ID parameter value written by the client for this ASE
    uint8_t phy;             // PHY parameter value written by the client for this ASE
    uint8_t rtn;             // Retransmission_Number
    uint16_t max_sdu;          // Max_SDU parameter value written by the client for this ASE
    uint8_t framing;         // Framing parameter value written by the client for this ASE

    uint32_t presentation_delay; // Presentation delay parameter value being requested by the client for this ASE, Units: us
    uint32_t sdu_interval;     // SDU_Interval, Range: 0x0000FF~0x0FFFFF


    union {
        struct {
            struct lea_codec_id codec_id;
            struct lea_codec_spec_config_param codec_cfg;
        };
        struct ble_ase_codec_config target_codec;
        struct ble_ase_qos_config target_qos;
        // struct ase_enable          target_enable;
        // struct ase_update_metadata target_update_metadata;
        struct lea_metadata_param target_metadata;
    };
};

struct ble_ascs_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t ase_control_point_handle;      /** < ASE Control Point Characteristic value handle */

    uint16_t sink_ase_handle[BLE_ASCS_CLIENT_MAX_SINK_ASE_COUNT];   /** < Sink ASE Characteristic value handle */
    uint16_t source_ase_handle[BLE_ASCS_CLIENT_MAX_SOURCE_ASE_COUNT]; /** < Source ASE Characteristic value handle */

    uint16_t conn_handle;

    uint8_t sink_ase_number;
    uint8_t sink_ase_index;
    uint8_t source_ase_number;
    uint8_t source_ase_index;

    struct ble_ascsc_ase_info *p_sink_ase_info[BLE_ASCS_CLIENT_MAX_SINK_ASE_COUNT];
    struct ble_ascsc_ase_info *p_source_ase_info[BLE_ASCS_CLIENT_MAX_SOURCE_ASE_COUNT];
};

struct ble_ascs_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_ascs_client *p_ascs_client[BLE_ASCS_CLIENT_SUPPORT_MAX_COUNT];
};

enum {
    ASE_STATE_IDLE = 0x00,
    ASE_STATE_CODEC_CFG = 0x01,
    ASE_STATE_QOS_CFG = 0x02,
    ASE_STATE_ENABLING = 0x03,
    ASE_STATE_STREAMING = 0x04,
    ASE_STATE_DISABLING = 0x05,
    ASE_STATE_RELEASING = 0x06,
    // ASE_STATE_STD_END = 0xFF,
    ASE_STATE_HIGH_CONFIG_CODEC,
    ASE_STATE_WAIT_OP_CONFIG_CODEC,
    ASE_STATE_RECV_NTF_CONFIG_CODEC,
    ASE_STATE_HIGH_CONFIG_QOS,
    ASE_STATE_WAIT_OP_CONFIG_QOS,
    ASE_STATE_RECV_NTF_CONFIG_QOS,
    ASE_STATE_HIGH_ENABLE,
    ASE_STATE_WAIT_OP_ENABLE,
    ASE_STATE_RECV_NTF_ENABLE,
    ASE_STATE_HIGH_RECV_START_READY,
    ASE_STATE_WAIT_OP_START_READY,
    ASE_STATE_RECV_NTF_START_READY,
    ASE_STATE_HIGH_DISABLE,
    ASE_STATE_WAIT_OP_DISABLE,
    ASE_STATE_RECV_NTF_DISABLE,
    ASE_STATE_HIGH_RECV_STOP_READY,
    ASE_STATE_WAIT_OP_RECV_STOP_READY,
    ASE_STATE_RECV_NTF_RECV_STOP_READY,
    ASE_STATE_HIGH_UPDATE_METADATA,
    ASE_STATE_WAIT_OP_UPDATE_METADATA,
    ASE_STATE_RECV_NTF_UPDATE_METADATA,
    ASE_STATE_HIGH_RELEASE,
    ASE_STATE_WAIT_OP_RELEASE,
    ASE_STATE_RECV_NTF_RELEASE,
};

enum ascsc_ase_event {
    ASE_EVENT_HIGH_CONFIG_CODEC,
    ASE_EVENT_SEND_CONFIG_CODEC,
    ASE_EVENT_HIGH_CONFIG_QOS,
    ASE_EVENT_SEND_CONFIG_QOS,
    ASE_EVENT_HIGH_ENABLE,
    ASE_EVENT_SEND_ENABLE,
    ASE_EVENT_HIGH_RECV_START_READY,
    ASE_EVENT_SEND_RECV_START_READY,
    ASE_EVENT_HIGH_DISABLE,
    ASE_EVENT_SEND_DISABLE,
    ASE_EVENT_HIGH_RECV_STOP_READY,
    ASE_EVENT_SEND_RECV_STOP_READY,
    ASE_EVENT_HIGH_UPDATE_METADATA,
    ASE_EVENT_SEND_UPDATE_METADATA,
    ASE_EVENT_HIGH_RELEASE,
    ASE_EVENT_SEND_RELEASE,
    ASE_EVENT_HIGH_WAIT_IDLE,
    // ASE_EVENT_HIGH_RECV_STOP_READY,
    ASE_EVENT_NTF_RESULT_START = 0x20,
    ASE_EVENT_NTF_CONFIG_CODEC,
    ASE_EVENT_NTF_CONFIG_QOS,
    ASE_EVENT_NTF_ENABLE,
    ASE_EVENT_NTF_RECV_START_READY,
    ASE_EVENT_NTF_DISABLE,
    ASE_EVENT_NTF_RECV_STOP_READY,
    ASE_EVENT_NTF_UPDATE_METADATA,
    ASE_EVENT_NTF_RELEASE,
    ASE_EVENT_RECV_STATE_START = 0x40,
    ASE_EVENT_RECV_IDLE = ASE_EVENT_RECV_STATE_START,
    ASE_EVENT_RECV_CODEC_CONFIGURED,
    ASE_EVENT_RECV_QOS_CONFIGURED,
    ASE_EVENT_RECV_ENABLING,
    ASE_EVENT_RECV_STREAMING,
    ASE_EVENT_RECV_DISABLING,
    ASE_EVENT_RECV_RELEASING,
    ASE_EVENT_NTF_FALSE_RESULT_START = 0x60,
    ASE_EVENT_NTF_FALSE_CONFIG_CODEC,
    ASE_EVENT_NTF_FALSE_CONFIG_QOS,
    ASE_EVENT_NTF_FALSE_ENABLE,
    ASE_EVENT_NTF_FALSE_RECV_START_READY,
    ASE_EVENT_NTF_FALSE_DISABLE,
    ASE_EVENT_NTF_FALSE_RECV_STOP_READY,
    ASE_EVENT_NTF_FALSE_UPDATE_METADATA,
    ASE_EVENT_NTF_FALSE_RELEASE,
};

typedef unsigned char ascsc_ase_event_t;

#define BLE_ASCS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(ascs, uuid, characteristic)
#define BLE_ASCS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(ascs, uuid, characteristic)
#define BLE_ASCS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(ascs, uuid, characteristic)

#define BLE_FUNC_ASCS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(ascs, ASCS, characteristic)

#define BLE_FUNC_ASCS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(ascs, ASCS, characteristic)
#define BLE_FUNC_ASCS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(ascs, ASCS, characteristic)