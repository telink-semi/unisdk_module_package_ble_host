/********************************************************************************************************
 * @file    pacss_internal.h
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
/***** PACS Server defines *****/

struct ble_pacs_server {
    uint16_t sink_pac_handle;  /** < Sink PAC handle */
    uint16_t sink_audio_locations_handle;  /** < Sink audio locations handle */
    uint16_t source_pac_handle;  /** < Source PAC handle */
    uint16_t source_audio_locations_handle;  /** < Source audio locations handle */
    uint16_t available_audio_contexts_handle;  /** < Available audio contexts handle */
    uint16_t supp_audio_contexts_handle;  /** < Supported audio contexts handle */

    uint16_t source_pac_len;  /** < Length of source PAC data */
    uint16_t sink_pac_len;  /** < Length of sink PAC data */

    const uint8_t *sink_pac;  /** < Pointer to sink PAC data */
    uint32_t sink_audio_locations;  /** < Sink audio locations */

    const uint8_t *source_pac;  /** < Pointer to source PAC data */
    uint32_t source_audio_locations;  /** < Source audio locations */
    struct lea_pacs_audio_contexts ava_audio_ctx;  /** < Available audio contexts structure */
    struct lea_pacs_audio_contexts supp_audio_ctx;  /** < Supported audio contexts structure */
};

struct ble_pacs_server_control {
    struct ble_prf_server_process prf_process;
    struct ble_pacs_server pacs_server;
};

#define BLE_PACS_SERVER_INIT_HANDLE(characteristic)     BLE_PRF_SERVER_INIT_HANDLE(pacs, PACS, characteristic)
#define BLE_PACS_SERVER_FIND_CHAR(characteristic, uuid) BLE_PRF_SERVER_FIND_CHAR(pacs, characteristic, uuid)


