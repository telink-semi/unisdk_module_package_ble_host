/********************************************************************************************************
 * @file    gmcss_internal.h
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
/***** GMCS Server defines *****/

struct mcs_value_changed_conn {
    uint16_t conn_handle;
    bool active : 1;
    bool media_player_name_changed : 1;
    bool track_title_changed : 1;
};

typedef void (*ble_gmcs_server_event_callback)(void *server, uint16_t conn_handle, const void *event_msg);

struct ble_gmcs_server {
    uint16_t media_player_name_handle;
    uint16_t media_player_name_ccc_handle;
    uint16_t media_player_icon_object_id_handle;
    uint16_t media_player_icon_url_handle;
    uint16_t track_changed_handle;
    uint16_t track_changed_ccc_handle;
    uint16_t track_title_handle;
    uint16_t track_title_ccc_handle;
    uint16_t track_duration_handle;
    uint16_t track_duration_ccc_handle;
    uint16_t track_position_handle;
    uint16_t track_position_ccc_handle;
    uint16_t playback_speed_handle;
    uint16_t playback_speed_ccc_handle;
    uint16_t seeking_speed_handle;
    uint16_t seeking_speed_ccc_handle;
    uint16_t current_track_segments_object_id_handle;
    uint16_t current_track_object_id_handle;
    uint16_t current_track_object_id_ccc_handle;
    uint16_t next_track_object_id_handle;
    uint16_t next_track_object_id_ccc_handle;
    uint16_t parent_group_object_id_handle;
    uint16_t parent_group_object_id_ccc_handle;
    uint16_t current_group_object_id_handle;
    uint16_t current_group_object_id_ccc_handle;
    uint16_t playing_order_handle;
    uint16_t playing_order_ccc_handle;
    uint16_t playing_orders_supported_handle;
    uint16_t media_state_handle;
    uint16_t media_state_ccc_handle;
    uint16_t media_control_point_handle;
    uint16_t media_control_point_ccc_handle;
    uint16_t media_control_point_opcodes_supported_handle;
    uint16_t media_control_point_opcodes_supported_ccc_handle;
    uint16_t search_control_point_handle;
    uint16_t search_control_point_ccc_handle;
    uint16_t search_results_object_id_handle;
    uint16_t search_results_object_id_ccc_handle;
    uint16_t content_control_id_handle;
    struct mcs_value_changed_conn value_changed[PRF_CONNECT_MAX_COUNT];

    uint8_t *media_player_name;
    uint16_t media_player_name_length;

    uint8_t *track_title;
    uint16_t track_title_length;

    uint8_t media_player_icon_object_id[sizeof(struct ble_object_id)];
    uint16_t media_player_icon_object_id_length;

    uint8_t *media_player_icon_url;
    uint16_t media_player_icon_url_length;

    uint8_t track_duration[sizeof(int32_t)];
    uint8_t track_position[sizeof(int32_t)];

    int8_t playback_speed;

    int8_t seeking_speed;

    uint8_t current_track_segments_object_id[sizeof(struct ble_object_id)];
    uint16_t current_track_segments_object_id_length;

    uint8_t current_track_object_id[sizeof(struct ble_object_id)];
    uint16_t current_track_object_id_length;

    uint8_t next_track_object_id[sizeof(struct ble_object_id)];
    uint16_t next_track_object_id_length;

    uint8_t parent_group_object_id[sizeof(struct ble_object_id)];
    uint16_t parent_group_object_id_length;

    uint8_t current_group_object_id[sizeof(struct ble_object_id)];
    uint16_t current_group_object_id_length;

    uint8_t playing_order;

    uint8_t playing_orders_supported[sizeof(uint16_t)];

    uint8_t media_state;

    uint8_t media_control_point_opcodes_supported[sizeof(uint32_t)];

    uint8_t search_results_object_id[sizeof(struct ble_object_id)];
    uint16_t search_results_object_id_length;

    uint8_t ccid;

    ble_gmcs_server_event_callback write_playback_speed;
    ble_gmcs_server_event_callback write_track_position;
    ble_gmcs_server_event_callback write_current_track_object_id;
    ble_gmcs_server_event_callback write_next_track_object_id;
    ble_gmcs_server_event_callback write_current_group_object_id;
    ble_gmcs_server_event_callback write_playing_order;
    ble_gmcs_server_event_callback write_media_control_point;
    ble_gmcs_server_event_callback write_search_control_point;
};

struct ble_gmcs_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_gmcs_server gmcs_server;
};

#define BLE_GMCS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(gmcs, GMCS, characteristic)
#define BLE_GMCS_SERVER_INIT_HANDLE_CCC(characteristic) BLE_PRF_SERVER_INIT_HANDLE_WITH_CCC(gmcs, GMCS, characteristic)
#define BLE_GMCS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(gmcs, characteristic, uuid)

void ble_gmcs_server_server_discover_char(struct ble_gmcs_server *server, uint16_t start_handle);
void ble_gmcs_server_connect(struct ble_gmcs_server *server, uint16_t conn_handle, enum prf_acl_state_change state);
int ble_gmcs_server_read_callback(struct ble_gmcs_server *server, uint16_t conn_handle, uint8_t opcode, uint16_t attr_handle, uint8_t **out_value, uint16_t *out_value_len);
int ble_gmcs_server_write_callback(struct ble_gmcs_server *server, uint16_t conn_handle, uint8_t opcode, uint16_t attr_handle, uint8_t *value, uint16_t value_len);

int ble_gmcs_server_notify_media_control_point_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, enum ble_mcs_media_control_opcode opcode, enum ble_mcs_media_control_point_result result, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);
int ble_gmcs_server_notify_search_control_point_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, enum ble_mcs_search_control_result result, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_media_player_name(struct ble_gmcs_server *server, uint8_t *name, uint16_t name_length);
int ble_gmcs_server_notify_media_player_name_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_track_title(struct ble_gmcs_server *server, uint8_t *title, uint16_t title_length);
int ble_gmcs_server_notify_track_title_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_media_player_icon_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);

int ble_gmcs_server_set_media_player_icon_url(struct ble_gmcs_server *server, uint8_t *url, uint16_t url_length);

int ble_gmcs_server_set_track_position(struct ble_gmcs_server *server, int32_t position);
int ble_gmcs_server_notify_track_position_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_track_duration(struct ble_gmcs_server *server, int32_t duration);
int ble_gmcs_server_notify_track_duration_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_playback_speed(struct ble_gmcs_server *server, int8_t speed);
int ble_gmcs_server_notify_playback_speed_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_seeking_speed(struct ble_gmcs_server *server, int8_t speed);
int ble_gmcs_server_notify_seeking_speed_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_current_track_segments_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);

int ble_gmcs_server_set_current_track_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);
int ble_gmcs_server_notify_current_track_object_id_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_next_track_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);
int ble_gmcs_server_notify_next_track_object_id_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_parent_group_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);
int ble_gmcs_server_notify_parent_group_object_id_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_current_group_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);
int ble_gmcs_server_notify_current_group_object_id_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_playing_order(struct ble_gmcs_server *server, enum ble_mcs_playing_order order);
int ble_gmcs_server_notify_notify_playing_order_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_playing_orders_supported(struct ble_gmcs_server *server, uint16_t orders);

int ble_gmcs_server_notify_notify_track_changed_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_media_control_point_opcodes_supported(struct ble_gmcs_server *server, uint32_t opcodes);
int ble_gmcs_server_notify_notify_media_control_point_opcodes_supported_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_media_state(struct ble_gmcs_server *server, enum ble_mcs_media_state state);
int ble_gmcs_server_notify_notify_media_state_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);

int ble_gmcs_server_set_search_results_object_id(struct ble_gmcs_server *server, struct ble_object_id *object_id);
int ble_gmcs_server_notify_search_results_object_id_user_data(struct ble_gmcs_server *server, uint16_t conn_handle, void (*callback)(uint16_t conn_handle, void *arg, uint16_t status), void *user_data);
