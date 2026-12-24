/********************************************************************************************************
 * @file    ble_att_internal.h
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

struct atts_group **ble_host_att_get_atts_header(void);

void ble_host_att_set_remote_mtu(uint16_t conn_handle, uint16_t mtu);

/**
 *  @brief packs an error response PDU with the given parameters.
 *
 *  @param[in] opcode The ATT opcode of the request that caused the error.
 *  @param[in] handle The handle of the attribute that caused the error.
 *  @param[in] reason The reason for the error refer to enum attribute_error_code.
 *  @param[out] txBuff The buffer to pack the error response into.
 *
 *  @return The length of the packed error response PDU.
*/
uint16_t ble_att_package_error_rsp(uint8_t opcode, uint16_t handle, uint8_t reason, void *txBuff);

/**
 * @brief       Check if the maximum number of notifications is pending.
 * @return      true if the maximum number of notifications is pending, false otherwise.
 */
bool ble_host_get_max_ntf_pending(void);

/**
 * @brief       Change the maximum number of notifications.
 * @param[in]   count The number of notifications to change.
 * @return      none.
 */
void ble_host_change_max_ntf_pending(int16_t count);

bool ble_host_eatt_is_connected(uint16_t conn_handle, uint16_t cid);

uint16_t ble_host_eatt_get_mtu(uint16_t conn_handle, uint16_t cid);

int ble_host_eatt_send_package(uint16_t conn_handle, uint16_t cid, const uint8_t *data, uint16_t data_len);
