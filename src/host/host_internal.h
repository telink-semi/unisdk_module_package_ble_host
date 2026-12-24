/********************************************************************************************************
 * @file    host_internal.h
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

#include "inc/ble_host_sal.h"

#include "inc/ble_host.h"

// include all hci/inc header files.
#include "hci/inc/ble_acl_data.h"
#include "hci/inc/ble_hci_cmd.h"
#include "hci/inc/ble_hci_evt.h"
#include "hci/inc/ble_hci.h"
#include "hci/inc/ble_iso_data.h"

// include all hci/cmd header files.
#include "hci/cmd/inc/hci_cmd_bb.h"
#include "hci/cmd/inc/hci_cmd_info_param.h"
#include "hci/cmd/inc/hci_cmd_link_ctrl.h"
#include "hci/cmd/inc/hci_cmd_link_policy.h"
#include "hci/cmd/inc/hci_cmd_status_param.h"
#include "hci/cmd/inc/hci_cmd_test.h"

// include all hci/le_cmd header files.
#include "hci/le_cmd/inc/hci_cmd_le_adv.h"
#include "hci/le_cmd/inc/hci_cmd_le_bis.h"
#include "hci/le_cmd/inc/hci_cmd_le_cis.h"
#include "hci/le_cmd/inc/hci_cmd_le_ext_adv.h"
#include "hci/le_cmd/inc/hci_cmd_le_ext_init.h"
#include "hci/le_cmd/inc/hci_cmd_le_ext_scan.h"
#include "hci/le_cmd/inc/hci_cmd_le_init.h"
#include "hci/le_cmd/inc/hci_cmd_le_iso.h"
#include "hci/le_cmd/inc/hci_cmd_le_misc.h"
#include "hci/le_cmd/inc/hci_cmd_le_pcl.h"
#include "hci/le_cmd/inc/hci_cmd_le_pa.h"
#include "hci/le_cmd/inc/hci_cmd_le_scan.h"
#include "hci/le_cmd/inc/hci_cmd_le_test.h"

// include all hci/le_event header files.

// include all l2cap header files.
#include "l2cap/inc/ble_l2cap.h"
#include "l2cap/inc/ble_l2cap_internal.h"


// include all l2cap/smp header files.
#include "l2cap/smp/inc/ble_smp.h"

// include all l2cap/att header files.
#include "l2cap/att/inc/ble_att.h"
#include "l2cap/att/inc/ble_att_pdu_format.h"
#include "l2cap/att/inc/uuid16bit.h"