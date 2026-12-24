/********************************************************************************************************
 * @file    hasc.h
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

 enum hasc_error_code {
    BLE_HASC_ERR_START = 0x80,
    BLE_HASC_ERR_INVALID_VALUE,
};

enum ble_hasc_event_id {
    HASC_EVT_ID_ACTIVE_PRESET_NOTIFICATION,
    HASC_EVT_ID_HEARING_AID_FEATURES_NOTIFICATION,
    HASC_EVT_ID_HEARING_AID_CONTROL_POINT_NOTIFICATION,
};

struct ble_hasc_active_preset_notification_event {
    uint8_t index;
};

struct ble_hasc_hearing_aid_features_notification_event {
    blc_has_ha_feature_t features;
};

struct ble_hasc_hearing_aid_control_point_notification_event {
    uint16_t length;
    const blc_has_ha_cp_hdr_t *value;
};

typedef void (*ble_hasc_event_callback)(uint16_t conn_handle, enum ble_hasc_event_id event_id, const void *event_msg);

struct ble_hasc_register_param {
};

/**
 *   @brief Register the LE Audio general telephone bearer service client control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the GTBS module.
 *
 *   @return None.
 */
void ble_lea_register_HAS_control_client(const struct ble_hasc_register_param *param);

/**
 *   @brief Register the LE Audio general telephone bearer service client event callback.
 *
 *   @param[in] event_callback Pointer to the callback function to be called when an event occurs.
 *
 *   @return None.
 */
void ble_lea_register_HAS_client_event_callback(ble_hasc_event_callback event_callback);

int ble_hasc_write_hearing_access_control_point(uint16_t conn_handle, blc_has_ha_cp_hdr_t *data, uint16_t length, prf_write_callback callback);

int ble_hasc_read_active_preset_index(uint16_t conn_handle, prf_read_callback callback);

int ble_hasc_read_hearing_access_features(uint16_t conn_handle, prf_read_callback callback);

int ble_hasc_get_active_preset_index(uint16_t conn_handle, uint8_t *index);

int ble_hasc_get_hearing_access_features(uint16_t conn_handle, blc_has_ha_feature_t *feature);

