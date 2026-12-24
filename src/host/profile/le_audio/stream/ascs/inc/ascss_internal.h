/********************************************************************************************************
 * @file    ascss_internal.h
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
/***** ASCS Server defines *****/

#define BLE_ASCS_SERVER_SUPPORT_MAX_COUNT       PRF_PERIPHERAL_MAX_COUNT

#define BLE_ASCS_SERVER_MAX_ASE_COUNT          (8)

struct ble_ascs_server_ase_info {
    uint8_t id;
    uint8_t type;
    uint16_t handle;
};

struct ble_ascs_server_ase_state {
    uint8_t type;        /** < refer to enum lea_ascs_ase_type */
    uint8_t state;       /** < refer to enum lea_ascs_ase_state */
    uint16_t cis_handle;
    uint16_t max_sdu;
    bool notify_flag;
    bool cis_establish;
    bool data_path_setup;
    uint32_t presentation_delay;
    uint32_t sdu_interval;

    struct lea_codec_specific_config_parsed codec_config;

    union {
        struct ascs_idle_state_format idle_state;
        struct ascs_releasing_state_format releasing_state;
    };

    struct ascs_codec_config_state_format codec_state;
    struct ascs_qos_config_state_format qos_state;
    union {
        struct ascs_other_state_format other_state;
        struct ascs_enabling_state_format enabling_state;
        struct ascs_streaming_state_format streaming_state;
        struct ascs_disabling_state_format disabling_state;
    };
};

struct ascss_conn_info {
    uint16_t conn_handle;
    struct ble_ascs_server_ase_state ase_state[0];
};

struct ble_ascs_server {
    uint16_t ase_control_point_handle; /** < for any connection ASE control point handle is same, so only need one handle. */
    uint16_t ase_control_point_ccc_handle; /** < ASE control point CCC handle */
    uint8_t ase_count;      /** < Number of ASEs supported by the server */
    struct ble_ascs_config_param config_param;
    struct ble_ascs_server_ase_info ase_info[BLE_ASCS_SERVER_MAX_ASE_COUNT];

    struct ascss_conn_info *p_ascss_conn_info[BLE_ASCS_SERVER_SUPPORT_MAX_COUNT];
};

struct ble_ascs_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_ascs_server ascs_server;
};

#define BLE_ASCS_SERVER_INIT_HANDLE_WITH_CCC(characteristic)  BLE_PRF_SERVER_INIT_HANDLE_WITH_CCC(ascs, ASCS, characteristic)
#define BLE_ASCS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(ascs, characteristic, uuid)

void ble_ascss_push_all_ase_state_notify(uint16_t conn_handle);

const struct ble_ascs_server_ase_state *ble_ascss_find_ase_info_by_id(uint16_t conn_handle, uint8_t ase_id);
void ble_ascss_set_cis_conn_handle(uint16_t conn_handle, uint8_t cig_id, uint8_t cis_id, uint16_t cis_conn_handle);
void ble_ascss_set_cis_established(uint16_t conn_handle, uint16_t cis_handle);
void ble_ascss_set_cis_disconnected(uint16_t conn_handle, uint16_t cis_handle);
void ble_ascss_set_output_enter_stream(struct ble_ascs_server_ase_state *p_ase);

