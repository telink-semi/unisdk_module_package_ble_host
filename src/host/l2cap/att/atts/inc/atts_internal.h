/********************************************************************************************************
 * @file    atts_internal.h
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
 * @brief       Find an attribute with the specified UUID within a handle range.
 * @param[in]   connHandle     - the connection handle.
 * @param[in]   startHandle    - the start handle of the search range.
 * @param[in]   endHandle      - the end handle of the search range.
 * @param[in]   uuidLen        - the length of the UUID (2 or 16 bytes).
 * @param[in]   pUuid          - pointer to the UUID to search for.
 * @param[out]  pAttr          - pointer to store the found attribute.
 * @param[out]  pAttrGroup     - pointer to store the attribute group.
 * @return      the handle of the found attribute, or ATTR_HANDLE_NONE if not found.
 */
uint16_t ble_atts_find_uuid_in_range(uint16_t connHandle, uint16_t startHandle, uint16_t endHandle,
    uint8_t uuidLen, const uint8_t *pUuid, const struct atts_attribute **pAttr, struct atts_group **pAttrGroup);

/**
 * @brief       Check if the requested permissions are allowed for the attribute.
 * @param[in]   connHandle     - the connection handle.
 * @param[in]   permit         - the requested permissions (ATT_PERMISSIONS_READ or ATT_PERMISSIONS_WRITE).
 * @param[in]   handle         - the attribute handle.
 * @param[in]   permissions    - the attribute permissions.
 * @return      ATT_SUCCESS if allowed, otherwise an error code.
 */
uint8_t ble_atts_check_permissions(uint16_t connHandle, uint8_t permit, uint8_t handle, uint8_t permissions);

/**
 * @brief       Find the end handle of a service group starting from the specified handle.
 * @param[in]   connHandle     - the connection handle.
 * @param[in]   startHandle    - the start handle of the service.
 * @return      the end handle of the service group, or ATTR_HANDLE_END_MAX if not found.
 */
uint16_t ble_atts_find_service_group_end_handle(uint16_t connHandle, uint16_t startHandle);

/**
 * @brief       Get the attribute within a handle range.
 * @param[in]   connHandle     - the connection handle.
 * @param[in]   startHandle    - the start handle of the range.
 * @param[in]   endHandle      - the end handle of the range.
 * @param[out]  pAttr          - pointer to store the found attribute.
 * @return      the handle of the found attribute, or ATTR_HANDLE_NONE if not found.
 */
uint16_t ble_atts_get_attribute_range_of_handle(uint16_t connHandle, uint16_t startHandle, uint16_t endHandle,
    const struct atts_attribute **pAttr);

/**
 * @brief       Get the service group and attribute by handle.
 * @param[in]   connHandle     - the connection handle.
 * @param[in]   handle          - the attribute handle.
 * @param[out]  pAttrGroup      - pointer to store the attribute group.
 * @return      pointer to the attribute, or NULL if not found.
 */
const struct atts_attribute *ble_atts_get_service_group_by_handle(uint16_t connHandle, uint16_t handle,
    struct atts_group **pAttrGroup);

/**
 * @brief       ATT prepare write structure.
 */
struct ble_host_att_prepare_write {
    uint16_t buffer_max_len;  /**< Maximum buffer length. */
    uint16_t offset;           /**< Current offset in the buffer. */

    struct {
        uint8_t opcode;        /**< ATT opcode. */
        uint16_t attr_handle;  /**< Attribute handle. */
        uint8_t buffer[0];     /**< Buffer for prepare write data. */
    }__attribute__((packed));
};

/** ATT Execute Write Request Flags */
#define ATT_EXECUTE_WRITE_CANCEL 0x00  /**< Cancel all prepared writes. */
#define ATT_EXECUTE_WRITE_ALL    0x01  /**< Execute all prepared writes. */

/**
 * @brief       Allocate memory for prepare write operation.
 * @param[in]   conn_handle    - the connection handle.
 * @param[in]   attr_handle    - the attribute handle.
 * @return      pointer to the prepare write structure, or NULL if allocation failed.
 */
struct ble_host_att_prepare_write *ble_host_att_malloc_prepare_write(uint16_t conn_handle, uint16_t attr_handle);

/**
 * @brief       Get the prepare write structure for a connection.
 * @param[in]   conn_handle    - the connection handle.
 * @return      pointer to the prepare write structure, or NULL if not found.
 */
struct ble_host_att_prepare_write *ble_host_att_get_prepare_write(uint16_t conn_handle);

/**
 * @brief       Free the prepare write structure for a connection.
 * @param[in]   conn_handle    - the connection handle.
 * @return      none.
 */
void ble_host_att_free_prepare_write(uint16_t conn_handle);
