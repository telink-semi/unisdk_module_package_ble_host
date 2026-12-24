/********************************************************************************************************
 * @file    bap_uc_internal.h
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

#ifndef BAPUC_SUPPORT_MAX_ASE_NUM
#define BAPUC_SUPPORT_MAX_ASE_NUM       4
#endif

#define BAPUC_STATE_FAILED_OFFSET        1
#define BAPUC_STATE_SUCCESS_OFFSET      2

enum ble_bapuc_state {
    BAPUC_STATE_NULL = 0x00,
    /* state struct
        send operate,   offset 0
        operate failed, offset 1
        recv expected state, offset 2
    */
    BAPUC_STATE_SEND_CODEC_CONFIG,
    BAPUC_STATE_CODEC_CONFIG_FAILED = BAPUC_STATE_SEND_CODEC_CONFIG + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_CODEC_CONFIG = BAPUC_STATE_SEND_CODEC_CONFIG + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_QOS_CONFIG,
    BAPUC_STATE_QOS_CONFIG_FAILED = BAPUC_STATE_SEND_QOS_CONFIG + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_QOS_CONFIG = BAPUC_STATE_SEND_QOS_CONFIG + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_ENABLE,
    BAPUC_STATE_ENABLING_FAILED = BAPUC_STATE_SEND_ENABLE + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_ENABLING = BAPUC_STATE_SEND_ENABLE + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_RECEIVER_START_READY,
    BAPUC_STATE_STREAMING_FAILED = BAPUC_STATE_SEND_RECEIVER_START_READY + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_STREAMING = BAPUC_STATE_SEND_RECEIVER_START_READY + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_DISABLE,
    BAPUC_STATE_DISABLING_FAILED = BAPUC_STATE_SEND_DISABLE + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_DISABLING = BAPUC_STATE_SEND_DISABLE + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_RECEIVER_STOP_READY,
    BAPUC_STATE_RECEIVER_STOP_FAILED = BAPUC_STATE_SEND_RECEIVER_STOP_READY + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_RECEIVER_STOP = BAPUC_STATE_SEND_RECEIVER_STOP_READY + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_UPDATE_METADATA,
    BAPUC_STATE_UPDATE_METADATA_FAILED = BAPUC_STATE_SEND_UPDATE_METADATA + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_UPDATE_METADATA = BAPUC_STATE_SEND_UPDATE_METADATA + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_RELEASE,
    BAPUC_STATE_RELEASING_FAILED = BAPUC_STATE_SEND_RELEASE + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_RELEASING = BAPUC_STATE_SEND_RELEASE + BAPUC_STATE_SUCCESS_OFFSET,

    BAPUC_STATE_SEND_WAIT_IDLE,
    BAPUC_STATE_IDLE_FAILED = BAPUC_STATE_SEND_WAIT_IDLE + BAPUC_STATE_FAILED_OFFSET,
    BAPUC_STATE_RECV_IDLE = BAPUC_STATE_SEND_WAIT_IDLE + BAPUC_STATE_SUCCESS_OFFSET,
};

typedef unsigned char bapuc_state_t;

struct ble_bapuc_ase_config_param {
    uint8_t ase_id;
    bapuc_state_t ase_state;
};

struct ble_bapuc_operate_all_param {
    STAILQ_ENTRY(ble_bapuc_operate_all_param) next;
    uint16_t conn_handle;
    bapuc_state_t total_state;
    uint8_t ase_num;
    void *user_data;
    ble_bapuc_operate_callback callback;
    struct ble_bapuc_ase_config_param ase_config[BAPUC_SUPPORT_MAX_ASE_NUM];
};
