/********************************************************************************************************
 * @file    hid_isos_path_internal.h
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
void hid_isos_path_register(uint16_t acl_handle, uint8_t cig_id, uint8_t cis_id,void (*cb)(uint16_t,int));
void hid_isos_path_unregister(uint16_t acl_handle);
int hid_isos_path_send_iso_data(uint16_t acl_handle, uint8_t *data, uint16_t length);
enum{
    BLE_HID_ISOS_PATH_EVENT_CIS_ESTABLISHED,
    BLE_HID_ISOS_PATH_EVENT_CIS_DISCONNECTED,
};