
#define BLE_HOST_COC_EATT_COUNT_MAX 5

#define BLE_HOST_COC_SPSM_IPSP              0x0023
#define BLE_HOST_COC_SPSM_OTS               0x0025
#define BLE_HOST_COC_SPSM_EATT              0x0027

#define BLE_HOST_COC_SPSM_DYNAMIC_MINIMUM   0x0080
#define BLE_HOST_COC_SPSM_DYNAMIC_MAXIMUM   0x00FF

#define BLE_HOST_COC_CHANNEL_MAX_COUNT      64
#define BLE_HOST_COC_CHANNEL_ID_START       0x0040
#define BLE_HOST_COC_CHANNEL_ID_END         0x007F

#define BLE_HOST_COC_CHECK_DYNAMIC_SPSM(spsm)      ((spsm) >= BLE_HOST_COC_SPSM_DYNAMIC_MINIMUM && (spsm) <= BLE_HOST_COC_SPSM_DYNAMIC_MAXIMUM)
#define BLE_HOST_COC_CHECK_SIG_ASSIGNED_SPSM(spsm) ((spsm) == BLE_HOST_COC_SPSM_IPSP || (spsm) == BLE_HOST_COC_SPSM_OTS || (spsm) == BLE_HOST_COC_SPSM_EATT)
#define BLE_HOST_COC_CHECK_DYNAMIC_CID(cid)        ((cid) >= BLE_HOST_COC_CHANNEL_ID_START && (cid) <= BLE_HOST_COC_CHANNEL_ID_END)

struct ble_host_coc_control {
    uint16_t conn_handle;
    uint16_t spsm;
    uint16_t src_cid;
    uint16_t dst_cid;

    uint16_t mps;
    uint16_t mtu;
    uint16_t receive_credits_initial;
    uint16_t receive_credits;
    uint16_t send_credits;

    uint16_t received_mps;
    uint16_t received_mtu;
};

uint16_t ble_host_coc_get_mtu(void);

uint16_t ble_host_coc_get_mps(void);

uint16_t ble_host_coc_get_initial_credit(void);

struct ble_host_coc_control *ble_host_coc_get_control_env_by_src_id(uint16_t conn_handle, uint16_t src_cid);

struct ble_host_coc_control *ble_host_coc_create_control_env(uint16_t conn_handle, uint16_t spsm, uint16_t src_cid);

void ble_host_coc_report_connect_event(uint16_t conn_handle, struct ble_host_coc_control *p_coc_env);
void ble_host_coc_report_disconnect_event(uint16_t conn_handle, struct ble_host_coc_control *p_coc_env);
void ble_host_coc_report_mtu_update_event(uint16_t conn_handle, struct ble_host_coc_control *p_coc_env);

void ble_host_coc_receive_credit_value(uint16_t conn_handle, uint16_t src_cid, uint16_t credits);

void ble_host_coc_receive_connection_rsp_by_le_credit(uint16_t conn_handle, uint16_t dst_cid, uint16_t mtu, uint16_t mps, uint16_t initial_credit, bool result);

uint16_t ble_host_coc_get_eatt_info(uint16_t conn_handle, uint16_t src_cid[5]);

#if BLE_HOST_COC_EATT_COUNT_MAX > 5
#error "BLE_HOST_COC_EATT_COUNT_MAX should be less than or equal to 5"
#endif
