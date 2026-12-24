/********************************************************************************************************
 * @file    esls.h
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

struct ble_esl_esl_address {
    uint8_t esl_id;
    uint8_t group_id : 7;
};

struct ble_esl_key_material {
    uint8_t session_key[16];
    uint8_t iv[8];
};

enum ble_esl_state {
    BLE_ESL_STATE_UNASSOCIATED,
    BLE_ESL_STATE_CONFIGURING,
    BLE_ESL_STATE_SYNCHRONIZED,
    BLE_ESL_STATE_UPDATING,
    BLE_ESL_STATE_UNSYNCHRONIZED,
};

#define BLE_ESL_BROADCAST_ESL_ID 0xff
#define BLE_ESL_LED_TYPE_Pos              6
#define BLE_ESL_LED_TYPE_Msk              0xC0

#define BLE_ESL_LED_BLUE_Pos              4
#define BLE_ESL_LED_BLUE_Msk              0x30

#define BLE_ESL_LED_GREEN_Pos             2
#define BLE_ESL_LED_GREEN_Msk             0x0C

#define BLE_ESL_LED_RED_Pos               0
#define BLE_ESL_LED_RED_Msk               0x03

#define BLE_ESL_LED_FIELD_SET(FIELD, VAL) ((VAL << FIELD##_Pos) & FIELD##_Msk)
#define BLE_ESL_LED_FIELD_GET(FIELD, VAL) ((VAL & FIELD##_Msk) >> FIELD##_Pos)

// ESLS 3.9.1.1 Command opcodes: "The shortest possible TLV is 2 octets in size, and the longest is 17 octets."
#define BLE_ESL_CMD_RSP_MIN_LENGTH 2
#define BLE_ESL_CMD_RSP_MAX_LENGTH 17

enum ble_esls_control_point_command_opcode {
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_PING                = 0x00,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_UNASSOCIATE_FROM_AP = 0X01,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_SERVICE_RESET       = 0x02,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_FACTORY_RESET       = 0x03,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_UPDATE_COMPLETE     = 0x04,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_0            = 0x0F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_1            = 0x1F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_2            = 0x2F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_3            = 0x3F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_4            = 0x4F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_5            = 0x5F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_6            = 0x6F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_7            = 0x7F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_8            = 0x8F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_9            = 0x9F,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_A            = 0xAF,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_B            = 0xBF,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_C            = 0xCF,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_D            = 0xDF,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_E            = 0xEF,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_VENDOR_F            = 0xFF,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_READ_SENSOR_DATA    = 0x10,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_REFRESH_DISPLAY     = 0x11,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_DISPLAY_IMAGE       = 0x20,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_DISPLAY_TIMED_IMAGE = 0x60,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_LED_CONTROL         = 0xB0,
    BLE_ESLS_CONTROL_POINT_COMMAND_OPCODE_LED_TIMED_CONTROL   = 0xF0,
};

typedef struct __attribute__((packed))
{
    uint8_t opcode;
    uint8_t esl_id;
} ble_esls_control_point_command_hdr_t, ble_esls_control_point_command_ping_t, ble_esls_control_point_command_unassociate_from_ap_t, ble_esls_control_point_command_service_reset_t,
    ble_esls_control_point_command_factory_reset_t, ble_esls_control_point_command_update_complete_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t sensor_id;
} ble_esls_control_point_command_read_sensor_data_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t display_id;
} ble_esls_control_point_command_refresh_display_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t display_id;
    uint8_t image_id;
} ble_esls_control_point_command_display_image_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t display_id;
    uint8_t image_id;
    uint32_t absolute_time;
} ble_esls_control_point_command_display_timed_image_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t led_id;
    uint8_t color_red   : 2;
    uint8_t color_green : 2;
    uint8_t color_blue  : 2;
    uint8_t brightness : 2;
    uint8_t flashing_pattern[7];
    uint16_t repeat_type     : 1;
    uint16_t repeat_duration : 15;
} ble_esls_control_point_command_led_control_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t led_id;
    uint8_t color_red   : 2;
    uint8_t color_green : 2;
    uint8_t color_blue  : 2;
    uint8_t brightness : 2;
    uint8_t flashing_pattern[7];
    uint16_t repeat_type     : 1;
    uint16_t repeat_duration : 15;
    uint32_t absolute_time;
} ble_esls_control_point_command_led_timed_control_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_command_hdr_t hdr;
    uint8_t parameters[];
} ble_esls_control_point_command_vendor_specific_t;

enum ble_esls_control_point_response_opcode_t
{
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_ERROR                      = 0x00,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_LED_STATE                  = 0x01,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_BASIC_STATE                = 0x10,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_DISPLAY_STATE              = 0x11,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_0             = 0x0E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_1             = 0x1E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_2             = 0x2E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_3             = 0x3E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_4             = 0x4E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_5             = 0x5E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_6             = 0x6E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_7             = 0x7E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_8             = 0x8E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_9             = 0x9E,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_A             = 0xAE,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_B             = 0xBE,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_C             = 0xCE,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_D             = 0xDE,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_E             = 0xEE,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_F             = 0xFE,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_0 = 0x0F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_1 = 0x1F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_2 = 0x2F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_3 = 0x3F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_4 = 0x4F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_5 = 0x5F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_6 = 0x6F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_7 = 0x7F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_8 = 0x8F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_9 = 0x9F,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_A = 0xAF,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_B = 0xBF,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_C = 0xCF,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_D = 0xDF,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_E = 0xEF,
    BLE_ESLS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_F = 0xFF,
};

#define BLC_ESLS_SENSOR_VALUE_OPCODE(SENSOR_VALUE_LENGTH) (BLC_ESLSS_CONTROL_POINT_RESPONSE_OPCODE_SENSOR_VALUE_0 | (SENSOR_VALUE_LENGTH << 4))

//
#define BLC_ESLS_VENDOR_SPECIFIC_RESPONSE_OPCODE(PAYLOAD_LENGTH) (BLC_ESLSS_CONTROL_POINT_RESPONSE_OPCODE_VENDOR_SPECIFIC_RESPONSE_0 | ((PAYLOAD_LENGTH - 1) << 4))E
enum ble_esls_error_code {
    BLE_ESLS_ERROR_CODE_UNSPECIFIED               = 0x01,
    BLE_ESLS_ERROR_CODE_INVALID_OPCODE            = 0x02,
    BLE_ESLS_ERROR_CODE_INVALID_STATE             = 0x03,
    BLE_ESLS_ERROR_CODE_INVALID_IMAGE_INDEX       = 0x04,
    BLE_ESLS_ERROR_CODE_IMAGE_NOT_AVAILABLE       = 0x05,
    BLE_ESLS_ERROR_CODE_INVALID_PARAMETERS        = 0x06,
    BLE_ESLS_ERROR_CODE_CAPACITY_LIMIT            = 0x07,
    BLE_ESLS_ERROR_CODE_INSUFFICIENT_BATTERY      = 0x08,
    BLE_ESLS_ERROR_CODE_INSUFFICIENT_RESOURCES    = 0x09,
    BLE_ESLS_ERROR_CODE_RETRY                     = 0x0A,
    BLE_ESLS_ERROR_CODE_QUEUE_FULL                = 0x0B,
    BLE_ESLS_ERROR_CODE_IMPLAUSIBLE_ABSOLUTE_TIME = 0x0C,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_0         = 0xF0,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_1         = 0xF1,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_2         = 0xF2,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_3         = 0xF3,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_4         = 0xF4,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_5         = 0xF5,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_6         = 0xF6,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_7         = 0xF7,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_8         = 0xF8,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_9         = 0xF9,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_A         = 0xFA,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_B         = 0xFB,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_C         = 0xFC,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_D         = 0xFD,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_E         = 0xFE,
    BLE_ESLS_ERROR_CODE_VENDOR_SPECIFIC_F         = 0xFF,
};

typedef struct __attribute__((packed))
{
    uint8_t opcode;
    uint8_t parameters[];
} ble_esls_control_point_response_hdr_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_response_hdr_t hdr;
    uint8_t error;
} ble_esls_control_point_response_error_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_response_hdr_t hdr;
    uint8_t led_id;
} ble_esls_control_point_response_led_state_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_response_hdr_t hdr;
    uint16_t service_needed : 1;
    uint16_t synchronized : 1;
    uint16_t active_led : 1;
    uint16_t pending_led_update : 1;
    uint16_t pending_display_update : 1;
} ble_esls_control_point_response_basic_state_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_response_hdr_t hdr;
    uint8_t display_id;
    uint8_t image_id;
} ble_esls_control_point_response_display_state_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_response_hdr_t hdr;
    uint8_t sensor_id;
    uint8_t sensor_data[];
} ble_esls_control_point_response_sensor_value_t;

typedef struct __attribute__((packed))
{
    ble_esls_control_point_response_hdr_t hdr;
    uint8_t parameters[];
} ble_esls_control_point_response_vendor_specific_t;

enum ble_esls_display_type {
    BLE_ESLS_DISPLAY_TYPE_BLACK_WHITE = 0x01,
    BLE_ESLS_DISPLAY_TYPE_THREE_GRAY_SCALE,
    BLE_ESLS_DISPLAY_TYPE_FOUR_GRAY_SCALE,
    BLE_ESLS_DISPLAY_TYPE_EIGHT_GRAY_SCALE,
    BLE_ESLS_DISPLAY_TYPE_SIXTEEN_GRAY_SCALE,
    BLE_ESLS_DISPLAY_TYPE_RED_BLACK_WHITE,
    BLE_ESLS_DISPLAY_TYPE_YELLOW_BLACK_WHITE,
    BLE_ESLS_DISPLAY_TYPE_RED_YELLOW_BLACK_WHITE,
    BLE_ESLS_DISPLAY_TYPE_SEVEN_COLOR,
    BLE_ESLS_DISPLAY_TYPE_SIXTEEN_COLOR,
    BLE_ESLS_DISPLAY_TYPE_FULL_RGB,
};

struct ble_esls_display_data {
    uint16_t width;
    uint16_t height;
    uint8_t display_type;
};

enum ble_esls_sensor_information_size {
    BLE_ESLS_SENSOR_INFORMATION_SIZE_0 = 0x00,
    BLE_ESLS_SENSOR_INFORMATION_SIZE_1,
};

struct ble_esls_sensor_information {
    enum ble_esls_sensor_information_size size;

    union
    {
        uint16_t sensor_type_0;
        uint32_t sensor_type_1;
    };
};

enum ble_esls_led_information_type {
    BLE_ESLS_LED_INFORMATION_SRGB = 0x00,
    BLE_ESLS_LED_INFORMATION_MONOCHROME,
};

struct ble_esls_led_information {
    uint8_t type : 2;
    uint8_t blue : 2;
    uint8_t green : 2;
    uint8_t red : 2;
};