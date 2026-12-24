/********************************************************************************************************
 * @file    bap_sink_internal.h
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

enum bap_sink_pa_state {
    PA_SYNC_STATE_IDLE,
    PA_SYNC_STATE_SYNCING,
    PA_SYNC_STATE_SYNC_WAIT_PAST,
    PA_SYNC_STATE_SYNCED,
};

enum bap_sink_big_state {
    BIG_SYNC_STATE_IDLE,
    BIG_SYNC_STATE_START,
    BIG_SYNC_STATE_SYNCING,
    BIG_SYNC_STATE_WAIT_BROADCAST_CODE,
    BIG_SYNC_STATE_FAILED,
    BIG_SYNC_STATE_SYNCED,
};

struct bap_sink_all_state {
    uint16_t acl_conn_handle;

    uint8_t source_id;  /** < Not Used. */

    uint8_t adv_addr_type;
    uint8_t adv_addr[6];
    uint8_t adv_sid;
    uint32_t broadcast_id;

    // PA Sync Information.
    uint8_t pa_sync_state;      /** < refer to enum bap_sink_pa_state */
    uint16_t pa_sync_handle;    /** < PA Sync Handle */

    // BIG/BIS Sync Information.
    uint32_t bis_sync_info;     /** < BIS Sync Information */
    uint32_t bis_sync_state;
    uint8_t big_sync_state;
    uint8_t big_sync_handle;
    bool big_enc;
    uint8_t broadcast_code[16];

    uint16_t base_len;
    uint8_t *base;
};
