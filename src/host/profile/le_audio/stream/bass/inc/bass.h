/********************************************************************************************************
 * @file    bass.h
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

enum bass_pa_sync_cmd {
    BASS_NOT_SYNC_TO_PA = 0x00,
    BASS_SYNC_TO_PA_PAST_AVA = 0x01,
    BASS_SYNC_TO_PA_PAST_NOT_AVA = 0x02,
};

// struct ad_data_broadcast_id {
//     struct ltv_data header;
//     uint16_t        uuid; // fixed uuid: SERVICE_UUID_BROADCAST_AUDIO_ANNOUNCEMENT
//     uint8_t         broadcast_id[3];
// } __attribute__((packed));
