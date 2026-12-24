
struct lea_us_headset_param {
    const char *device_name;
    uint16_t interval;      /** < units of 1ms. */

    uint8_t volume;   /** < range  0-255. */
};

typedef void (*lea_us_headset_operate_finish_callback)(void);

void lea_unicast_server_headset_initial(const struct lea_us_headset_param *param);


void lea_unicast_server_headset_start(void);
void lea_unicast_server_headset_stop(lea_us_headset_operate_finish_callback callback);

