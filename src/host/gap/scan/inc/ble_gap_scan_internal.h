/********************************************************************************************************
 * @file    ble_gap_scan_internal.h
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

#define BLE_HOST_GAP_SCAN_LEGACY_MAX_DATA_LEN        31

#define BLE_HOST_GAP_SCAN_ADV_IND_TYPE               0x00        /** < Connectable and scannable. */
#define BLE_HOST_GAP_SCAN_ADV_DIRECT_IND_TYPE        0x01        /** < Connectable directed, non-scannable. */
#define BLE_HOST_GAP_SCAN_ADV_SCAN_IND_TYPE          0x02        /** < Scannable, non-connectable. */
#define BLE_HOST_GAP_SCAN_ADV_NONCONN_TYPE           0x03        /** < Non-connectable and non-scannable. */
#define BLE_HOST_GAP_SCAN_ADV_SCAN_RSP_TYPE          0x04        /** < Scannable, non-connectable, with scan response. */

#define BLE_HOST_GAP_EXT_SCAN_ADV_NONCONN_TYPE           0x00        /** < Non-connectable and non-scannable. */
#define BLE_HOST_GAP_EXT_SCAN_ADV_SCAN_IND_TYPE          0x02        /** < Scannable, non-connectable. */
#define BLE_HOST_GAP_EXT_SCAN_ADV_IND_TYPE               0x03        /** < Connectable and scannable. */
#define BLE_HOST_GAP_EXT_SCAN_ADV_DIRECT_IND_TYPE        0x05        /** < Connectable directed, non-scannable. */
#define BLE_HOST_GAP_EXT_SCAN_ADV_SCAN_RSP_2_ADV_SCAN_IND_TYPE 0x0A  /** < Scannable, non-connectable, with scan response. */
#define BLE_HOST_GAP_EXT_SCAN_ADV_SCAN_RSP_2_ADV_IND_TYPE 0x0B       /** < Connectable and scannable, with scan response. */

#define BLE_HOST_GAP_EXT_ADV_EXT_NON_UNDIRECTED

#define BLE_HOST_GAP_EXT_ADV_CONNECTABLE_ADV(evt_type)   ((evt_type) & (1<<0))
#define BLE_HOST_GAP_EXT_ADV_SCANNABLE_ADV(evt_type)     ((evt_type) & (1<<1))
#define BLE_HOST_GAP_EXT_ADV_DIRECTED_ADV(evt_type)      ((evt_type) & (1<<2))
#define BLE_HOST_GAP_EXT_ADV_LEGACY_PDU(evt_type)        ((evt_type) & (1<<4))

#define BLE_HOST_GAP_EXT_ADV_DATA_STATUS(evt_type)        (((evt_type)>>5) & 0x03)


#define BLE_HOST_GAP_SCAN_ADV_EVT_TYPE_ADV_IND 0x00
#define BLE_HOST_GAP_SCAN_ADV_EVT_TYPE_ADV_DIRECT_IND 0x01
#define BLE_HOST_GAP_SCAN_ADV_EVT_TYPE_ADV_SCAN_IND 0x02
#define BLE_HOST_GAP_SCAN_ADV_EVT_TYPE_ADV_NONCONN_IND 0x03
#define BLE_HOST_GAP_SCAN_ADV_EVT_TYPE_SCAN_RSP 0x04
