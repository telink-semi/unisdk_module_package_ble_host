/********************************************************************************************************
 * @file    gmcs.h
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

#define MCS_TRACK_POSITION_UNKNOWN 0xFFFFFFFF
#define MCS_TRACK_DURATION_UNKNOWN 0xFFFFFFFF

struct ble_object_id {
    uint8_t objectId[6];
};

enum ble_mcs_playing_order {
    MCS_PLAYING_ORDER_SINGLE_ONCE = 0x01,
    MCS_PLAYING_ORDER_SINGLE_REPEAT = 0x02,
    MCS_PLAYING_ORDER_IN_ORDER_ONCE = 0x03,
    MCS_PLAYING_ORDER_IN_ORDER_REPEAT = 0x04,
    MCS_PLAYING_ORDER_OLDEST_ONCE = 0x05,
    MCS_PLAYING_ORDER_OLDEST_REPEAT = 0x06,
    MCS_PLAYING_ORDER_NEWEST_ONCE = 0x07,
    MCS_PLAYING_ORDER_NEWEST_REPEAT = 0x08,
    MCS_PLAYING_ORDER_SHUFFLE_ONCE = 0x09,
    MCS_PLAYING_ORDER_SHUFFLE_REPEAT = 0x0A,
};

enum ble_mcs_playing_orders_supported {
    MCS_PLAYING_ORDERS_SUPPORED_SINGLE_ONCE = 0x0001,
    MCS_PLAYING_ORDERS_SUPPORED_SINGLE_REPEAT = 0x0002,
    MCS_PLAYING_ORDERS_SUPPORED_IN_ORDER_ONCE = 0x0004,
    MCS_PLAYING_ORDERS_SUPPORED_IN_ORDER_REPEAT = 0x0008,
    MCS_PLAYING_ORDERS_SUPPORED_OLDEST_ONCE = 0x0010,
    MCS_PLAYING_ORDERS_SUPPORED_OLDEST_REPEAT = 0x0020,
    MCS_PLAYING_ORDERS_SUPPORED_NEWEST_ONCE = 0x0040,
    MCS_PLAYING_ORDERS_SUPPORED_NEWEST_REPEAT = 0x0080,
    MCS_PLAYING_ORDERS_SUPPORED_SHUFFLE_ONCE = 0x0100,
    MCS_PLAYING_ORDERS_SUPPORED_SHUFFLE_REPEAT = 0x0200,
};

enum ble_mcs_media_state {
    MCS_MEDIA_STATE_INACTIVE = 0x00,
    MCS_MEDIA_STATE_PLAYING = 0x01,
    MCS_MEDIA_STATE_PAUSED = 0x02,
    MCS_MEDIA_STATE_SEEKING = 0x03,
};

/** < enum for mcs media control opcode */
enum ble_mcs_media_control_opcode {
    MCS_MEDIA_CONTROL_OPCODE_PLAY = 0x01,
    MCS_MEDIA_CONTROL_OPCODE_PAUSE = 0x02,
    MCS_MEDIA_CONTROL_OPCODE_FAST_REWIND = 0x03,
    MCS_MEDIA_CONTROL_OPCODE_FAST_FORWARD = 0x04,
    MCS_MEDIA_CONTROL_OPCODE_STOP = 0x05,

    MCS_MEDIA_CONTROL_OPCODE_MOVE_RELATIVE = 0x10,

    MCS_MEDIA_CONTROL_OPCODE_PREVIOUS_SEGMENT = 0x20,
    MCS_MEDIA_CONTROL_OPCODE_NEXT_SEGMENT = 0x21,
    MCS_MEDIA_CONTROL_OPCODE_FIRST_SEGMENT = 0x22,
    MCS_MEDIA_CONTROL_OPCODE_LAST_SEGMENT = 0x23,
    MCS_MEDIA_CONTROL_OPCODE_GOTO_SEGMENT = 0x24,

    MCS_MEDIA_CONTROL_OPCODE_PREVIOUS_TRACK = 0x30,
    MCS_MEDIA_CONTROL_OPCODE_NEXT_TRACK = 0x31,
    MCS_MEDIA_CONTROL_OPCODE_FIRST_TRACK = 0x32,
    MCS_MEDIA_CONTROL_OPCODE_LAST_TRACK = 0x33,
    MCS_MEDIA_CONTROL_OPCODE_GOTO_TRACK = 0x34,

    MCS_MEDIA_CONTROL_OPCODE_PREVIOUS_GROUP = 0x40,
    MCS_MEDIA_CONTROL_OPCODE_NEXT_GROUP = 0x41,
    MCS_MEDIA_CONTROL_OPCODE_FIRST_GROUP = 0x42,
    MCS_MEDIA_CONTROL_OPCODE_LAST_GROUP = 0x43,
    MCS_MEDIA_CONTROL_OPCODE_GOTO_GROUP = 0x44,
};

enum ble_mcs_media_control_point_result {
    MCS_MEDIA_CONTROL_POINT_RESULT_SUCCESS = 0x01,
    MCS_MEDIA_CONTROL_POINT_RESULT_OPCODE_NOT_SUPPORTED = 0x02,
    MCS_MEDIA_CONTROL_POINT_RESULT_MEDIA_PLAYER_INACTIVE = 0x03,
    MCS_MEDIA_CONTROL_POINT_RESULT_COMMAND_CANNOT_BE_COMPLETED = 0x04,
};

enum ble_mcs_media_control_opcodes_supported {
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_PLAY = 0x00000001,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_PAUSE = 0x00000002,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_FAST_REWIND = 0x00000004,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_FAST_FORWARD = 0x00000008,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_STOP = 0x00000010,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_MOVE_RELATIVE = 0x00000020,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_PREVIOUS_SEGMENT = 0x00000040,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_NEXT_SEGMENT = 0x00000080,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_FIRST_SEGMENT = 0x00000100,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_LAST_SEGMENT = 0x00000200,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_GOTO_SEGMENT = 0x00000400,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_PREVIOUS_TRACK = 0x00000800,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_NEXT_TRACK = 0x00001000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_FIRST_TRACK = 0x00002000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_LAST_TRACK = 0x00004000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_GOTO_TRACK = 0x00008000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_PREVIOUS_GROUP = 0x00010000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_NEXT_GROUP = 0x00020000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_FIRST_GROUP = 0x00040000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_LAST_GROUP = 0x00080000,
    MCS_MEDIA_CONTROL_OPCODES_SUPPORTED_GOTO_GROUP = 0x00100000,
};

enum ble_mcs_search_control_opcode {
    MCS_SEARCH_CONTROL_TYPE_TRACK_NAME = 0x01,
    MCS_SEARCH_CONTROL_TYPE_ARTIST_NAME,
    MCS_SEARCH_CONTROL_TYPE_ALBUM_NAME,
    MCS_SEARCH_CONTROL_TYPE_GROUP_NAME,
    MCS_SEARCH_CONTROL_TYPE_EARLIEST_YEAR,
    MCS_SEARCH_CONTROL_TYPE_LATEST_YEAR,
    MCS_SEARCH_CONTROL_TYPE_GENRE,
    MCS_SEARCH_CONTROL_TYPE_ONLY_TRACKS,
    MCS_SEARCH_CONTROL_TYPE_ONLY_GROUPS,
    MCS_SEARCH_CONTROL_TYPE_RFU,
};

enum ble_mcs_search_control_result {
    MCS_SEARCH_CONTROL_RESULT_SUCCESS = 0x01,
    MCS_SEARCH_CONTROL_RESULT_FAILURE = 0x02,
};

enum ble_mcs_error_code {
    MCS_ERROR_CODE_VALUE_CHANGED_DURING_LONG_READ = 0x80,
};

struct gmcs_write_playback_speed_event {
    int8_t speed;
};

struct gmcs_write_track_position_event {
    int32_t position;
};

struct gmcs_write_object_id_event {
   struct ble_object_id id;
};

struct gmcs_write_playing_order_event {
   enum ble_mcs_playing_order order;
};

struct gmcs_write_media_control_point_event {
   enum ble_mcs_media_control_opcode opcode;
   uint8_t param[0];
};

struct gmcs_write_media_control_point_move_relative_event {
   enum ble_mcs_media_control_opcode opcode;
   int32_t val;
};

struct gmcs_write_media_control_point_goto_segment_event {
   enum ble_mcs_media_control_opcode opcode;
   int32_t val;
};

struct gmcs_write_media_control_point_goto_track_event {
   enum ble_mcs_media_control_opcode opcode;
   int32_t val;
};

struct gmcs_write_media_control_point_goto_group_event {
   enum ble_mcs_media_control_opcode opcode;
   int32_t val;
};

struct gmcs_search_control_point_item {
    uint8_t length;
    uint8_t type;
    uint8_t param[0];
};

struct gmcs_write_search_control_point_event {
   uint8_t num_items;
   struct gmcs_search_control_point_item items[0];
};