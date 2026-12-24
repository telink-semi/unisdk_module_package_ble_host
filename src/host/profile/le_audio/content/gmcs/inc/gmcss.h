/********************************************************************************************************
 * @file    gmcss.h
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
// GMCSS: Generic Media Control Service Server.

enum ble_gmcss_event_id {
    GMCSS_EVENT_ID_WRITE_PLAYBACK_SPEED,
    GMCSS_EVENT_ID_WRITE_TRACK_POSITION,
    GMCSS_EVENT_ID_WRITE_CURRENT_TRACK_OBJECT_ID,
    GMCSS_EVENT_ID_WRITE_NEXT_TRACK_OBJECT_ID,
    GMCSS_EVENT_ID_WRITE_CURRENT_GROUP_OBJECT_ID,
    GMCSS_EVENT_ID_WRITE_PLAYING_ORDER,
    GMCSS_EVENT_ID_WRITE_MEDIA_CONTROL_POINT,
    GMCSS_EVENT_ID_WRITE_SEARCH_CONTROL_POINT,
};

struct ble_gmcss_register_param {

};

typedef gatts_notify_callback ble_gmcss_notify_cb;

typedef void (*ble_gmcss_event_callback)(uint16_t conn_handle, enum ble_gmcss_event_id event_id, const void *event_msg);

/**
 *   @brief Register the Generic Media Control Service server control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the service.
 *
 *   @note This function should be called before any other function in the GMCSS module.
 *
 *   @return None.
 */
void ble_lea_register_GMCS_control_server(const struct ble_gmcss_register_param *param);

/**
 *   @brief Set the event callback for the Generic Media Control Service server control.
 *
 *   @param[in] callback Pointer to the callback function.
 *
 *   @return None.
 *
 */
void ble_lea_register_GMCS_event_callback(ble_gmcss_event_callback callback);

int ble_gmcss_set_media_player_name(uint8_t *name, uint16_t name_length);
int ble_gmcss_notify_media_player_name(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_track_title(uint8_t *name, uint16_t name_length);
int ble_gmcss_notify_track_title(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_media_player_icon_object_id(struct ble_object_id *object_id);

int ble_gmcss_set_media_player_icon_url(uint8_t *url, uint16_t url_length);

int ble_gmcss_set_track_position(int32_t position);
int ble_gmcss_notify_track_position(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_track_duration(int32_t duration);
int ble_gmcss_notify_track_duration(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_playback_speed(int8_t speed);
int ble_gmcss_notify_playback_speed(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_seeking_speed(int8_t speed);
int ble_gmcss_notify_seeking_speed(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_current_track_segments_object_id(struct ble_object_id *object_id);

int ble_gmcss_set_current_track_object_id(struct ble_object_id *object_id);
int ble_gmcss_notify_current_track_object_id(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_next_track_object_id(struct ble_object_id *object_id);
int ble_gmcss_notify_next_track_object_id(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_parent_group_object_id(struct ble_object_id *object_id);
int ble_gmcss_notify_parent_group_object_id(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_current_group_object_id(struct ble_object_id *object_id);
int ble_gmcss_notify_current_group_object_id(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_playing_order(enum ble_mcs_playing_order order);
int ble_gmcss_notify_playing_order(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_playing_orders_supported(uint16_t orders);

int ble_gmcss_notify_track_changed(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_media_state(enum ble_mcs_media_state);
int ble_gmcss_notify_media_state(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_set_media_control_point_opcodes_supported(uint32_t opcodes);
int ble_gmcss_notify_media_control_point_opcodes_supported(uint16_t conn_handle, ble_gmcss_notify_cb cb);

int ble_gmcss_notify_media_control_point(uint16_t conn_handle, ble_gmcss_notify_cb cb, enum ble_mcs_media_control_opcode opcode, enum ble_mcs_media_control_point_result result);

int ble_gmcss_notify_search_control_point(uint16_t conn_handle, ble_gmcss_notify_cb cb, enum ble_mcs_search_control_result result);

int ble_gmcss_set_search_results_object_id(struct ble_object_id *object_id);
int ble_gmcss_notify_search_results_object_id(uint16_t conn_handle, ble_gmcss_notify_cb cb);
