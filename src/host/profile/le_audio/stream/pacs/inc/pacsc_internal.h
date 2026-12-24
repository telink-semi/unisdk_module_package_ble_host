/********************************************************************************************************
 * @file    pacsc_internal.h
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

#ifndef BLE_PACS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_PACS_CLIENT_SUPPORT_MAX_COUNT        PRF_CENTRAL_MAX_COUNT
#endif

struct ble_pac_supported_value {
    uint32_t filed_map;
};



/***** PACS Client defines ******/
struct ble_pacs_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t sink_pac_handle;           /** < Sink PAC characteristic value handle */
    uint16_t sink_audio_locations_handle;      /** < Sink Audio Locations characteristic value handle */
    uint16_t source_pac_handle;         /** < Source PAC characteristic value handle */
    uint16_t source_audio_locations_handle;    /** < Source Audio Locations characteristic value handle */
    uint16_t available_audio_contexts_handle; /** < Available Audio Contexts characteristic value handle */
    uint16_t supported_audio_contexts_handle; /** < Supported Audio Contexts characteristic value handle */

    uint16_t conn_handle;

    uint16_t sink_pac_len;
    uint8_t sink_pac[100];
    uint32_t sink_audio_locations;
    uint16_t source_pac_len;
    uint8_t source_pac[100];
    uint32_t source_audio_locations;
    struct lea_pacs_audio_contexts available_audio_contexts;
    struct lea_pacs_audio_contexts supported_audio_contexts;
};

struct ble_pacs_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_pacs_client *p_pacs_client[BLE_PACS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_PACS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(pacs, uuid, characteristic)
#define BLE_PACS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(pacs, uuid, characteristic)
#define BLE_PACS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(pacs, uuid, characteristic)

#define BLE_FUNC_PACS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(pacs, PACS, characteristic)

#define BLE_FUNC_PACS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(pacs, PACS, characteristic)
#define BLE_FUNC_PACS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(pacs, PACS, characteristic)