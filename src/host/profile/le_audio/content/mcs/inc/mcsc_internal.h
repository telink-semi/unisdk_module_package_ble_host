/********************************************************************************************************
 * @file    tbs.h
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


/********************************************************************************************************
 * @file    gmcsc_internal.h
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

#ifndef BLE_MCS_CLIENT_SUPPORT_MAX_COUNT
#define BLE_MCS_CLIENT_SUPPORT_MAX_COUNT        max(PRF_CENTRAL_MAX_COUNT, PRF_PERIPHERAL_MAX_COUNT)
#endif

/***** MCS Client defines ******/
struct ble_mcs_client {
    struct ble_gattc_ccc_message ccc_msg;

    /* Characteristic value handle */
    uint16_t media_player_name_handle;                   /* Media Player Name */
    uint16_t media_player_icon_object_id_handle;         /* Media Player Icon Object ID */
    uint16_t media_player_icon_url_handle;               /* Media Player Icon URL */
    uint16_t track_changed_handle;                       /* Track Changed */
    uint16_t track_title_handle;                         /* Track Title */
    uint16_t track_duration_handle;                      /* Track Duration */
    uint16_t track_position_handle;                      /* Track Position */
    uint16_t playback_speed_handle;                      /* Playback Speed */
    uint16_t seeking_speed_handle;                       /* Seeking Speed */
    uint16_t current_track_segments_object_id_handle;    /* Current Track Segments Object ID */
    uint16_t current_track_object_id_handle;             /* Current Track Object ID */
    uint16_t next_track_object_id_handle;                /* Next Track Object ID */
    uint16_t parent_group_object_id_handle;              /* Parent Group Object ID */
    uint16_t current_group_object_id_handle;             /* Current Group Object ID */
    uint16_t playing_order_handle;                       /* Playing Order */
    uint16_t playing_orders_supported_handle;            /* Playing Orders Supported */
    uint16_t media_state_handle;                         /* Media State */
    uint16_t media_control_point_handle;                 /* Media Control Point */
    uint16_t media_control_point_opcodes_supported_handle; /* Media Control Point Opcodes Supported*/
    uint16_t search_control_point_handle;                /* Search Control Point */
    uint16_t search_results_object_id_handle;            /* Search Results Object ID */
    uint16_t content_control_id_handle;                  /* Content Control ID */

    uint16_t conn_handle;

    uint16_t media_player_name_len;
    uint8_t media_player_name[50];      //TODO: define or global
    struct ble_object_id media_player_icon_object_id;
    uint16_t media_player_icon_url_len;
    uint8_t media_player_icon_url[16];  //TODO: define or global
    uint16_t track_title_len;
    uint8_t track_title[50];            //TODO: define or global
    uint32_t track_duration;
    uint32_t track_position;
    int8_t playback_speed;
    int8_t seeking_speed;
    struct ble_object_id current_track_segments_object_id;
    struct ble_object_id current_track_object_id;
    struct ble_object_id next_track_object_id;
    struct ble_object_id parent_group_object_id;
    struct ble_object_id current_group_object_id;
    uint8_t playing_order;
    uint8_t media_state;
    uint16_t playing_orders_supported;
    uint32_t media_control_point_opcodes_supported;
    struct ble_object_id search_results_object_id;
    uint8_t content_control_id;         //TODO: define or global
};

struct ble_mcs_client_control {
    struct ble_prf_client_process prf_process;
    struct ble_mcs_client *p_mcs_client[BLE_MCS_CLIENT_SUPPORT_MAX_COUNT];
};

#define BLE_MCS_DISC_READ_NOTIFY_CHAR(uuid, characteristic)    BLE_PRF_DISC_READ_NOTIFY_CHAR(mcs, uuid, characteristic)
#define BLE_MCS_DISC_READ_CHAR(uuid, characteristic)           BLE_PRF_DISC_READ_CHAR(mcs, uuid, characteristic)
#define BLE_MCS_DISC_NOTIFY_CHAR(uuid, characteristic)         BLE_PRF_DISC_NOTIFY_CHAR(mcs, uuid, characteristic)

#define BLE_FUNC_MCS_DISC_FOUND_CHAR(characteristic)         BLE_FUNC_PRF_DISC_FOUND_CHAR(mcs, MCS, characteristic)

#define BLE_FUNC_MCS_DISC_START_READ(characteristic) BLE_FUNC_PRF_DISC_START_READ(mcs, MCS, characteristic)
#define BLE_FUNC_MCS_DISC_START_READ_FIX_LEN(characteristic) BLE_FUNC_PRF_DISC_START_READ_FIX_LEN(mcs, MCS, characteristic)

