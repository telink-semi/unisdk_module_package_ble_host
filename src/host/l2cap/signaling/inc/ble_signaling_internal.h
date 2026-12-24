/********************************************************************************************************
 * @file    ble_signaling_internal.h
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

#define BLE_HOST_SIGNALING_MINIMUM_MTU         23
#define BLE_HOST_SIGNALING_MINIMUM_MPS         23
#define BLE_HOST_SIGNALING_MAXIMUM_MPS         65533

#define BLE_HOST_SIGNALING_CREDIT_MINIMUM_MTU  64
#define BLE_HOST_SIGNALING_CREDIT_MINIMUM_MPS  64
#define BLE_HOST_SIGNALING_CREDIT_MAXIMUM_MPS  65533

typedef void (*ble_host_signaling_send_finish_callback)(uint16_t conn_handle, bool result, const void *arg);

struct ble_signaling_conn_info {
    uint8_t send_identifier;
    uint8_t send_code;
    uint16_t conn_handle;
    ble_host_sal_timer_handle_t package_timer;
    ble_host_signaling_send_finish_callback callback;
};

/**
 * @brief       Get the signaling package handler by code.
 * @param[in]   code        - the signaling code.
 * @return      pointer to the signaling handler function, or NULL if not found.
 */
ble_host_signaling_handler ble_host_signaling_get_package_handler(uint8_t code);

/**
 * @brief       Package a command reject response.
 * @param[out]  tx_buff     - pointer to the transmit buffer.
 * @param[in]   identifier  - the identifier of the request.
 * @param[in]   reason      - the reject reason.
 * @param[in]   reason_data - the reason data (used for MTU_EXCEEDED and INVALID_CID_REQUEST).
 * @return      the length of the packaged response, or 0 if invalid reason.
 */
uint16_t ble_host_signaling_package_command_reject_rsp(struct ble_signaling_pdu_format *tx_buff, uint8_t identifier, enum ble_signaling_reject_reason reason, uint32_t reason_data);

/**
 * @brief       Package a command not understood response.
 * @param[out]  tx_buff     - pointer to the transmit buffer.
 * @param[in]   identifier  - the identifier of the request.
 * @return      the length of the packaged response.
 */
uint16_t ble_host_signaling_package_understood(struct ble_signaling_pdu_format *tx_buff, uint8_t identifier);

/**
 * @brief       Update connection parameters via signaling.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   p_params       - pointer to the connection parameter update parameters.
 * @return      true if the parameters are accepted, false if rejected.
 */
bool ble_host_signaling_update_conn_param(uint16_t conn_handle, const struct ble_host_signaling_conn_param_update_param *p_params);

int ble_host_signaling_send_flow_control_credit_ind(uint16_t conn_handle, uint16_t cid, uint16_t credit);

struct ble_host_signaling_connection_response {
    uint16_t mtu;
    uint16_t mps;
    uint16_t initial_credits;
    uint16_t result;
    uint8_t dst_cid_number;
    uint16_t dst_cid[5];
};

struct ble_host_signaling_connection_request {
    uint16_t spsm;
    uint16_t mtu;
    uint16_t mps;
    uint16_t initial_credits;
    uint8_t source_cid_number;
    uint16_t source_cid[5];
    ble_host_signaling_send_finish_callback callback;
};

struct ble_host_signaling_reconfigure_request {
    uint16_t mtu;
    uint16_t mps;
    uint8_t dst_cid_number;
    uint16_t dst_cid[5];
    ble_host_signaling_send_finish_callback callback;
};

int ble_host_signaling_send_le_credit_based_connection_request(uint16_t conn_handle, const struct ble_host_signaling_connection_request *param);

int ble_host_signaling_send_credit_based_connection_request(uint16_t conn_handle, const struct ble_host_signaling_connection_request *param);

int ble_host_signaling_send_credit_based_reconfigure_request(uint16_t conn_handle, const struct ble_host_signaling_reconfigure_request *param);

void ble_host_signaling_delete_conn_info(uint16_t conn_handle);

int ble_host_signaling_send_disconnect_request(uint16_t conn_handle, uint16_t dst_cid, uint16_t src_cid);
