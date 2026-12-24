/********************************************************************************************************
 * @file    tlk_ble_host_sal.c
 *
 * @brief   This is the source file for Telink RISC-V MCU
 *
 * @author  Driver Group
 * @date    2026
 *
 * @par     Copyright (c) 2026, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/

#include "common/include/tlk_utils.h"
#include "common/include/tlk_linked_list.h"
#include "system/debug/log/tlk_log.h"
#include "api/include/tlk_time.h"

#if TLK_IS_ENABLED(CONFIG_TLK_MBEDTLS)
#if defined(__GNUC__) && (__GNUC__ >= 14)
#pragma GCC diagnostic ignored "-Wredundant-decls"
#endif

#include "mbedtls/build_info.h"
#include "psa/crypto.h"
#endif

#if TLK_IS_ENABLED(CONFIG_TLK_FLASHDB)
#include "flashdb.h"
#endif

#include "tlk_ble_controller_hci.h"
#include "tlk_ble_controller_initial.h"
#include "ble.h"
#include "stdlib.h"
#include "tlk_ble_host_sal.h"

#define HCI_CHUNK_SIZE  0x80

#if TLK_IS_ENABLED(CONFIG_TLK_MBEDTLS)
#define PUBLIC_KEY_SIZE  65
#define PRIVATE_KEY_SIZE 32
#define DHKEY_SIZE       32
#endif

#if TLK_IS_ENABLED(CONFIG_TLK_FLASHDB)
#define MAX_PARTITION_NAME 32
#define VERSION_FILE  "version.bin"

struct partition {
    struct tlk_list_node node;
    char *name;
    struct fdb_kvdb kvdb;
};

static struct tlk_linked_list partitions;
#endif

#define SAL_TIMERS_NUM   20

struct sal_timer {
    uint8_t active : 1;
    uint8_t is_running : 1;
    uint32_t timeout_ms;
    uint32_t start_ms;
    ble_host_sal_timer_callback cb;
    void *arg;
};

TLK_LOG_CREATE(ble_host, "BLE_HOST");
static volatile bool ack = false;
static uint8_t log_level = BLE_HOST_LOG_LEVEL_DEBUG;
static struct sal_timer sal_timers[SAL_TIMERS_NUM];
static bool wakeup;

void *ble_host_sal_memory_malloc(uint32_t size, uint16_t type_id __unused)
{
    return malloc(size);
}

void ble_host_sal_memory_free(void *ptr)
{
    free(ptr);
}

static void ble_host_sal_log(tlk_log_level_t level, const char *fmt, va_list arg)
{
    TLK_VLOG(ble_host, level, fmt, arg);
}

void ble_host_sal_log_output(enum ble_host_log_level level, const char *fmt, ...)
{
    tlk_log_level_t tlk_log_level;
    va_list arg;

    if (level > log_level) {
        return;
    }

    switch (level) {
    case BLE_HOST_LOG_LEVEL_ERROR:
        tlk_log_level = TLK_LOG_LEVEL_ERROR;
        break;
    case BLE_HOST_LOG_LEVEL_WARN:
        tlk_log_level = TLK_LOG_LEVEL_WARN;
        break;
    case BLE_HOST_LOG_LEVEL_INFO:
        tlk_log_level = TLK_LOG_LEVEL_INFO;
        break;
    default:
        tlk_log_level = TLK_LOG_LEVEL_DEBUG;
        break;
    }

    va_start(arg, fmt);
    ble_host_sal_log(tlk_log_level, fmt, arg);
    va_end(arg);
}

void tlk_ble_host_printf(const char *fmt, ...)
{
    va_list arg;

    va_start(arg, fmt);
    ble_host_sal_log(TLK_LOG_LEVEL_NONE, fmt, arg);
    va_end(arg);
}

void ble_host_sal_log_set_output_level(enum ble_host_log_level level)
{
    log_level = level;
}

void ble_host_sal_hci_send_packet(const uint8_t *packet, uint16_t length)
{
    uint8_t hci_chunk_buffer[HCI_CHUNK_SIZE];
    uint16_t offset = 0;

    while (offset < length) {
        uint16_t chunk_size = TLK_MIN(length, sizeof(hci_chunk_buffer));

        memcpy(hci_chunk_buffer, &packet[offset], chunk_size);
        offset += chunk_size;

        tlk_ble_controller_hci_handler(hci_chunk_buffer, chunk_size);
    }
}

void ble_host_sal_hci_wait_ack(uint16_t timeout_ms)
{
    uint32_t start = tlk_api_time_millis();

    while (!ack && (tlk_api_time_millis() - start) <= timeout_ms) {
    }

    ack = false;
}

void ble_host_sal_hci_receive_complete(void)
{
    ack = true;
}

int app_ble_controller_hci_send_data(uint32_t h, uint8_t* para, uint32_t n)
{
    uint8_t header[] = {TLK_BLE_LL_HCI_H4_HEADER_EVENT, h & 0xff, n & 0xff};

    ble_host_hci_rx_packet(header, sizeof(header));
    ble_host_hci_rx_packet((const uint8_t *) para, n);

    return 0;
}

int app_ble_controller_acl_send_data(uint16_t conn, uint8_t *p)
{
    struct tlk_ble_hci_acl_data_format *acl_data;
    uint8_t header[sizeof(*acl_data) + 1];

    header[0] = TLK_BLE_LL_HCI_H4_HEADER_ACL_DATA;
    acl_data = (struct tlk_ble_hci_acl_data_format *) &header[1];

    acl_data->conn_handle = conn;
    acl_data->pb_flag = p[0];
    acl_data->bc_flag = 0;
    acl_data->data_total_len = p[1];

    ble_host_hci_rx_packet(header, sizeof(header));
    ble_host_hci_rx_packet(&p[2], p[1]);

    return 0;
}

void ble_host_sal_os_init(void)
{
    tlk_ble_controller_initial();
    tlk_ble_controller_hci_registerEventHandler(app_ble_controller_hci_send_data);
    tlk_ble_controller_hci_registerDataHandler(app_ble_controller_acl_send_data);
}

void ble_host_sal_os_wakeup(void)
{
    wakeup = true;
}

void ble_host_p256_read_local_public_key(void)
{
#if TLK_IS_ENABLED(CONFIG_TLK_MBEDTLS)
    psa_key_attributes_t key_attributes = PSA_KEY_ATTRIBUTES_INIT;
    uint8_t private_key[PRIVATE_KEY_SIZE];
    uint8_t public_key[PUBLIC_KEY_SIZE];
    psa_key_id_t key = PSA_KEY_ID_NULL;
    size_t private_key_size = 0;
    size_t public_key_size = 0;
    psa_status_t psa_status;
    bool status = false;
    
    psa_status = psa_crypto_init();
    if (psa_status != PSA_SUCCESS) {
        TLK_LOG_ERROR(ble_host, "Failed to initialize PSA, status: %" PRId32, psa_status);
        goto done;
    }

    psa_set_key_type(&key_attributes, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
    psa_set_key_bits(&key_attributes, 256);
    psa_set_key_usage_flags(&key_attributes, PSA_KEY_USAGE_EXPORT);
    psa_set_key_algorithm(&key_attributes, PSA_ALG_KEY_AGREEMENT(PSA_ALG_ECDH, PSA_ALG_NONE));

    psa_status = psa_generate_key(&key_attributes, &key);
    if (psa_status != PSA_SUCCESS) {
        TLK_LOG_ERROR(ble_host, "Failed to generate local key: %" PRId32, psa_status);
        goto done;
    }

    psa_status = psa_export_key(key, private_key, sizeof(private_key), &private_key_size);
    if (psa_status != PSA_SUCCESS || private_key_size != sizeof(private_key)) {
        TLK_LOG_ERROR(ble_host, "Local private key export failed, status: %" PRId32 " key size: %zu", psa_status, private_key_size);
        goto done;
    }

    psa_status = psa_export_public_key(key, public_key, sizeof(public_key), &public_key_size);
    if (psa_status != PSA_SUCCESS || public_key_size != sizeof(public_key)) {
        TLK_LOG_ERROR(ble_host, "Local public key export failed, status: %" PRId32 " key size: %zu", psa_status, public_key_size);
        goto done;
    }

    status = true;

done:
    psa_destroy_key(key);
    ble_host_p256_read_local_public_key_complete(status, private_key, &public_key[1]);
#else
    ble_host_p256_read_local_public_key_complete(false, NULL, NULL);
#endif
}

void ble_host_p256_generate_local_dhkey(const uint8_t local_private_key[32], const uint8_t remote_public_key[64])
{
#if TLK_IS_ENABLED(CONFIG_TLK_MBEDTLS)
    psa_key_attributes_t key_attributes = PSA_KEY_ATTRIBUTES_INIT;
    psa_key_id_t local_key = PSA_KEY_ID_NULL;
    uint8_t public_key[PUBLIC_KEY_SIZE];
    uint8_t secret[DHKEY_SIZE];
    size_t secret_size;
    psa_status_t psa_status;
    bool status = false;

    psa_status = psa_crypto_init();
    if (psa_status != PSA_SUCCESS) {
        TLK_LOG_ERROR(ble_host, "Failed to initialize PSA, status: %" PRId32, psa_status);
        goto done;
    }

    psa_set_key_type(&key_attributes, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1));
    psa_set_key_bits(&key_attributes, 256);
    psa_set_key_usage_flags(&key_attributes, PSA_KEY_USAGE_DERIVE);
    psa_set_key_algorithm(&key_attributes, PSA_ALG_KEY_AGREEMENT(PSA_ALG_ECDH, PSA_ALG_NONE));

    psa_status = psa_import_key(&key_attributes, local_private_key, PRIVATE_KEY_SIZE, &local_key);
    if (psa_status != PSA_SUCCESS) {
        TLK_LOG_ERROR(ble_host, "Failed to import local key: %" PRId32, psa_status);
        goto done;
    }

    public_key[0] = 0x04;
    memcpy(&public_key[1], remote_public_key, PUBLIC_KEY_SIZE - 1);

    psa_status = psa_raw_key_agreement(PSA_ALG_ECDH, local_key, public_key, sizeof(public_key), secret, sizeof(secret), &secret_size);
    if (psa_status != PSA_SUCCESS) {
        TLK_LOG_ERROR(ble_host, "Key agreement failed: %" PRId32, psa_status);
        goto done;
    }

    status = true;

done:
    psa_destroy_key(local_key);
    ble_host_p256_generate_local_dhkey_complete(status, status ? secret : NULL);
#else
    (void) local_private_key;
    (void) remote_public_key;

    ble_host_p256_generate_local_dhkey_complete(false, NULL);
#endif
}

#if TLK_IS_ENABLED(CONFIG_TLK_FLASHDB)
static void partition_add(struct partition *partition)
{
    tlk_list_prepend(&partitions, &partition->node);
}

static struct partition *partition_get_by_name(const char *name)
{
    struct partition *partition;

    TLK_LIST_FOR_EACH(&partitions, partition, struct partition, node)
    {
        if (!strcmp(name, partition->name))
        {
            return partition;
        }
    }

    return NULL;
}

static struct partition *partition_get_by_kvdb(struct fdb_kvdb *kvdb)
{
    struct partition *partition;

    TLK_LIST_FOR_EACH(&partitions, partition, struct partition, node)
    {
        if (kvdb == &partition->kvdb)
        {
            return partition;
        }
    }

    return NULL;
}

static struct partition *partition_pop(const char *name)
{
    struct partition *partition;
    struct partition *prev_partition = NULL;

    TLK_LIST_FOR_EACH(&partitions, partition, struct partition, node)
    {
        if (!strcmp(name, partition->name))
        {
            if (prev_partition) {
                prev_partition->node.next = partition->node.next;
            } else {
                partitions.head = partition->node.next;
            }

            return partition;
        }

        prev_partition = partition;
    }

    return NULL;
}

static struct partition *partition_new(const char *partition_name)
{
    struct partition *partition;
    size_t partition_name_len;

    partition_name_len = strlen(partition_name);

    partition = malloc(sizeof(*partition));
    if (!partition)
    {
        return NULL;
    }

    memset(partition, 0, sizeof(*partition));
    partition->name = malloc(partition_name_len + 1);
    if (!partition->name)
    {
        free(partition);
        return NULL;
    }

    memcpy(partition->name, partition_name, partition_name_len);
    partition->name[partition_name_len] = 0;

    return partition;
}

static void partition_free(struct partition *partition)
{
    if (partition->name)
    {
        free(partition->name);
        partition->name = NULL;
    }

    free(partition);
}

int ble_host_sal_nvs_init(const char *partition_name, uint32_t version)
{
    struct fdb_blob blob;
    fdb_err_t result;
    uint32_t version_stored;
    struct partition *partition;

    partition = partition_get_by_name(partition_name);
    if (!partition)
    {
        partition = partition_new(partition_name);
        if (!partition)
        {
            return BLE_HOST_SAL_NVS_RESULT_NOT_SUPPORT;
        }

        result = fdb_kvdb_init(&partition->kvdb, "env", partition_name, NULL, NULL);
        if (result != FDB_NO_ERR)
        {
            TLK_LOG_ERROR(ble_host, "Failed to initialize flashdb partition:%d", result);

            partition_free(partition);

            return BLE_HOST_SAL_NVS_RESULT_PARTITION_NOT_EXIST;
        }

        partition_add(partition);
    }

    /* Read version and compare */
    fdb_kv_get_blob(&partition->kvdb, VERSION_FILE, fdb_blob_make(&blob, &version_stored, sizeof(version_stored)));
    if (blob.saved.len == sizeof(version_stored))
    {
        if (version_stored != version) {
            TLK_LOG_ERROR(ble_host, "NVS: version does not match");

            ble_host_sal_nvs_erase(partition_name);

            return BLE_HOST_SAL_NVS_RESULT_VERSION_NOT_MATCH;
        }
    }
    else
    {
        fdb_kv_set_blob(&partition->kvdb, VERSION_FILE, fdb_blob_make(&blob, &version, sizeof(version)));
    }

    return BLE_HOST_SAL_NVS_RESULT_OK;
}

int ble_host_sal_nvs_erase(const char *partition_name)
{
    struct partition *partition = partition_pop(partition_name);

    if (partition)
    {
        struct fdb_kv_iterator iterator;
        fdb_kv_t cur_kv;

        fdb_kv_iterator_init(&partition->kvdb, &iterator);

        while (fdb_kv_iterate(&partition->kvdb, &iterator)) {
            cur_kv = &(iterator.curr_kv);

            fdb_kv_del(&partition->kvdb, cur_kv->name);
        }

        partition_free(partition);
    }

    return BLE_HOST_SAL_NVS_RESULT_OK;
}

int ble_host_sal_nvs_open(const char *partition_name, ble_host_sal_nvs_handle_t *handle)
{
    struct partition *partition = partition_get_by_name(partition_name);
    if (!partition)
    {
        return BLE_HOST_SAL_NVS_RESULT_PARTITION_NOT_EXIST;
    }

    *handle = &partition->kvdb;
    return BLE_HOST_SAL_NVS_RESULT_OK;
}

int ble_host_sal_nvs_close(ble_host_sal_nvs_handle_t handle)
{
    return handle ? BLE_HOST_SAL_NVS_RESULT_OK : BLE_HOST_SAL_NVS_RESULT_INVALID_HANDLE;
}

int ble_host_sal_nvs_commit(ble_host_sal_nvs_handle_t handle)
{
    return handle ? BLE_HOST_SAL_NVS_RESULT_OK : BLE_HOST_SAL_NVS_RESULT_INVALID_HANDLE;
}

int ble_host_sal_nvs_erase_key(ble_host_sal_nvs_handle_t handle, const char *key)
{
    struct fdb_kvdb *kvdb = (struct fdb_kvdb *) handle;

    if (!partition_get_by_kvdb(kvdb))
    {
        return BLE_HOST_SAL_NVS_RESULT_INVALID_HANDLE;
    }

    return fdb_kv_del(kvdb, key) == FDB_NO_ERR ? BLE_HOST_SAL_NVS_RESULT_OK : BLE_HOST_SAL_NVS_RESULT_KEY_NOT_EXIST;
}

static int ble_host_sal_nvs_write(ble_host_sal_nvs_handle_t handle, const char *key, const uint8_t *value, size_t length)
{
    struct fdb_kvdb *kvdb = (struct fdb_kvdb *) handle;
    struct fdb_blob blob;

    if (!partition_get_by_kvdb(kvdb))
    {
        return BLE_HOST_SAL_NVS_RESULT_INVALID_HANDLE;
    }

    return fdb_kv_set_blob(kvdb, key, fdb_blob_make(&blob, value, length)) == FDB_NO_ERR ? BLE_HOST_SAL_NVS_RESULT_OK : BLE_HOST_SAL_NVS_RESULT_KEY_NOT_EXIST;
}

int ble_host_sal_nvs_write_uint32(ble_host_sal_nvs_handle_t handle, const char *key, uint32_t value)
{
    return ble_host_sal_nvs_write(handle, key, (uint8_t *) &value, sizeof(value));
}

int ble_host_sal_nvs_write_blob(ble_host_sal_nvs_handle_t handle, const char *key, const void *value, uint16_t length)
{
    return ble_host_sal_nvs_write(handle, key, value, length);
}

static int ble_host_sal_read(ble_host_sal_nvs_handle_t handle, const char *key, uint8_t *out, size_t *length)
{
    struct fdb_kvdb *kvdb = (struct fdb_kvdb *) handle;
    struct fdb_kv kv_obj;
    struct fdb_blob blob;

    if (!partition_get_by_kvdb(kvdb))
    {
        return BLE_HOST_SAL_NVS_RESULT_INVALID_HANDLE;
    }

    if (!fdb_kv_get_obj(kvdb, key, &kv_obj))
    {
        return BLE_HOST_SAL_NVS_RESULT_KEY_NOT_EXIST;
    }

    if (length && *length)
    {
        /* Read exact number of bytes */
        fdb_blob_make(&blob, out, *length);
    }
    else
    {
        /* Read all stored data */
        fdb_blob_make(&blob, out, kv_obj.value_len);
    }

    fdb_kv_get_blob(kvdb, key, &blob);

    if (length)
    {
        *length = blob.saved.len;
    }

    return BLE_HOST_SAL_NVS_RESULT_OK;
}

int ble_host_sal_nvs_read_uint32(ble_host_sal_nvs_handle_t handle, const char *key, uint32_t *value)
{
    size_t length = sizeof(value);
    int status = ble_host_sal_read(handle, key, (uint8_t *) value, &length);

    if (status == BLE_HOST_SAL_NVS_RESULT_OK && length == sizeof(value))
    {
        return BLE_HOST_SAL_NVS_RESULT_OK;
    }

    return status;
}

int ble_host_sal_nvs_read_blob(ble_host_sal_nvs_handle_t handle, const char *key, void *value, uint16_t *length)
{
    size_t out_read = 0;
    fdb_err_t result;

    result = ble_host_sal_read(handle, key, (uint8_t *) value, &out_read);
    if (length)
    {
        *length = out_read;
    }

    return result;
}
#endif

void ble_host_sal_timer_init(void)
{
    memset(sal_timers, 0, sizeof(sal_timers));
}

bool ble_host_sal_timer_create(ble_host_sal_timer_callback cb, void *arg, uint32_t timeout_ms, ble_host_sal_timer_handle_t *timer_hdl)
{
    struct sal_timer *timer = NULL;

    for (size_t i = 0; i < (sizeof(sal_timers) / sizeof(sal_timers[0])); i++) {
        if (!sal_timers[i].active) {
            timer = &sal_timers[i];
            break;
        }
    }

    if (!timer) {
        return false;
    }

    timer->active = 1;
    timer->is_running = 0;
    timer->cb = cb;
    timer->arg = arg;
    timer->timeout_ms = timeout_ms;

    *timer_hdl = timer;

    return true;
}

bool ble_host_sal_timer_update_timeout(ble_host_sal_timer_handle_t timer_hdl, uint32_t timeout_ms)
{
    struct sal_timer *timer = (struct sal_timer *) timer_hdl;

    if (!timer) {
        return false;
    }

    if (timer->is_running) {
        return false;
    }

    timer->timeout_ms = timeout_ms;
    return true;
}

bool ble_host_sal_timer_start(ble_host_sal_timer_handle_t timer_hdl)
{
    struct sal_timer *timer = (struct sal_timer *) timer_hdl;

    if (!timer) {
        return false;
    }

    if (timer->is_running) {
        return false;
    }

    timer->start_ms = tlk_api_time_millis();
    timer->is_running = 1;

    return true;
}

bool ble_host_sal_timer_stop(ble_host_sal_timer_handle_t timer_hdl)
{
    struct sal_timer *timer = (struct sal_timer *) timer_hdl;

    if (!timer) {
        return false;
    }

    if (!timer->is_running) {
        return false;
    }

    timer->is_running = 0;
    return true;
}

bool ble_host_sal_timer_delete(ble_host_sal_timer_handle_t timer_hdl)
{
    struct sal_timer *timer = (struct sal_timer *) timer_hdl;

    if (!timer) {
        return false;
    }

    timer->active = 0;

    return true;
}

static void sal_timer_loop(void)
{
    struct sal_timer *timer;
    uint32_t now = tlk_api_time_millis();

    for (size_t i = 0; i < (sizeof(sal_timers) / sizeof(sal_timers[0])); i++) {
        timer = &sal_timers[i];

        if (timer->active && timer->is_running) {
            if (now - timer->start_ms > timer->timeout_ms) {
                timer->is_running = 0;
                if (timer->cb) {
                    timer->cb(timer, timer->arg);
                }
            }
        }
    }
}

static uint32_t sal_timer_next_expiration_time(void)
{
    struct sal_timer *timer;
    uint32_t now = tlk_api_time_millis();
    uint32_t next_expiration = 0xffffffff;

    for (size_t i = 0; i < (sizeof(sal_timers) / sizeof(sal_timers[0])); i++) {
        timer = &sal_timers[i];

        if (timer->active && timer->is_running) {
            uint32_t passed = now - timer->start_ms;
            if (passed >= timer->timeout_ms) {
                next_expiration = 0;
                break;
            } else {
                next_expiration = TLK_MIN(next_expiration, timer->timeout_ms - passed);
            }
        }
    }

    return next_expiration;
}

uint32_t tlk_ble_host_next_loop(void)
{
    uint32_t next_loop = wakeup ? 0 : 0xffffffff;
    uint32_t next_timeout = sal_timer_next_expiration_time();

    return TLK_MIN(next_loop, next_timeout);
}

void tlk_ble_host_loop(void)
{
    if (wakeup) {
        wakeup = false;

        ble_host_sal_get_task()();
    }

    if (sal_timer_next_expiration_time() == 0) {
        sal_timer_loop();
    }
}