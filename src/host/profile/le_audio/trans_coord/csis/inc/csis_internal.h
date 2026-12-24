/********************************************************************************************************
 * @file    csis_internal.h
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

/** @brief Set Member Lock Status */
enum {
    BLE_CSIS_UNLOCKED = 0x01,
    BLE_CSIS_LOCKED = 0x02,
};

struct ble_csis_set_identity_resolving_key_value_format {
    uint8_t type;
    uint8_t value[16];
};

void ble_csis_toolbox_sdf(uint16_t conn_handle, const uint8_t sink_in[16], uint8_t sink_out[16]);

void ble_csis_generate_rsi(uint8_t rsi[6], const uint8_t sirk[16]);
