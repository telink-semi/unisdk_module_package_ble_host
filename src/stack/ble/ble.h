#if defined _WIN32 || defined __CYGWIN__
#include <synchapi.h>
#endif
#include <stdio.h>
#include <string.h>

#include "common/types.h"
#include "common/utility.h"
#include "common/compiler.h"
#include "common/bit.h"

#include "ble_ad_type.h"

#include "vendor/common/user_config.h"

#include "host/inc/host.h"
#include "host/inc/profile.h"

#include "ble_simple/le_audio/inc/lea_lc3.h"
#include "ble_simple/le_audio/inc/lea_us_headset.h"
#include "ble_simple/le_audio/inc/lea_broadcast_sink.h"
#include "ble_simple/le_audio/inc/lea_broadcast_sync.h"
#include "ble_simple/le_audio/inc/lea_broadcast_src.h"

#if defined(CONFIG_TLK_BLE_HOST) && (CONFIG_TLK_BLE_HOST)
#include "tlk_ble_host_sal_internal.h"
#define tlk_printf(str, ...)                     tlk_ble_host_printf(str"\n", ##__VA_ARGS__)
#else
#define tlk_printf(str, ...)                     printf(str"\n", ##__VA_ARGS__)
#endif

#ifdef _WIN32
#include <windows.h>
#define tlk_delay_os(ms)                        Sleep(ms)
#else
#include <unistd.h>
#define tlk_delay_os(ms)                        usleep(ms * 1000)
#endif
