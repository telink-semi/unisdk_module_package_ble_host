/********************************************************************************************************
 * @file    disc_internal.h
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

#define BLE_DIS_CLIENT_SUPPORT_MAX_COUNT        PRF_CONNECT_MAX_COUNT

#define BLE_DIS_STRING_LEN_DEFAULT              (16)

/***** DIS Client defines *****/
struct ble_dis_client {
    // not used, but need add.
    struct ble_gattc_ccc_message ccc_msg;

    uint16_t manufacturer_name_string_handle;
    uint16_t model_number_string_handle;
    uint16_t serial_number_string_handle;
    uint16_t hardware_revision_string_handle;
    uint16_t firmware_revision_string_handle;
    uint16_t software_revision_string_handle;
    uint16_t system_id_handle;
    /** < IEEE 11073-20601 Regulatory Certification Data List. */
    uint16_t ieee_list_handle;
    uint16_t pnp_id_handle;
    uint16_t udi_for_medical_devices_handle;

    uint16_t conn_handle;

    uint16_t manufacturer_name_string_len;
    uint16_t model_number_string_len;
    uint16_t serial_number_string_len;
    uint16_t hardware_revision_string_len;
    uint16_t firmware_revision_string_len;
    uint16_t software_revision_string_len;
    uint16_t ieee_list_len;
    uint16_t udi_for_medical_devices_len;

    uint8_t manufacturer_name_string[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t model_number_string[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t serial_number_string[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t hardware_revision_string[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t firmware_revision_string[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t software_revision_string[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t ieee_list[BLE_DIS_STRING_LEN_DEFAULT];
    uint8_t udi_for_medical_devices[BLE_DIS_STRING_LEN_DEFAULT];
    struct ble_dis_system_id system_id;
    struct ble_dis_pnp_id pnp_id;
};

struct ble_dis_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_dis_client *p_dis_client[BLE_DIS_CLIENT_SUPPORT_MAX_COUNT];
};

//client
#define BLE_DIS_DISC_READ_CHAR(uuid, characteristic)                BLE_PRF_DISC_READ_CHAR(dis, uuid, characteristic)

#define BLE_FUNC_DIS_DISC_FOUND_CHAR(characteristic)                BLE_FUNC_PRF_DISC_FOUND_CHAR(dis, DIS, characteristic)
#define BLE_FUNC_DIS_DISC_START_READ(characteristic)                BLE_FUNC_PRF_DISC_START_READ(dis, DIS, characteristic)
#define BLE_FUNC_DIS_DISC_START_READ_FIX_LEN(characteristic)        BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(dis, DIS, characteristic)

#define BLE_DIS_READ_ATTR_VALUE(charName)                           BLE_PRF_READ_ATTR_VALUE(dis, charName)
#define BLE_DIS_GET_ATTR_VALUE(characteristic)                      BLE_PRF_GET_ATTR_VALUE(dis, characteristic)


#define BLE_DIS_READ_ATTR_VALUE_FIX_LEN(charName)                   BLE_PRF_READ_ATTR_VALUE_FIX_LEN(dis, charName)
#define BLE_DIS_GET_ATTR_VALUE_FIX_LEN(characteristic)              BLE_PRF_GET_ATTR_VALUE_FIX_LEN(dis, characteristic)
