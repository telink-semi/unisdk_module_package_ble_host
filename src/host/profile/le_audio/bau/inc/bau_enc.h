/********************************************************************************************************
 * @file    bau_enc.h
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
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "bau.h"

/**
 *   @brief Encode/build the Broadcast Audio URI as a raw string.
 *
 *   @param[in]  uri            Pointer to the URI structure
 *   @param[out] uri_str        Buffer for URI string
 *   @param[in]  uri_str_size   Size of the buffer
 *   @param[out] uri_str_len    Final length of URI string
 *
 *   @return BAU status.
 */
bau_status_t ble_baus_encode_uri(const ble_bau_uri_t *uri, char *uri_str, size_t uri_str_size, size_t *uri_str_len);
