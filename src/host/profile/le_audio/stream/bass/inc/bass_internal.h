/********************************************************************************************************
 * @file    bass_internal.h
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

/* <<BASS_v1.0.pdf>> Page 12, Table 3.2:  Broadcast Audio Scan Control Point opcodes */
enum bass_control_opcode {
    BASS_OPCODE_REMOTE_SCAN_STOPPED = 0x00,
    BASS_OPCODE_REMOTE_SCAN_STARTED = 0x01,
    BASS_OPCODE_ADD_SOURCE = 0x02,
    BASS_OPCODE_MODIFY_SOURCE = 0x03,
    BASS_OPCODE_SET_BROADCAST_CODE = 0x04,
    BASS_OPCODE_REMOVE_SOURCE = 0x05,
};

/* <<BASS_v1.0.pdf>> Page 7, Table 1.2: Application error codes */
enum bass_application_error_code {
    BASS_ERR_OPCODE_NOT_SUPP = 0x80,
    BASS_ERR_INVALID_SOURCE_ID = 0x81,
};

enum bass_adv_addr_type {
    BASS_ADV_ADDR_TYPE_PUBLIC = 0x00,
    BASS_ADV_ADDR_TYPE_RANDOM = 0x01,
};

#define BASS_CHECK_ADV_ADDR_TYPE(type) \
    ((type) == BASS_ADV_ADDR_TYPE_PUBLIC || (type) == BASS_ADV_ADDR_TYPE_RANDOM)

#define BASS_CHECK_ADV_SID(sid)          ((sid) <= 0x0F)

#define BASS_CHECK_PA_SYNC_CMD(cmd) \
    ((cmd) == BASS_NOT_SYNC_TO_PA || (cmd) == BASS_SYNC_TO_PA_PAST_AVA || (cmd) == BASS_SYNC_TO_PA_PAST_NOT_AVA)

#define BASS_PA_INTERVAL_UNKNOWN        0xFFFF
#define BASS_BIS_SYNC_NO_PREFERENCE     0xFFFFFFFF

enum bass_pa_sync_state {
    BASS_PA_STATE_NOT_SYNC_TO_PA = 0x00,
    BASS_PA_STATE_SYNCINFO_REQUEST = 0x01,
    BASS_PA_STATE_SYNC_TO_PA = 0x02,
    BASS_PA_STATE_FAILED_TO_SYNC_TO_PA = 0x03,
    BASS_PA_STATE_NO_PAST = 0x04,
};

enum bass_big_encryption_state {
    BASS_BIG_NOT_ENCRYPTED = 0x00,
    BASS_BIG_BROADCAST_CODE_REQUIRED = 0x01,
    BASS_BIG_DECRYPTING = 0x02,
    BASS_BIG_BAD_CODE = 0x03,
};

/* Remote Scan Stopped operation */
struct bass_remote_scan_stopped_format {
    uint8_t opcode;
};

/* Remote Scan Started operation */
struct bass_remote_scan_started_format {
    uint8_t opcode;
};

/* Add Source operation */
struct bass_subgroup_format {
    uint32_t bis_sync;     /* Refer to BLT_AUDIO_BIS_SYNC_ENUM or BLT_AUDIO_BIS_SYNC_STATE_ENUM  */
    uint8_t  metadata_len;
    uint8_t  metadata[0]; /* LTV-formatted Metadata */
}__attribute__((packed));

struct bass_add_source_format {
    uint8_t opcode;
    uint8_t adv_address_type;
    uint8_t adv_address[6];
    uint8_t adv_sid;
    uint8_t broadcast_id[3];
    uint8_t pa_sync;     /* Refer to BLT_AUDIO_PA_SYNC_ENUM */
    uint16_t pa_interval; /* 0xFFFF: PA_Interval unknown */
    uint8_t num_subgroups;
    struct bass_subgroup_format subgroup[0]; /* bisSync[i] */
}__attribute__((packed));

/* Modify Source operation */
struct bass_modify_source_format {
    uint8_t opcode;
    uint8_t source_id;
    uint8_t pa_sync;     /* refer to BLT_AUDIO_PA_SYNC_ENUM */
    uint16_t pa_interval; /* 0xFFFF: PA_Interval unknown */
    uint8_t num_subgroups;
    struct bass_subgroup_format subgroup[0]; /* bisSync[i] */
}__attribute__((packed));

/* Set Broadcast_Code operation */
struct bass_set_broadcast_code_format {
    uint8_t opcode;
    uint8_t source_id;
    uint8_t broadcast_code[16]; /* Broadcast_Code */
};

/* Remove Source operation */
struct bass_remove_source_format {
    uint8_t opcode;
    uint8_t source_id;
};

/* Broadcast Receive State */
struct bass_broadcast_receive_state_format {
   /* BCST source concerned parameters */
    uint8_t source_id;
    uint8_t addr_type;
    uint8_t addr[6];
    uint8_t adv_sid;
    uint8_t broadcast_id[3];
    uint8_t pa_sync_state;
    uint8_t big_encryption;
    union {
        struct {
            uint8_t num_subgroups;
            struct bass_subgroup_format subgroups[0];
        };
        struct {
            uint8_t bad_code[16];
            uint8_t num_subgroups_bad;
            struct bass_subgroup_format subgroups_bad[0];
        };
    };
}__attribute__((packed));
