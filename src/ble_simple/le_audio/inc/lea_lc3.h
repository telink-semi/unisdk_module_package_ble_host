#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    AUDIO_SRC_CUSTOM,
    AUDIO_SRC_LOOPBACK,
    AUDIO_SRC_MIC,
    AUDIO_SRC_SINE,
    AUDIO_SRC_UDP,
    AUDIO_SRC_MAX,
} lea_audio_src_t;

/**
 * @brief LE Audio stream configuration for LC3 input (encoder) or output (decoder).
 *
 * This structure describes one LC3 audio stream associated with a single CIS/BIS.
 * It contains BLE-negotiated codec parameters used for LC3 encoding/decoding.
 */
struct lea_config {
    uint16_t iso_handle[2];   /**< ISO handle associated with this audio stream. */

    uint8_t  blocks;          /**< Number of LC3 frames per SDU (BN). */
    uint32_t allocation;      /**< Audio location bitmap (e.g., FL, FR, FC). Determines channel count. */
    uint8_t  frame_octets;    /**< LC3 frame size per channel in bytes. */
    uint8_t  frame_duration;  /**< LC3 frame duration enum (0 = 7.5ms, 1 = 10ms). */
    uint8_t  sampling_freq;   /**< LC3 sampling frequency enum as specified in BLE Audio. */
};


/**
 * @brief Audio input callback used by the LE Audio encoder.
 *
 * Applications implementing LE Audio Unicast Client should provide PCM samples
 * for encoding by implementing this callback and registering it via
 * `lea_input_register_iso_data_cb()`.
 *
 * @param channel_index   Index of the audio channel within transport channel - CIS/BIS (0 = first channel).
 *                        Stereo will call this twice per frame: once for FL, once for FR.
 * @param pcm_out         Pointer to output buffer where PCM samples must be written.
 * @param samples         Number of PCM samples that must be generated (per channel).
 *
 * @return true if valid PCM data is provided, false to substitute with silence.
 */
typedef bool (*lea_audio_input_cb_t)(int channel_index, int16_t *pcm_out, int samples);


/* ----------------------------------------------------------------------
 *  LE AUDIO — OUTPUT PATH  (LC3 DECODER)
 * -------------------------------------------------------------------- */

/**
 * @brief Initialize LC3 audio output (decoder) processing.
 *
 * Must be called once when sink receives codec configuration.
 * Allocates decoder state and prepares internal structures.
 *
 * @param conf   Pointer to codec configuration.
 *
 * @return true on success, false on error.
 */
bool lea_output_init(struct lea_config *conf);


/**
 * @brief Deinitialize LC3 audio output path.
 *
 * Releases decoder resources.
 *
 * @return true on success, false on failure.
 */
bool lea_output_deinit(void);


/**
 * @brief Open audio output streaming.
 *
 * Prepares runtime buffers and enables LC3 decoding for incoming ISO packets.
 * Must be called before ISO frames are delivered to the decoder.
 *
 * @return true on success, false on error.
 */
bool lea_output_open(void);


/**
 * @brief Close audio output streaming.
 *
 * Stops decoding and halts audio rendering.
 */
void lea_output_close(void);


/**
 * @brief Process a received ISO SDU containing LC3-encoded audio.
 *
 * Called by ISO data path on the Unicast Server to decode incoming LC3 frames.
 *
 * @param iso_data       Pointer to ISO payload.
 * @param iso_data_len   Length of the ISO payload in bytes.
 */
void lea_output_process_iso_data(const uint8_t *iso_data,
                                 uint16_t iso_data_len);



/* ----------------------------------------------------------------------
 *  LE AUDIO — INPUT PATH  (LC3 ENCODER)
 * -------------------------------------------------------------------- */

/**
 * @brief Initialize LC3 audio input (encoder) processing.
 *
 * Must be called when source receives codec configuration from sink.
 * Allocates LC3 encoder instances and prepares per-channel buffers.
 *
 * @param conf      Pointer to the BLE codec configuration.
 *
 * @return true on success, false otherwise.
 */
bool lea_input_init(struct lea_config *conf);


/**
 * @brief Deinitialize LC3 input (encoder) path.
 *
 * Releases encoder memory and unregister input callback.
 *
 * @return true on success, false otherwise.
 */
bool lea_input_deinit(void);


/**
 * @brief Open the LC3 encoding path.
 *
 * Starts encoder worker threads that periodically request PCM samples from
 * the registered audio callback and generate ISO SDUs for transmission.
 *
 * @return true on success, false if encoder cannot be started.
 */
bool lea_input_open(void);


/**
 * @brief Close the encoding path.
 *
 * Halts worker threads.
 */
void lea_input_close(void);


/**
 * @brief Register the application’s PCM input callback for LC3 encoder.
 *
 * The encoder thread calls this function to obtain PCM samples for each
 * channel and frame. The application must supply valid audio samples.
 *
 * @param audio_input_cb   User-provided callback function that fills PCM buffers.
 */
void lea_input_register_iso_data_cb(lea_audio_input_cb_t audio_input_cb);