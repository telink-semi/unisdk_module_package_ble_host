/********************************************************************************************************
 * @file    has.h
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

 /* HAP Role */
#define HAP_ROLE_HA             BIT(0)      //Hearing Aid (HA)
#define HAP_ROLE_HAUC           BIT(1)      //Hearing Aid Unicast Client (HAUC)
#define HAP_ROLE_HARC           BIT(2)      //Hearing Aid Remote Controller (HARC)

#define BLC_HAS_ACTIVE_PRESET_UNAVAILABLE 0
#define BLC_HAS_PRESET_NAME_MAX_LENGTH    40
#define BLC_HAS_HA_CP_MAX_LENGTH          46

typedef enum
{
    BLC_HAS_HA_TYPE_BINAURAL = 0b00,
    BLC_HAS_HA_TYPE_MONAURAL = 0b01,
    BLC_HAS_HA_TYPE_BANDED   = 0b10,
    BLC_HAS_HA_TYPE_RFU      = 0b11,
} blc_has_ha_type_t;

typedef struct __attribute__((packed))
{
    uint8_t hearing_aid_type               : 2;
    uint8_t preset_synchronization_support : 1;
    uint8_t independent_presets            : 1;
    uint8_t dynamic_presets                : 1;
    uint8_t writable_presets_support       : 1;
    uint8_t rfu                            : 2;
} blc_has_ha_feature_t;

typedef enum
{
    BLC_HAS_HA_OPCODE_READ_PRESETS_REQUEST                     = 0x01,
    BLC_HAS_HA_OPCODE_READ_PRESETS_RESPONSE                    = 0x02,
    BLC_HAS_HA_OPCODE_PRESET_CHANGED                           = 0x03,
    BLC_HAS_HA_OPCODE_WRITE_PRESET_NAME                        = 0x04,
    BLC_HAS_HA_OPCODE_SET_ACTIVE_PRESET                        = 0x05,
    BLC_HAS_HA_OPCODE_SET_NEXT_PRESET                          = 0x06,
    BLC_HAS_HA_OPCODE_SET_PREVIOUS_PRESET                      = 0x07,
    BLC_HAS_HA_OPCODE_SET_ACTIVE_PRESET_SYNCHRONIZED_LOCALLY   = 0x08,
    BLC_HAS_HA_OPCODE_SET_NEXT_PRESET_SYNCHRONIZED_LOCALLY     = 0x09,
    BLC_HAS_HA_OPCODE_SET_PREVIOUS_PRESET_SYNCHRONIZED_LOCALLY = 0x0a,
} blc_has_ha_cp_opcode_t;

typedef enum
{
    BLC_HAS_HA_CP_PRESET_CHANGED_ID_GENERIC_UPDATE            = 0x00,
    BLC_HAS_HA_CP_PRESET_CHANGED_ID_PRESET_RECORD_DELETED     = 0x01,
    BLC_HAS_HA_CP_PRESET_CHANGED_ID_PRESET_RECORD_AVAILABLE   = 0x02,
    BLC_HAS_HA_CP_PRESET_CHANGED_ID_PRESET_RECORD_UNAVAILABLE = 0x03,
} blc_has_ha_cp_preset_changed_id_t;

typedef struct __attribute__((packed))
{
    uint8_t writable     : 1;
    uint8_t is_available : 1;
    uint8_t rfu          : 6;
} blc_has_ha_preset_record_properties_t;

typedef struct __attribute__((packed))
{
    uint8_t                                    id;
    blc_has_ha_preset_record_properties_t properties;
    uint8_t                                    name[0];
} blc_has_ha_preset_record_t;

typedef struct __attribute__((packed))
{
    uint8_t opcode;
} blc_has_ha_cp_hdr_t;

/** BLC_HAS_HA_OPCODE_READ_PRESETS_REQUEST */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_hdr_t hdr;
    uint8_t                  start_index;
    uint8_t                  num_presets;
} blc_has_ha_cp_read_preset_request_t;

/** BLC_HAS_HA_OPCODE_READ_PRESETS_RESPONSE */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_hdr_t        hdr;
    uint8_t                    is_last;
    blc_has_ha_preset_record_t record;
} blc_has_ha_cp_read_preset_response_t;

/** BLC_HAS_HA_OPCODE_PRESET_CHANGED */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_hdr_t hdr;
    uint8_t                  change_id;
    uint8_t                  is_last;
} blc_has_ha_cp_preset_changed_t;

/** BLC_HAS_HA_OPCODE_PRESET_CHANGED */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_preset_changed_t preset_changed_hdr;
    uint8_t                        prev_index;
    blc_has_ha_preset_record_t     record;
} blc_has_ha_cp_generic_update_t;

typedef struct __attribute__((packed))
{
    blc_has_ha_cp_preset_changed_t preset_changed_hdr;
    uint8_t                        index;
} blc_has_ha_cp_record_deleted_t, blc_has_ha_cp_record_available_t, blc_has_ha_cp_record_unavailable_t;

/** BLC_HAS_HA_OPCODE_WRITE_PRESET_NAME */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_hdr_t hdr;
    uint8_t                  index;
    uint8_t                  name[0];
} blc_has_ha_cp_write_preset_name_t;

/** BLC_HAS_HA_OPCODE_SET_ACTIVE_PRESET, BLC_HAS_HA_OPCODE_SET_ACTIVE_PRESET_SYNCHRONIZED_LOCALLY */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_hdr_t hdr;
    uint8_t                  index;
} blc_has_ha_cp_set_active_preset_t, blc_has_ha_cp_set_active_preset_synchronized_locally_t;

/** BLC_HAS_HA_OPCODE_SET_NEXT_PRESET, BLC_HAS_HA_OPCODE_SET_PREVIOUS_PRESET, BLC_HAS_HA_OPCODE_SET_NEXT_PRESET_SYNCHRONIZED_LOCALLY, BLC_HAS_HA_OPCODE_SET_PREVIOUS_PRESET_SYNCHRONIZED_LOCALLY */
typedef struct __attribute__((packed))
{
    blc_has_ha_cp_hdr_t hdr;
} blc_has_ha_cp_set_next_preset_t, blc_has_ha_cp_set_previous_preset_t, blc_has_ha_cp_set_next_preset_synchronized_locally_t, blc_has_ha_cp_set_previous_preset_synchronized_locally_t;

typedef enum
{
    BLC_HAS_ERROR_INVALID_OPCODE                       = 0x80,
    BLC_HAS_ERROR_WRITE_NAME_NOT_ALLOWED               = 0x81,
    BLC_HAS_ERROR_PRESET_SYNCHRONIZATION_NOT_SUPPORTED = 0x82,
    BLC_HAS_ERROR_PRESET_OPERATION_NOT_POSSIBLE        = 0x83,
    BLC_HAS_ERROR_INVALID_PARAMETERS_LENGTH            = 0x84,
} blc_has_error_t;