/********************************************************************************************************
 * @file    bap_assistant.h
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
enum ble_bap_assistant_event_id {
    BAP_ASSISTANT_EVENT_ID_SCAN_SOURCE,
    BAP_ASSISTANT_EVENT_ID_SCAN_FINISH,
};

struct ble_bap_assistant_scan_source_event {
    uint8_t sid;
    uint8_t addr_type;
    uint8_t addr[6];
    uint32_t broadcast_id;
    uint16_t pa_interval;
    int8_t rssi;
    uint8_t broadcast_name_len;
    const uint8_t *broadcast_name;
};

struct ble_bap_assistant_scan_finish_event {
    bool success;
    bool base_info_valid;
    struct ble_bap_sink_base_info base_info;
};

struct ble_lea_bap_assistant_add_source {
    uint8_t address_type;
    uint8_t address[6];
    uint8_t sid;
    uint32_t broadcast_id;
    uint16_t pa_interval;
    uint32_t bis_sync;
    const struct lea_metadata_parsed *p_metadata;
};

#define bap_assistant_modify_source ble_bass_modify_source_params

typedef bool(*ble_bap_assistant_event_callback)(enum ble_bap_assistant_event_id event, const void *event_msg);

void ble_lea_initial_bap_assistant_role(ble_bap_assistant_event_callback callback);

int ble_lea_bap_assistant_start_scan(uint16_t conn_handle);

int ble_lea_bap_assistant_stop_scan(uint16_t conn_handle);

int ble_lea_bap_assistant_add_source_no_pa_sync(uint16_t conn_handle, const struct ble_lea_bap_assistant_add_source *p_add_source);

int ble_lea_bap_assistant_add_source_sync_pa(uint16_t conn_handle, const struct ble_lea_bap_assistant_add_source *p_add_source);

int ble_lea_bap_assistant_add_source_sync_pa_past(uint16_t conn_handle, const struct ble_lea_bap_assistant_add_source *p_add_source);

int ble_lea_bap_assistant_modify_source(uint16_t conn_handle, const struct bap_assistant_modify_source *p_modify_source);

int ble_lea_bap_assistant_remove_source(uint16_t conn_handle, uint8_t source_id);

int ble_lea_bap_assistant_set_broadcast_code(uint16_t conn_handle, uint8_t source_id, const uint8_t broadcast_code[16]);
