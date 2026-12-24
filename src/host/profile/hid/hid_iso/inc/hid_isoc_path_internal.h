/********************************************************************************************************
 * @file    hid_isoc_path_internal.h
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
#ifndef TLK_BLUETOOTH_SRC_B92_HID_ISOC_PATH_INTERNAL_H
#define TLK_BLUETOOTH_SRC_B92_HID_ISOC_PATH_INTERNAL_H
void hid_isoc_path_select_hybrid_cb(uint16_t conn_handle, uint32_t err);
void hid_isoc_path_select_default_cb(uint16_t conn_handle, uint32_t err);
void hid_isoc_path_set_cis_param(uint16_t report_interval, uint8_t confirmation, uint8_t repetition,
                                 uint8_t size_for_output, uint8_t size_for_input);
void hid_isoc_path_init(void);
#endif //TLK_BLUETOOTH_SRC_B92_HID_ISOC_PATH_INTERNAL_H