/********************************************************************************************************
 * @file    hids_internal.h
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

#ifndef BLE_HOST_HID_SERVER_SUPPORT_REPORT_MAX_COUNT
#define BLE_HOST_HID_SERVER_SUPPORT_REPORT_MAX_COUNT        8
#endif

struct ble_hid_server {
    // Handle definitions
    uint16_t hid_information_handle;
    uint16_t hid_control_point_handle;
    uint16_t report_map_handle;
    struct {
        uint16_t handle;
        struct ble_hid_report_reference report_ref_val;
    } report[BLE_HOST_HID_SERVER_SUPPORT_REPORT_MAX_COUNT];
    // Value definitions
    struct ble_hid_information hid_information;

    uint16_t report_map_len;
    const uint8_t *report_map;      /** < Global report map pointer. */
};

struct ble_hid_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_hid_server hid_server;
};

struct ble_hid_km_server {
    // Handle definitions
    uint16_t protocol_mode_handle;
    uint16_t boot_keyboard_input_report_handle;
    uint16_t boot_keyboard_output_report_handle;
    uint16_t boot_mouse_input_report_handle;
    uint16_t hid_information_handle;
    uint16_t hid_control_point_handle;
    uint16_t report_map_handle;
    struct {
        uint16_t handle;
        struct ble_hid_report_reference report_ref_val;
    } report[BLE_HOST_HID_SERVER_SUPPORT_REPORT_MAX_COUNT];
    // Value definitions
    struct ble_hid_information hid_information;

    uint8_t protocol_mode;
    uint8_t boot_keyboard_output_report;
    struct ble_host_hid_boot_keyboard_input boot_keyboard_input_report; /* Boot Keyboard Input Report */
    struct ble_hid_boot_mouse_input boot_mouse_input_report; /* Boot Mouse Input Report */
    uint16_t report_map_len;
    const uint8_t *report_map;      /** < Global report map pointer. */
};

struct ble_hid_km_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_hid_km_server hid_server;
};

//server
#define BLE_HID_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(hid, HID, characteristic)
#define BLE_HID_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(hid, characteristic, uuid)

#define BLE_HID_KM_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(hid_km, HID, characteristic)
#define BLE_HID_KM_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(hid_km, characteristic, uuid)

