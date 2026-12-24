/********************************************************************************************************
 * @file    hid_isoc_internal.h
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
#define BLE_HID_ISO_CLIENT_SUPPORT_MAX_COUNT        PRF_CONNECT_MAX_COUNT
struct ble_hid_iso_client {
    struct ble_gattc_ccc_message ccc_msg;
    uint16_t conn_handle;
        // Handle definitions
    uint16_t properties_handle;
    uint16_t operation_mode_handle;

    // characteristic value
    uint16_t properties_len;
    struct hid_iso_properties properties;
    uint16_t operation_mode_len;
    union hid_iso_operation_mode operation_mode;

};

struct ble_hid_iso_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_hid_iso_client *p_hid_iso_client[BLE_HID_ISO_CLIENT_SUPPORT_MAX_COUNT];
};



#define BLE_HID_ISO_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(hid_iso, uuid, characteristic)

#define BLE_FUNC_HID_ISO_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(hid_iso, HID_ISO, characteristic)
#define BLE_FUNC_HID_ISO_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(hid_iso, HID_ISO, characteristic)
#define BLE_FUNC_HID_ISO_DISC_START_READ_FLEX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ(hid_iso, HID_ISO, characteristic)

#define BLE_HID_ISO_READ_ATTR_VALUE_FIX_LEN(characteristic)                   BLE_PRF_READ_ATTR_VALUE_FIX_LEN(hid_iso, characteristic)
#define BLE_HID_ISO_READ_ATTR_VALUE_FIX_LEN(characteristic)                   BLE_PRF_READ_ATTR_VALUE_FIX_LEN(hid_iso, characteristic)
#define BLE_HID_ISO_WRITE_ATTR_VALUE_WITH_LEN(characteristic)              BLE_PRF_WRITE_ATTR_VALUE_FLEX_LEN(hid_iso, characteristic)

#define BLE_HID_ISO_GET_ATTR_VALUE_WITH_LEN(characteristic)              BLE_PRF_GET_ATTR_VALUE_FLEX_LEN(hid_iso, characteristic)
