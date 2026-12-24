
/********************* LE Audio sal interface ****************/

typedef void* ble_host_sal_udp_t;

typedef enum {
    BLE_HOST_SAL_UDP_DIR_RX = 1,
    BLE_HOST_SAL_UDP_DIR_TX = 2,
} ble_host_sal_udp_dir_t;

typedef struct {
    ble_host_sal_udp_dir_t dir;

    // RX
    uint16_t listen_port;

    // TX
    const char *dst_ip;
    uint16_t dst_port;

    uint32_t recv_timeout_ms;
} ble_host_sal_udp_cfg_t;

/**
 *   @brief Open a UDP endpoint
 *
 *   Creates and initializes a UDP endpoint according to the provided
 *   configuration. The endpoint can operate in receive (RX) or transmit
 *   (TX) direction.
 *
 *   @param h    Pointer to UDP endpoint handle
 *   @param cfg  UDP endpoint configuration
 *
 *   @return true  UDP endpoint opened successfully
 *   @return false Failed to open UDP endpoint
 */
bool ble_host_sal_udp_open(ble_host_sal_udp_t *h, const ble_host_sal_udp_cfg_t *cfg);

/**
 *   @brief Close a UDP endpoint
 *
 *   Closes a previously opened UDP endpoint and releases all associated
 *   platform-specific resources.
 *
 *   @param h  UDP endpoint handle
 */
void ble_host_sal_udp_close(ble_host_sal_udp_t *h);

/**
 *   @brief Send a UDP datagram
 *
 *   Sends a single UDP datagram using the specified UDP endpoint.
 *
 *   @param h     UDP endpoint handle
 *   @param data  Pointer to data buffer to be sent
 *   @param len   Length of data buffer in bytes
 *
 *   @return true  Datagram sent successfully
 *   @return false Failed to send datagram
 */
bool ble_host_sal_udp_send(ble_host_sal_udp_t h, const void *data, uint16_t len);

/**
 *   @brief Receive a UDP datagram
 *
 *   Receives a single UDP datagram from the specified UDP endpoint.
 *
 *   @param h        UDP endpoint handle
 *   @param buf      Pointer to buffer for received data
 *   @param max_len  Maximum number of bytes to store in buffer
 *
 *   @return >0  Number of bytes received
 *   @return 0   No data received (timeout)
 *   @return <0  Receive error
 */
int ble_host_sal_udp_recv(ble_host_sal_udp_t h, void *buf, uint16_t max_len);

/********************* Timing sal interface ****************/

/**
 *   @brief Get current host time in microseconds
 *
 *   Returns a monotonically increasing timestamp in microseconds,
 *   used for timing and synchronization.
 *
 *   @return Current time in microseconds
 */
uint64_t ble_host_sal_time_us(void);

/**
 *   @brief Sleep for a given number of microseconds
 *
 *   Suspends execution of the calling thread for at least
 *   the specified number of microseconds.
 *
 *   @param us Sleep duration in microseconds
 */
void ble_host_sal_sleep_us(uint32_t us);

/********************* Thread sal interface ****************/
typedef void *ble_host_sal_thread_t;

/**
 *   @brief Start a new host thread
 *
 *   Creates and starts a new thread executing the given function.
 *
 *   @param t   Pointer to thread handle
 *   @param fn  Thread entry function
 *   @param arg Argument passed to the thread function
 *
 *   @return true  Thread started successfully
 *   @return false Failed to start thread
 */
bool ble_host_sal_thread_start(ble_host_sal_thread_t *t, void *(*fn)(void*), void *arg);

/**
 *   @brief Wait for a thread to finish
 *
 *   Blocks the calling thread until the specified thread terminates.
 *
 *   @param t Thread handle
 */
void ble_host_sal_thread_join(ble_host_sal_thread_t t);
