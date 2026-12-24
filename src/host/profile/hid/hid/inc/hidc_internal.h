/********************************************************************************************************
 * @file    hidc_internal.h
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
#define BLE_HID_CLIENT_SUPPORT_MAX_COUNT        PRF_CONNECT_MAX_COUNT

struct ble_hid_client {
    struct ble_gattc_ccc_message ccc_msg;

    uint16_t conn_handle;

    // Handle definitions
    uint16_t protocol_mode_handle; /* Protocol Mode */
    uint16_t boot_keyboard_input_report_handle; /* Boot Keyboard Input Report */
    uint16_t boot_keyboard_output_report_handle; /* Boot Keyboard Output Report */
    uint16_t boot_mouse_input_report_handle; /* Boot Mouse Input Report */
    uint16_t hid_information_handle; /* HID Information */
    uint16_t hid_control_point_handle; /* HID Control Point */
    uint16_t report_map_handle; /* Report Map */

    uint8_t report_count;
    struct {
        uint16_t                             attr_handle;
        uint8_t                              properties;
        uint16_t                             report_len;
        uint8_t                              report[10];
        uint16_t                             ccc_handle;
        uint16_t                             reference_handle;
        struct ble_hid_report_reference     reference_value;
    } report[HID_SUPPORT_REPORT_HANDLE_MAX];

    uint8_t protocol_mode; /* Protocol Mode */
    struct ble_host_hid_boot_keyboard_input boot_keyboard_input_report; /* Boot Keyboard Input Report */
    uint8_t boot_keyboard_output_report; /* Boot Keyboard Output Report */
    struct ble_hid_boot_mouse_input boot_mouse_input_report; /* Boot Mouse Input Report */
    struct ble_hid_information  hid_information; /* HID Information */

    uint16_t report_map_len; /* Report Map Length */
    uint8_t report_map[512]; /* Report Map */
};

struct ble_hid_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_hid_client *p_hid_client[BLE_HID_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_HID_DISC_CHAR(uuid, characteristic)                 BLE_PRF_DISC_CHAR(hid, uuid, characteristic)
#define BLE_HID_DISC_READ_CHAR(uuid, characteristic)            BLE_PRF_DISC_READ_CHAR(hid, uuid, characteristic)
#define BLE_HID_DISC_READ_NOTIFY_CHAR(uuid, characteristic)     BLE_PRF_DISC_READ_NOTIFY_CHAR(hid, uuid, characteristic)

#define BLE_FUNC_HID_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(hid, HID, characteristic)
#define BLE_FUNC_HID_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(hid, HID, characteristic)
#define BLE_FUNC_HID_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(hid, HID, characteristic)

#define BLE_HID_READ_ATTR_VALUE_FIX_LEN(characteristic)                   BLE_PRF_READ_ATTR_VALUE_FIX_LEN(hid, characteristic)
#define BLE_HID_READ_ATTR_VALUE(characteristic)                   BLE_PRF_READ_ATTR_VALUE(hid, characteristic)

#define BLE_HID_WRITE_ATTR_VALUE_WITHOUT_RSP_FLEX_LEN(characteristic) BLE_PRF_WRITE_ATTR_VALUE_WITHOUT_RSP_FLEX_LEN(hid, characteristic)

#define BLE_HID_GET_ATTR_VALUE_FIX_LEN(characteristic)     BLE_PRF_GET_ATTR_VALUE_FIX_LEN(hid, characteristic)
