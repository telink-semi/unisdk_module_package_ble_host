#include <stdbool.h>

#define GMAP_FEAT_NONE              (0x00)    //No features

/* GMAP Role */
#define GMAP_ROLE_UGG               0x01      //Unicast Game Gateway (UGG)
#define GMAP_ROLE_UGT               0x02      //Unicast Game Terminal (UGT)
#define GMAP_ROLE_BGS               0x04      //Broadcast Game Sender (BGS)
#define GMAP_ROLE_BGR               0x08      //Broadcast Game Receiver (BGR)

/**
 * UGG features
 */
typedef enum {
    UGG_FEAT_MULTIPLEX_SUPPORT      = 0x01,   //UGG Multiplex feature support
    UGG_FEAT_96K_SRC_SUPPORT        = 0x02,   //UGG 96 kbps Source feature support
    UGG_FEAT_MULTISINK_SUPPORT      = 0x04    //UGG Multisink feature support
} ugg_feat_t;

/**
 * UGT features
 */
typedef enum {
    UGT_FEAT_SOURCE_SUPPORT         = 0x01,   //UGT Source feature support
    UGT_FEAT_80K_SRC_SUPPORT        = 0x02,   //UGT 80 kbps Source feature support
    UGT_FEAT_SINK_SUPPORT           = 0x04,   //UGT Sink feature support
    UGT_FEAT_64K_SINK_SUPPORT       = 0x08,   //UGT 64 kbps Sink feature support
    UGT_FEAT_MULTIPLEX_SUPPORT      = 0x10,   //UGT Multiplex feature support
    UGT_FEAT_MULTISINK_SUPPORT      = 0x20,   //UGT Multisink feature support
    UGT_FEAT_MULTISOURCE_SUPPORT    = 0x40,   //UGT Multisource feature support
} ugt_feat_t;

/**
 * BGS features
 */
typedef enum {
    BGS_FEAT_96K_SUPPORT            = 0x01    //BGS 96 kbps feature support
} bgs_feat_t;

/**
 * BGR features
 */
typedef enum {
    BGR_FEAT_MULTISINK_SUPPORT      = 0x01,   //BGR Multisink feature support
    BGR_FEAT_MULTIPLEX_SUPPORT      = 0x02    //BGR Multiplex feature support
} bgr_feat_t;

typedef struct {
    bool micp_device_supported;
    bool csip_member_supported;

    const struct ble_basss_register_param *basss_param;
    const struct ble_ascss_register_param *ascss_param;
    const struct ble_pacss_register_param *pacss_param;
    const struct ble_csiss_register_param *csiss_params;
    const struct ble_vcss_register_param  *vcss_params;
    const struct ble_micss_register_param *micss_params;
    struct ble_gmass_register_param *gmass_params;
} ble_gmap_server_config_t;

typedef struct {
    bool micp_controller_supported;

    const struct ble_bassc_register_param *bassc_param;
    const struct ble_ascsc_register_param *ascsc_param;
    const struct ble_pacsc_register_param *pacsc_param;
    const struct ble_csisc_register_param *csisc_params;
    const struct ble_vcsc_register_param  *vcsc_params;
    const struct ble_micsc_register_param *micsc_params;
    const struct ble_gmasc_register_param *gmasc_params;
} ble_gmap_client_config_t;

typedef struct ble_gmap_config {
    bool calculate_features;
    uint8_t role;
    uint8_t cis_count;
    uint8_t bis_count;
    const ble_gmap_server_config_t *server;
    const ble_gmap_client_config_t *client;
} ble_gmap_config_t;

/**
 *   @brief Register the Gaming Audio Profile control.
 *
 *   @param[in] param Pointer to the structure containing the initial values for the profile.
 *
 *   @return None.
 */
void ble_lea_register_GMAP_control(const struct ble_gmap_config *params);
