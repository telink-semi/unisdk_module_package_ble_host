/********************************************************************************************************
 * @file    bassc.h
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

enum bassc_error_code {
    BLE_BASSC_ERR_START = 0x80,
};

enum ble_bassc_event_id {
    BASSC_EVT_ID_,
};

typedef void (*ble_bassc_event_callback)(uint16_t conn_handle, enum ble_bassc_event_id event_id, const void *event_msg);

struct ble_bassc_register_param {
};

struct ble_bass_add_source_params {
    uint8_t address_type;
    uint8_t sid;
    uint8_t address[6];
    uint32_t broadcast_id;
    uint8_t pa_sync;
    uint16_t pa_interval;
    uint32_t bis_sync;
    const struct lea_metadata_parsed *p_metadata;
};

struct ble_bass_modify_source_params {
    uint8_t source_id;
    uint8_t pa_sync;
    uint16_t pa_interval;
    uint32_t bis_sync;
    const struct lea_metadata_parsed *p_metadata;
};

#define BLE_BASSC_INITIAL_PARAMS  NULL

/**
 *   @brief Register the LE Audio general telephone bearer service client control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the BASS module.
 *
 *   @return None.
 */
void ble_lea_register_BASS_control_client(const struct ble_bassc_register_param *param);

/**
 *   @brief Register the LE Audio general telephone bearer service client event callback.
 *
 *   @param[in] event_callback Pointer to the callback function to be called when an event occurs.
 *
 *   @return None.
 */
void ble_lea_register_BASS_client_event_callback(ble_bassc_event_callback event_callback);

int ble_bassc_write_remote_scan_stopped(uint16_t conn_handle, prf_write_callback callback);
int ble_bassc_write_without_remote_scan_stopped(uint16_t conn_handle);

int ble_bassc_write_remote_scan_started(uint16_t conn_handle, prf_write_callback callback);
int ble_bassc_write_without_remote_scan_started(uint16_t conn_handle);

int ble_bassc_write_add_source(uint16_t conn_handle, const struct ble_bass_add_source_params *p_add_source_param, prf_write_callback callback);
int ble_bassc_write_without_add_source(uint16_t conn_handle, const struct ble_bass_add_source_params *p_add_source_param);

int ble_bassc_write_modify_source(uint16_t conn_handle, const struct ble_bass_modify_source_params *p_modify_source_param, prf_write_callback callback);
int ble_bassc_write_without_modify_source(uint16_t conn_handle, const struct ble_bass_modify_source_params *p_modify_source_param);

int ble_bassc_write_remove_source(uint16_t conn_handle, uint8_t source_id, prf_write_callback callback);
int ble_bassc_write_without_remove_source(uint16_t conn_handle, uint8_t source_id);

int ble_bassc_write_set_broadcast_code(uint16_t conn_handle, uint8_t source_id, const uint8_t broadcast_code[16], prf_write_callback callback);
int ble_bassc_write_without_set_broadcast_code(uint16_t conn_handle, uint8_t source_id, const uint8_t broadcast_code[16]);
