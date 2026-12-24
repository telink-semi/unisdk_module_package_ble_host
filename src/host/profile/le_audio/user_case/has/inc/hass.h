/********************************************************************************************************
 * @file    hass.h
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

typedef int (*blc_hass_cp_write_cb_t)(uint16_t conn_handle, blc_has_ha_cp_hdr_t *data, uint16_t data_length);
typedef void (*blc_hass_cp_indication_complete_cb_t)(uint16_t conn_handle, bool sent);

typedef struct
{
    blc_hass_cp_write_cb_t               cp_write_cb;
    blc_hass_cp_indication_complete_cb_t cp_indication_complete;
} blc_hass_callbacks_t;

typedef struct
{
    const blc_hass_callbacks_t *callbacks;
    blc_has_ha_feature_t        features;
} blc_hass_regParam_t;

//HAS Server Event ID
enum ble_hass_event_id {
    HASS_EVT_ID_,
};

enum ble_hass_error_code {
    BLE_HASS_ERR_START = 0x80,
    BLE_HASS_ERR_PRESET_NOT_FOUND,
    BLE_HASS_ERR_INVALID_STATE,
    BLE_HASS_ERR_INVALID_VALUE,
};

void blc_lea_register_HASS_control_server(const blc_hass_regParam_t *param);

int blc_hass_add_preset_record(uint8_t *index, blc_has_ha_preset_record_properties_t properties);
int blc_hass_remove_preset_record(uint8_t index);

int blc_hass_get_preset_record(uint8_t index, blc_has_ha_preset_record_properties_t *properties);
int blc_hass_get_next_preset_record_index(uint8_t index, uint8_t *next_index, blc_has_ha_preset_record_properties_t *next_properties);
int blc_hass_get_prev_preset_record_index(uint8_t index, uint8_t *prev_index, blc_has_ha_preset_record_properties_t *prev_properties);
int blc_hass_get_first_preset_record_index(uint8_t *index, blc_has_ha_preset_record_properties_t *properties);
int blc_hass_set_preset_record_properties(uint8_t index, blc_has_ha_preset_record_properties_t properties);

bool blc_hass_set_ha_feature(blc_has_ha_feature_t feature);
int blc_hass_update_ha_feature(uint16_t conn_handle);

int blc_hass_update_ha_cp(uint16_t conn_handle, blc_has_ha_cp_hdr_t *data, uint8_t dataLen);

int blc_hass_update_active_preset_index(uint16_t conn_handle);
int blc_hass_set_active_preset_index(uint8_t index);
int blc_hass_get_active_preset_index(uint8_t *index);