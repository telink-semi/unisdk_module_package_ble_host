/********************************************************************************************************
 * @file    bau.h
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
#pragma once
// BASS UUID used in BAU scheme: BLUETOOTH:UUID:184F;...
#define BAU_BASS_UUID_STR       "184F"

// Limits from BAU (BN: min 4, max 32 chars UTF-8 before Base64)
#define BAU_BN_MIN_LEN          4
#define BAU_BN_MAX_LEN          32

#define BAU_AS_MAX_VAL          0x0F

#define BAU_VS_DATA_LEN         256
#define BAU_SG_METADATA_LEN     256
#define BAU_PB_METADATA_LEN     256

#define BAU_PI_DEFAULT          0xFFFF
#define BAU_BS_DEFAULT          0xFFFFFFFF
#define BAU_NS_DEFAULT          1

#define BAU_MAX_TOKENS          64

#define CHECK_BUF_SIZE(buf_size, len) \
    if (len > buf_size) { \
        return BAU_ERR_LENGTH; \
    }

// Fields presentation
typedef enum {
    BAU_F_BN = (1u << 0),
    BAU_F_AT = (1u << 1),
    BAU_F_AD = (1u << 2),
    BAU_F_BI = (1u << 3),
    BAU_F_BC = (1u << 4),
    BAU_F_SQ = (1u << 5),
    BAU_F_HQ = (1u << 6),
    BAU_F_VS = (1u << 7),
    BAU_F_AS = (1u << 8),
    BAU_F_PI = (1u << 9),
    BAU_F_NS = (1u << 10),
    BAU_F_BS = (1u << 11),
    BAU_F_NB = (1u << 12),
    BAU_F_SM = (1u << 13),
    BAU_F_PM = (1u << 14)
} bau_field_t;

#define BAU_FIELD_SET(uri, f)   ((uri)->fields |= (f))
#define BAU_FIELD_HAS(uri, f)   (((uri)->fields & (f)) != 0)
#define BAU_FIELD_CLR(uri, f)   ((uri)->fields &= ~(f))

// Common error codes
typedef enum {
    BAU_OK = 0,
    BAU_ERR_NULL,
    BAU_ERR_LENGTH,                             // URI too short
    BAU_ERR_PREFIX,                             // Missing/invalid "BLUETOOTH:" prefix
    BAU_ERR_SUFFIX,                             // Missing/invalid ";" suffix
    BAU_ERR_TOKENIZE,                           // Malformed tokenization / delimiter errors
    BAU_ERR_UUID,                               // Missing UUID:184F
    BAU_ERR_MANDATORY,                          // Missing mandatory fields
    BAU_ERR_MALFORMED,                          // Malformed/insufficient data for a known identifier => reject whole URI
    BAU_ERR_RANGE,                              // Invalid parameter range
    BAU_ERR_MISSED,                             // Some required params are missed
} bau_status_t;

typedef struct {
    const char *id;
    size_t id_len;
    const char *val;
    size_t val_len;
} bau_token_t;

typedef struct {
    bau_token_t token[BAU_MAX_TOKENS];
    size_t count;
} bau_token_list_t;

// Parsed BAU fields (decoded to binary / canonical form)
typedef struct {
    uint32_t fields;                            // Fields that are present in URI

    /* Mandatory */
    char broadcast_name[BAU_BN_MAX_LEN];        // BN (Base64 -> UTF-8 string)
    uint8_t broadcast_name_len;                 // BN length

    /* Optional / Conditional */
    uint8_t advertiser_address_type;            // AT "0" or "1" (0 public, 1 random)
    uint8_t advertiser_address[6];              // AD (6 bytes, big-endian as written)
    uint8_t broadcast_id[3];                    // BI (Broadcast_ID) optional 3 bytes
    uint8_t broadcast_code[16];                 // BC (Broadcast_Code) optional 16 bytes; BAU says Base64 of 16 octets, allow shorter then pad to 16 on use.
    uint8_t broadcast_code_len;                 // BC length
    uint8_t standard_quality;                   // SQ "0" or "1"
    uint8_t high_quality;                       // HQ "0" or "1"
    uint8_t  vendor_specific[BAU_VS_DATA_LEN];  // VS optional
    uint16_t vendor_specific_len;               // VS length

    // Extended data elements
    uint8_t advertising_sid;                    // AS (Advertising_SID) optional (0x00..0x0F)
    uint16_t pa_interval;                       // PI optional (PA_Interval) 2 bytes, 0xFFFF unknown
    uint8_t num_subgroups;                      // NS optional (Num_Subgroups) default 1 if absent when building Add Source
    uint32_t bis_sync[31];                      // BS optional, may repeat per subgroup. Each is 4-octet bitfield.
    uint8_t bis_sync_count;                     // NB Up to 31 subgroups

    uint8_t sg_metadata_count;                  // SM optional, may repeat per subgroup. Stored decoded raw bytes.
    struct {
        uint16_t len;
        uint8_t  value[BAU_SG_METADATA_LEN];
    } sg_metadata[31];

    uint16_t pba_metadata_len;                  // PM optional, single instance
    uint8_t  pba_metadata[BAU_PB_METADATA_LEN];
} ble_bau_uri_t;

/**
 * @brief       Decodes a Base64-encoded string into raw binary data.
 *
 * @param[in] in            Pointer to the Base64-encoded input string.
 * @param[in] in_len        Length of the input string.
 * @param[out] out          Pointer to the output buffer where decoded bytes will be stored.
 * @param[in,out] out_len   Pointer to the size of the output buffer on input.
 *                          On success, updated with the number of decoded bytes.
 *
 * @return      true if decoding is successful, false otherwise.
 */
bool base64_decode(const char *in, size_t in_len, uint8_t *out, size_t *out_len);

/**
 * @brief       Encodes raw binary data into a Base64 string.
 *
 * @param[in] in            Pointer to input binary data.
 * @param[in] in_len        Length of the input data in bytes.
 * @param[out] out          Pointer to output buffer for Base64 string.
 * @param[in,out] out_len   Pointer to the size of the output buffer on input.
 *                          On success, updated with the number of encoded characters.
 *
 * @return      true if encoding is successful, false otherwise.
 */
bool base64_encode(const uint8_t *in, size_t in_len, char *out, size_t *out_len);