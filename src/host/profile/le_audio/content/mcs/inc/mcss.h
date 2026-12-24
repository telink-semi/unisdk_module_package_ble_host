/********************************************************************************************************
 * @file    mcss.h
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


struct ble_mcss_server;

enum ble_mcss_event_id {
    BLE_MCSS_EVENT_ID_WRITE_PLAYBACK_SPEED,
    BLE_MCSS_EVENT_ID_WRITE_TRACK_POSITION,
    BLE_MCSS_EVENT_ID_WRITE_CURRENT_TRACK_OBJECT_ID,
    BLE_MCSS_EVENT_ID_WRITE_NEXT_TRACK_OBJECT_ID,
    BLE_MCSS_EVENT_ID_WRITE_CURRENT_GROUP_OBJECT_ID,
    BLE_MCSS_EVENT_ID_WRITE_PLAYING_ORDER,
    BLE_MCSS_EVENT_ID_WRITE_MEDIA_CONTROL_POINT,
    BLE_MCSS_EVENT_ID_WRITE_SEARCH_CONTROL_POINT,
};

struct ble_mcss_register_param {
    // Characteristics configuration
    bool media_control_point_present : 1;
    bool media_player_icon_object_id_present : 1;
    bool current_track_object_id_present : 1;
    bool playiong_order_present : 1;
    bool playiong_orders_supported_present : 1;
    bool media_player_icon_url_present : 1;
    bool search_results_object_id_present : 1;
    bool playback_speed_present : 1;
    bool seeking_speed_present : 1;

    // Characteristics properties configuration
    bool media_player_name_notifications : 1;
    bool track_title_notifications : 1;
    bool track_duration_notifications : 1;
    bool track_position_notifications : 1;
    bool playback_speed_notifications : 1;
    bool seeking_speed_notifications : 1;
    bool current_track_segments_object_id_notifications : 1;
    bool current_track_object_id_notifications : 1;
    bool next_track_object_id_notifications : 1;
    bool parent_group_object_id_notifications : 1;
    bool current_group_object_id_notifications : 1;
    bool playing_order_notifications : 1;
    bool media_control_point_opcodes_supported_notifications : 1;
};

typedef void (*ble_mcss_notify_cb)(uint16_t conn_handle, void *server, uint16_t status);

typedef void (*ble_mcss_event_callback)(struct ble_mcss_server *server, uint16_t conn_handle, enum ble_mcss_event_id event_id, const void *event_msg);

void ble_lea_register_MCS_control_server(void);

void ble_lea_register_MCS_event_callback(ble_mcss_event_callback callback);

struct ble_mcss_server *ble_lea_add_MCS_control_server(const struct ble_mcss_register_param *param);

int ble_mcss_set_media_player_name(struct ble_mcss_server *server, uint8_t *name, uint16_t name_length);
int ble_mcss_notify_media_player_name(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_track_title(struct ble_mcss_server *server, uint8_t *name, uint16_t name_length);
int ble_mcss_notify_track_title(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_media_player_icon_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_set_media_player_icon_url(struct ble_mcss_server *server, uint8_t *url, uint16_t url_length);
int ble_mcss_set_track_position(struct ble_mcss_server *server, int32_t position);
int ble_mcss_notify_track_position(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_track_duration(struct ble_mcss_server *server, int32_t duration);
int ble_mcss_notify_track_duration(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_playback_speed(struct ble_mcss_server *server, int8_t speed);
int ble_mcss_notify_playback_speed(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_seeking_speed(struct ble_mcss_server *server, int8_t speed);
int ble_mcss_notify_seeking_speed(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_current_track_segments_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_set_current_track_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_notify_current_track_object_id(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_next_track_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_notify_next_track_object_id(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_parent_group_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_notify_parent_group_object_id(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_current_group_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_notify_current_group_object_id(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_playing_order(struct ble_mcss_server *server, enum ble_mcs_playing_order order);
int ble_mcss_notify_playing_order(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_playing_orders_supported(struct ble_mcss_server *server, uint16_t orders);
int ble_mcss_notify_track_changed(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_media_state(struct ble_mcss_server *server, enum ble_mcs_media_state);
int ble_mcss_notify_media_state(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_set_media_control_point_opcodes_supported(struct ble_mcss_server *server, uint32_t opcodes);
int ble_mcss_notify_media_control_point_opcodes_supported(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);
int ble_mcss_notify_media_control_point(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb, enum ble_mcs_media_control_opcode opcode, enum ble_mcs_media_control_point_result result);
int ble_mcss_notify_search_control_point(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb, enum ble_mcs_search_control_result result);
int ble_mcss_set_search_results_object_id(struct ble_mcss_server *server, struct ble_object_id *object_id);
int ble_mcss_notify_search_results_object_id(struct ble_mcss_server *server, uint16_t conn_handle, ble_mcss_notify_cb cb);



