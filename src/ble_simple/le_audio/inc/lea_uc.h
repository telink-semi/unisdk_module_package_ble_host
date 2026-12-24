
typedef void (*found_connectable_us_callback)(uint8_t addr_type, const uint8_t addr[6], const uint8_t *device_name, int8_t rssi);

struct discovery_us_init_param {
    found_connectable_us_callback found_callback;
};

void lea_unicast_client_initial(void);

void lea_uc_discovery_us(const struct discovery_us_init_param *param);

void lea_uc_set_discovery_filter(uint8_t srik[16]);

void lea_uc_clear_discovery_filter(void);
