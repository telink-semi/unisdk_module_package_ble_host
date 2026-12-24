/********************************************************************************************************
 * @file    gmasc.h
 *
 * @brief   This is the source file for TLSR/TL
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
enum gmasc_error_code {
    BLE_GMASC_ERR_START = 0x80,
    BLE_GMASC_ERR_REMOTE_UNSUPPORTEDOPCODE,
    BLE_GMASC_ERR_MEDIA_CONTROL_BUSY,
    BLE_GMASC_ERR_REMOTE_UNSUPPORTEDSEARCH_RESULTS,
    BLE_GMASC_ERR_INVALID_PARAMETER,
};

enum ble_gmasc_event_id {
    GMASC_EVT_ID_,
};

typedef void (*ble_gmasc_event_callback)(uint16_t conn_handle, enum ble_gmasc_event_id event_id, const void *event_msg);

struct ble_gmasc_register_param {

};

/**
 *   @brief Register the LE Audio Gaming Audio service client control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the GMAS module.
 *
 *   @return None.
 */
void ble_lea_register_GMAS_control_client(const struct ble_gmasc_register_param *param);

/**
 *   @brief Register the LE Audio Gaming Audio service client event callback.
 *
 *   @param[in] event_callback Pointer to the callback function to be called when an event occurs.
 *
 *   @return None.
 */
void ble_lea_register_GMAS_client_event_callback(ble_gmasc_event_callback event_callback);
