/********************************************************************************************************
 * @file    bau_dec.h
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
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "bau.h"

// Minimal “Add/Modify Source” parameter block (as per BAU Table 3.5).
// NOTE: opcode is NOT included here (depends on BASS).
typedef struct {
    uint8_t  advertiser_address_type; // 0x00/0x01
    uint8_t  advertiser_address[6];
    uint8_t  advertising_sid;         // 0x00..0x0F
    uint8_t  broadcast_id[3];
    uint8_t  pa_sync;                 // 0x01 PAST avail, 0x02 not avail (BAU guidance)
    uint16_t pa_interval;             // 0xFFFF unknown
    uint8_t  num_subgroups;           // default 1
    uint32_t bis_sync[31];            // each subgroup, 0xFFFFFFFF = no preference
    struct {
        uint16_t len;
        uint8_t  value[512];          // enough to hold BN LTV + optional metadata; adjust as needed
    } metadata[31];
} ble_bau_source_params_t;

/**
 *   @brief Parse the Broadcast Audio URI raw string.
 *
 *   @param[in] uri_string      Pointer to the URI as a raw string
 *   @param[out] uri_parsed     Pointer to the URI parsed structure
 *
 *   @return BAU status.
 */
bau_status_t ble_bauc_decode_uri(const char *uri_string, ble_bau_uri_t *uri_parsed);

/**
 *   @brief Build Add/Modify Source parameters from parsed BAU URI.
 *
 *   @param[in] uri_parsed      Pointer to the URI parsed structure
 *   @param[out] src_params     Populated source parameters
 *
 *   @return BAU status.
 */
bau_status_t ble_bauc_populate_params(const ble_bau_uri_t *uri_parsed, ble_bau_source_params_t *src_params);

/**
 *   @brief Serialize params into a byte buffer (without opcode).
 *
 *   @param[in] src_params      Populated source parameters
 *   @param[out] out_buf        Byte output buffer
 *   @param[out] out_buf_size   Byte output buffer size
 *   @param[out] out_len        Output length
 *
 *   @return BAU status.
 */
bau_status_t ble_bauc_serialize_source_params(const ble_bau_source_params_t *src_params, uint8_t *out_buf,
                                              size_t out_buf_size, size_t *out_len);
