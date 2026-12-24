/********************************************************************************************************
 * @file    eslsc_internal.h
 *
 * @brief   This is the header file for TLSR/TL
 *
 * @author  Bluetooth Group
 * @date    2026
 *
 * @par     Copyright (c) 2026, Telink Semiconductor (Shanghai) Co., Ltd.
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

#define BLE_ESLS_CLIENT_SUPPORT_MAX_COUNT        PRF_CONNECT_MAX_COUNT

#ifndef BLE_ESLS_CLIENT_MAX_DISPLAY_INFORMATION_SIZE
#define BLE_ESLS_CLIENT_MAX_DISPLAY_INFORMATION_SIZE 0x40
#endif

#ifndef BLE_ESLS_CLIENT_MAX_SENSOR_INFORMATION_SIZE
#define BLE_ESLS_CLIENT_MAX_SENSOR_INFORMATION_SIZE 0x40
#endif

#ifndef BLE_ESLS_CLIENT_MAX_LED_INFORMATION_SIZE
#define BLE_ESLS_CLIENT_MAX_LED_INFORMATION_SIZE 0x40
#endif

/***** BAS Client defines *****/
struct ble_esls_client {
    struct ble_gattc_ccc_message ccc_msg;

    uint16_t esl_address_handle;
    uint16_t ap_sync_key_material_handle;
    uint16_t esl_response_key_material_handle;
    uint16_t esl_current_absolute_time_handle;
    uint16_t esl_display_information_handle;
    uint16_t esl_image_information_handle;
    uint16_t esl_sensor_information_handle;
    uint16_t esl_led_information_handle;
    uint16_t esl_control_point_handle;

    uint16_t conn_handle;

    uint8_t esl_display_information[BLE_ESLS_CLIENT_MAX_DISPLAY_INFORMATION_SIZE];
    uint16_t esl_display_information_len;
    uint8_t esl_image_information;
    uint8_t esl_sensor_information[BLE_ESLS_CLIENT_MAX_SENSOR_INFORMATION_SIZE];
    uint16_t esl_sensor_information_len;
    uint8_t esl_led_information[BLE_ESLS_CLIENT_MAX_LED_INFORMATION_SIZE];
    uint16_t esl_led_information_len;
};

struct ble_esls_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_esls_client *p_esls_client[BLE_ESLS_CLIENT_SUPPORT_MAX_COUNT];
};

//client
#define BLE_ESLS_DISC_CHAR(uuid, characteristic)                BLE_PRF_DISC_CHAR(esls, uuid, characteristic)
#define BLE_ESLS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(esls, uuid, characteristic)
#define BLE_ESLS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(esls, uuid, characteristic)

#define BLE_FUNC_ESLS_DISC_FOUND_CHAR(characteristic)           BLE_FUNC_PRF_DISC_FOUND_CHAR(esls, ESLS, characteristic)
#define BLE_FUNC_ESLS_DISC_START_READ_FIX_LEN(characteristic)   BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(esls, ESLS, characteristic)
#define BLE_FUNC_ESLS_DISC_START_READ(characteristic)           BLE_FUNC_PRF_DISC_START_READ(esls, ESLS, characteristic)

#define BLE_ESLS_READ_ATTR_VALUE_FIX_LEN(charName)              BLE_PRF_READ_ATTR_VALUE_FIX_LEN(esls, charName)
#define BLE_ESLS_READ_ATTR_VALUE(characteristic)                BLE_PRF_READ_ATTR_VALUE(esls, characteristic)

#define BLE_ESLS_GET_ATTR_VALUE_FIX_LEN(characteristic)         BLE_PRF_GET_ATTR_VALUE_FIX_LEN(esls, characteristic)