/********************************************************************************************************
 * @file    ascs_internal.h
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

enum lea_ascs_ase_state {
    ASCS_ASE_STATE_IDLE = 0x00,
    ASCS_ASE_STATE_CODEC_CFG = 0x01,
    ASCS_ASE_STATE_QOS_CFG = 0x02,
    ASCS_ASE_STATE_ENABLING = 0x03,
    ASCS_ASE_STATE_STREAMING = 0x04,
    ASCS_ASE_STATE_DISABLING = 0x05,
    ASCS_ASE_STATE_RELEASING = 0x06,
};

/* <<ASCS_v1.0.pdf>> Page 24, Table 4.6: ASE Control operations */
enum lea_ascs_ase_ctrl_opcode {
    ASCS_OPCODE_CONFIG_CODEC = 0x01,
    ASCS_OPCODE_CONFIG_QOS = 0x02,
    ASCS_OPCODE_ENABLE = 0x03,
    ASCS_OPCODE_RECV_START_READY = 0x04,
    ASCS_OPCODE_DISABLE = 0x05,
    ASCS_OPCODE_RECV_STOP_READY = 0x06,
    ASCS_OPCODE_UPDATE_METADATA = 0x07,
    ASCS_OPCODE_RELEASE = 0x08,
    /* AUDIO_ASCS_OPCODE_CONFIG_RELEASED = "-": Releasing to Idle or Codec_cfg, allowed only when ASE_State = 0x06 */
};

#define LEA_ASCS_CHECK_OPCODE(opcode) ((opcode) >= ASCS_OPCODE_CONFIG_CODEC && (opcode) <= ASCS_OPCODE_RELEASE)

/* <<ASCS_v1.0.pdf>> Page 28, Table 5.1: ASE Control Point characteristic Response_Code and Reason values when notified */
enum lea_ascs_response_code {
    ASCS_RSP_CODE_SUCCESS = 0x0000,
    ASCS_RSP_CODE_UNSUPPORTED_OPCODE = 0x0001,
    ASCS_RSP_CODE_INVALID_LENGTH = 0x0002,
    ASCS_RSP_CODE_INVALID_ASE_ID = 0x0003,
    ASCS_RSP_CODE_INVALID_ASE_STATE = 0x0004,
    ASCS_RSP_CODE_INVALID_ASE_DIRECTION = 0x0005,
    ASCS_RSP_CODE_UNSUPP_AUDIO_CAPABILITY = 0x0006,

    ASCS_RSP_CODE_UNSUPP_CONFIG_PARAM = 0x0007, // need  AUDIO_ASCS_REASON_ENUM
    ASCS_RSP_CODE_REJECTED_CONFIG_PARAM = 0x0008, // need  AUDIO_ASCS_REASON_ENUM
    ASCS_RSP_CODE_INVALID_CONFIG_PARAM = 0x0009, // need  AUDIO_ASCS_REASON_ENUM

    ASCS_RSP_CODE_UNSUPP_METADATA = 0x000A,     // need  0xXX Value of the Metadata Type field in error
    ASCS_RSP_CODE_REJECTED_METADATA = 0x000B,     // need  0xXX Value of the Metadata Type field in error
    ASCS_RSP_CODE_INVALID_METADATA = 0x000C,     // need  0xXX Value of the Metadata Type field in error

    ASCS_RSP_CODE_INSUFFICIENT_RESOURCE = 0x000D,
    ASCS_RSP_CODE_UNSPECIFIED_ERROR = 0x000E,
};

enum lea_ascs_reason_enum {
    ASCS_REASON_SUCCESS = 0x00,
    ASCS_REASON_CODEC_ID = 0x01,
    ASCS_REASON_CODEC_SPEC_CONFIG = 0x02,
    ASCS_REASON_SDU_INTERVAL = 0x03,
    ASCS_REASON_FRAMING = 0x04,
    ASCS_REASON_PHY = 0x05,
    ASCS_REASON_MAX_SDU_SIZE = 0x06,
    ASCS_REASON_RETRANS_NUMBER = 0x07,
    ASCS_REASON_MAX_LATENCY = 0x08,
    ASCS_REASON_PRESENT_DELAY = 0x09,
    ASCS_REASON_INVALID_AES_CIS_MAPPING = 0x0A,
};

enum lea_ascs_qos_framing {
    LEA_ASCS_QOS_FRAMING_UNFRAMED = 0,
    LEA_ASCS_QOS_FRAMING_FRAMED,
};

enum lea_ascs_qos_phy {
    LEA_ASCS_QOS_PHY_LE_1M = 1U << 0,
    LEA_ASCS_QOS_PHY_LE_2M = 1U << 1,
    LEA_ASCS_QOS_PHY_LE_CODED = 1U << 2,
};

const char *ble_ascs_get_ase_opcode_string(uint8_t opcode);

const char *ble_ascs_get_response_code_string(uint8_t response_code);

const char *ble_ascs_get_reason_string(uint8_t response_code, uint8_t reason);

const char *ble_ascs_get_target_latency_string(uint8_t target_latency);

const char *ble_ascs_get_target_phy_string(uint8_t target_phy);

const char *ble_ascs_get_sampling_freq_string(uint8_t sampling_freq);

const char *ble_ascs_get_ase_state_string(uint8_t state);

struct ascs_write_ase_op_format {
    uint8_t opcode;
    uint8_t num_of_ases;
    uint8_t ase_param[0];
}__attribute__((packed));

/* <<ASCS_v1.0.pdf>> Page 29, Table 5.2: Config Codec operation format */
struct ascs_config_codec_op_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t target_latency;     /** < Target latency enum lea_ascs_target_latency */
    uint8_t target_phy;         /** < Target PHY enum lea_ascs_target_phy */
    struct lea_codec_id codec_id;   /** < Codec ID */
    uint8_t codec_spec_cfg_len;     /** < Codec specific configuration length */
    uint8_t codec_spec_cfg[LEA_CONFIG_TYPE_MAX_SIZE];  /** < Codec specific configuration, max = 19 bytes. */
} __attribute__((packed));

/** <<ASCS_v1.0.pdf>> Page 30, Table 5.3: Config QoS operation format */
struct ascs_config_qos_op_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t cig_id;             /** < CIG ID */
    uint8_t cis_id;             /** < CIS ID */
    uint8_t sdu_interval[3];    /** < SDU interval , range 0x0x0000FF - 0x0FFFFF */
    uint8_t framing;            /** < Framing flag , 0x00: unframed, 0x01: framed */
    uint8_t phy;                /** < PHY , enum lea_ascs_phy 0x01: LE 1M PHY, 0x02: LE 2M PHY, 0x04: LE Coded PHY */
    uint16_t max_sdu;           /** < Maximum SDU , range 0x0000 - 0x0FFF */
    uint8_t retransmission_num; /** < Retransmission number, range 0x00 - 0xFF */
    uint16_t max_tran_latency; /** < Maximum transport latency, range 0x0005 - 0x0FA0 */
    uint8_t presentation_delay[3]; /** < Presentation delay, range 0x000000 - 0xFFFFFF */
}__attribute__((packed));

struct ascs_with_metadata_op_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t metadata_len;       /** < Metadata length */
    uint8_t metadata[255];        /** < Metadata */
}__attribute__((packed));

/** <<ASCS_v1.0.pdf>> Page 31, Table 5.4: Enable operation format */
struct ascs_enable_op_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t metadata_len;       /** < Metadata length */
    uint8_t metadata[0];        /** < Metadata */
}__attribute__((packed));

struct ascs_single_command_op_format {
    uint8_t id;
}__attribute__((packed));

/** <<ASCS_v1.0.pdf>> Page 32, Table 5.5: Receive Start Ready operation format */
struct ascs_recv_start_ready_op_format {
    uint8_t id;                 /** < ASE ID */
}__attribute__((packed));

/** <<ASCS_v1.0.pdf>> Page 33, Table 5.6: Disable operation format */
struct ascs_disable_op_format {
    uint8_t id;                 /** < ASE ID */
}__attribute__((packed));

/** <<ASCS_v1.0.pdf>> Page 34, Table 5.7: Receive Stop Ready operation format */
struct ascs_recv_stop_ready_op_format {
    uint8_t id;                 /** < ASE ID */
}__attribute__((packed));

/** << ASCS_v1.0.pdf >> Page 34, Table 5.8: Update Metadata operation format */
struct ascs_update_metadata_op_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t metadata_len;       /** < Metadata length */
    uint8_t metadata[0];        /** < Metadata */
}__attribute__((packed));

/** << ASCS_v1.0.pdf >> Page 35, Table 5.9: Release operation format */
struct ascs_release_op_format {
    uint8_t id;                 /** < ASE ID */
}__attribute__((packed));

struct ascs_idle_state_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t state;              /** < ASE State */
}__attribute__((packed));

/**
 * < Structure representing additional ASE parameters when ASE_State = 0x01 (Codec Configured).
 * Refer to <<ASCS_v1.0.pdf>> Page 20, Table 4.3.
 * Total size: 39 bytes.
 */
struct ascs_codec_config_state_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t state;              /** < ASE State */
    uint8_t framing;                /** < Unframed support flag */
    uint8_t pref_phy;               /** < Preferred PHY */
    uint8_t pref_retransmit_num;    /** < Preferred retransmit number, Range: 0x00 - 0xFF */
    uint16_t max_transport_latency; /** < Maximum transport latency, Unit: ms, Range: 0x0005 - 0x0FA0 */

    uint8_t presentation_delay_min[3];  /** < Minimum presentation delay, Unit: us */
    uint8_t presentation_delay_max[3];  /** < Maximum presentation delay, Unit: us */
    uint8_t pref_presentation_delay_min[3]; /** < Preferred minimum presentation delay, Unit: us */
    uint8_t pref_presentation_delay_max[3]; /** < Preferred maximum presentation delay, Unit: us */

    struct lea_codec_id codec_id;      /** < Codec ID */
    uint8_t codec_spec_cfg_len;         /** < Codec specific configuration length */
    uint8_t codec_spec_cfg[LEA_CONFIG_TYPE_MAX_SIZE];         /** < Codec specific configuration, max = 19 bytes.
                                           Shall exist only if the Codec_Specific_Configuration_Length field is not 0x00. */
}__attribute__((packed));

/**
 * < Structure representing additional ASE parameters when ASE is in QoS Configured state.
 * Refer to <<ASCS_v1.0.pdf>> Page 20, Table 4.4.
 * Total size: 32 bytes.
 */
struct ascs_qos_config_state_format {
    uint8_t id;           /** < ASE ID */
    uint8_t state;        /** < ASE State */
    uint8_t cig_id;           /** < CIG ID */
    uint8_t cis_id;           /** < CIS ID */
    uint8_t sdu_interval[3];  /** < SDU interval */
    uint8_t framing;          /** < Framing flag */
    uint8_t phy;              /** < PHY */
    uint16_t max_sdu;         /** < Maximum SDU */
    uint8_t retransmission_num;       /** < Retransmission number */
    uint16_t max_tran_latency; /** < Maximum transport latency */
    uint8_t presentation_delay[3]; /** < Presentation delay */
}__attribute__((packed));

/**
 * < Structure representing additional ASE parameters when ASE is in Enabling, Streaming, Disabling.
 * Refer to <<ASCS_v1.0.pdf>> Page 22, Table 4.5.
 *
 */
struct ascs_other_state_format {
    uint8_t id;          /** < ASE ID */
    uint8_t state;       /** < ASE State */
    uint8_t cig_id;          /** < CIG ID */
    uint8_t cis_id;          /** < CIS ID */
    uint8_t metadata_len;    /** < Metadata length */
    uint8_t metadata[METADATA_SUPP_BUFF_SIZE]; /** < Metadata */
}__attribute__((packed));

#define ascs_enabling_state_format   ascs_other_state_format
#define ascs_streaming_state_format  ascs_other_state_format
#define ascs_disabling_state_format  ascs_other_state_format

struct ascs_releasing_state_format {
    uint8_t id;          /** < ASE ID */
    uint8_t state;       /** < ASE State */
}__attribute__((packed));

struct ascs_ase_state_format {
    uint8_t id;                 /** < ASE ID */
    uint8_t state;              /** < ASE State */
}__attribute__((packed));

