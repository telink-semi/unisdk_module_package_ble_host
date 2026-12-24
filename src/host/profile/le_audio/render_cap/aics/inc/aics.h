/********************************************************************************************************
 * @file    aics.h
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
#pragma once

#define AICS_AUDIO_INPUT_DESC_MAX_SIZE  (50)

typedef enum blt_aics_error_code {
    AICS_ERRCODE_INVALID_CHANGE_COUNTER = 0x80,
    AICS_ERRCODE_OPCODE_NOT_SUPPORTED = 0x81,
    AICS_ERRCODE_MUTE_DISABLE = 0x82,
    AICS_ERRCODE_VALUE_OUT_OF_RANGE = 0x83,
    AICS_ERRCODE_GAIN_MODE_CHANGE_NOT_ALLOWED = 0x84,
} blt_aics_error_code_t;

/* Audio Input Control Point request opcodes */
enum aics_audio_input_opcode {
    AICS_OPCODE_SET_GAIN_SETTING = 0x01,
    AICS_OPCODE_UNMUTE = 0x02,
    AICS_OPCODE_MUTE = 0x03,
    AICS_OPCODE_SET_MANUAL_GAIN_MODE = 0x04,
    AICS_OPCODE_SET_AUTOMATIC_GAIN_MODE = 0x05,
    AICS_OPCODE_MAX,
};

typedef enum blt_aics_mute {
    AICS_MUTE_NOT_MUTED = 0x00,             // Not muted
    AICS_MUTE_MUTED,                        // Muted
    AICS_MUTE_DISABLED,                     // Disabled
    AICS_MUTE_RFU
} blt_aics_mute_t;

typedef enum blt_aics_gain_mode {
    AICS_GAIN_MODE_MANUAL_ONLY = 0x00,      // Manual only
    AICS_GAIN_MODE_AUTOMATIC_ONLY,          // Automatic only
    AICS_GAIN_MODE_MANUAL,                  // Manual
    AICS_GAIN_MODE_AUTOMATIC,               // Automatic
    AICS_GAIN_MODE_RFU
} blt_aics_gain_mode_t;

typedef enum blt_aics_audio_input_type {
    AICS_INPUT_TYPE_UNSPECIFIED = 0x00,     // Unspecified Input
    AICS_INPUT_TYPE_BLUETOOTH,              // Bluetooth Audio Stream
    AICS_INPUT_TYPE_MICROPHONE,             // Microphone
    AICS_INPUT_TYPE_ANALOG,                 // Analog Interface
    AICS_INPUT_TYPE_DIGITAL,                // Digital Interface
    AICS_INPUT_TYPE_RADIO,                  // AM/FM/XM/etc
    AICS_INPUT_TYPE_STREAMING,              // Streaming Audio Source
    AICS_INPUT_TYPE_RFU
} blt_aics_audio_input_type_t;

typedef enum blt_aics_audio_input_status {
    AICS_INPUT_STATUS_INACTIVE = 0x00,      // Audio input inactive
    AICS_INPUT_STATUS_ACTIVE,               // Audio input active
    AICS_INPUT_STATUS_RFU
} blt_aics_audio_input_status_t;

typedef struct blt_aics_audio_input_state {
    int8_t gain_setting;                    // Gain_Setting range(-128 to 127)
    uint8_t mute;                           // Mute, \sa blt_aics_mute_t
    uint8_t gain_mode;                      // Gain mode, \sa blt_aics_gain_mode_t
    uint8_t change_counter;                 // Change counter range(0-255)
} blt_aics_audio_input_state_t;

typedef struct blt_aics_gain_setting {
    uint8_t gain_units;                     // Gain Setting Units, 0.1dB
    int8_t gain_min;                        // Gain Setting Minimum >= -128
    int8_t gain_max;                        // Gain Setting Maximum <= 127, -128<=minGain<maxGain<=127
} blt_aics_gain_setting_prop_t;
