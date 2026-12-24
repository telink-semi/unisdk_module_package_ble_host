/********************************************************************************************************
 * @file    ble_sch_internal.h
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

/**
 *   @brief enumeration of ble host scheduler events id.
 */
enum ble_host_scheduler_event_id {
    BLE_HOST_HCI_RECV_SCH_EVT_ID,
    BLE_HOST_HCI_ACL_DATA_TX_SCH_EVT_ID,
    BLE_HOST_L2CAP_TX_SCH_EVT_ID,
};

/**
 *   @brief ble scheduler event callback type.
 *
 *   @note This callback is called when the scheduler event is triggered.
 */
typedef void (*ble_sch_event_callback)(void);

/**
 *   @brief ble scheduler initialization function.
 *
 *   @note This function should be called before using the scheduler.
 */
void ble_schedule_init(void);

/**
 *   @brief ble scheduler set event function.
 *
 *   @param[in] event_id  event id to be set.
 *
 *   @return none.
 */
void ble_schedule_set_event(uint8_t event_id);

/**
 *   @brief ble scheduler register event function.
 *
 *   @param[in] event_id  event id to be registered.
 *   @param[in] callback  event callback function.
 *
 *   @return none.
 */
void ble_schedule_register_event(uint8_t event_id, ble_sch_event_callback callback);
