/********************************************************************************************************
 * @file    gmass_internal.h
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
/***** GMAS Server defines *****/

struct ble_gmas_server {
    /* Characteristic value handle */
    uint16_t gmap_role_handle;      /* GMAP Role characteristic handle */
    uint16_t ugg_features_handle;   /* UGG features characteristic handle */
    uint16_t ugt_features_handle;   /* UGT features characteristic handle */
    uint16_t bgs_features_handle;   /* BGS features characteristic handle */
    uint16_t bgr_features_handle;   /* BGR features characteristic handle */

    uint8_t gmap_role;              /* GMAP Role characteristic value */
    uint8_t ugg_features;           /* UGG features characteristic value */
    uint8_t ugt_features;           /* UGT features characteristic value */
    uint8_t bgs_features;           /* BGS features characteristic value */
    uint8_t bgr_features;           /* BGR features characteristic value */
};

struct ble_gmas_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_gmas_server gmas_server;
};

#define BLE_GMAS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(gmas, GMAS, characteristic)
#define BLE_GMAS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(gmas, characteristic, uuid)