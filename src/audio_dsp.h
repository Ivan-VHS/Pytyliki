#ifndef PYTYLIKI_AUDIO_DSP_H
#define PYTYLIKI_AUDIO_DSP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PYTYLIKI_AUDIO_DSP_ABI_VERSION 1u
#define PYTYLIKI_AUDIO_DSP_MIN_SAMPLE_RATE 8000u
#define PYTYLIKI_AUDIO_DSP_MAX_SAMPLE_RATE 192000u
#define PYTYLIKI_AUDIO_DSP_MAX_CHANNELS 2u
#define PYTYLIKI_AUDIO_DSP_MAX_FRAMES 20000000u

enum {
    PYTYLIKI_AUDIO_DSP_OK = 0,
    PYTYLIKI_AUDIO_DSP_INVALID_ARGUMENT = -1
};

typedef struct {
    const float *samples;
    uint64_t frames;
    uint32_t sample_rate;
    uint32_t channels;
} pytyliki_audio_buffer_view_v1;

typedef struct {
    uint64_t frames;
    uint64_t over_full_scale_samples;
    uint32_t sample_rate;
    uint32_t channels;
    double peak;
    double rms;
    double crest_db;
    double left_rms;
    double right_rms;
    double left_dc_offset;
    double right_dc_offset;
    double mid_rms;
    double side_rms;
    double stereo_correlation;
    double low_band_rms;
    double mid_band_rms;
    double high_band_rms;
    int32_t stereo_correlation_valid;
} pytyliki_audio_analysis_v1;

/*
 * Read-only, allocation-free analysis of an interleaved mono/stereo float view.
 * The caller owns the samples and must provide at least frames * channels floats.
 * Frames are limited to 20,000,000 and sample rates to 8,000..192,000 Hz.
 *
 * Band RMS values use first-order analysis splits at 160 Hz and 5 kHz
 * (the upper split is capped below Nyquist). They are descriptive estimates,
 * not phase-linear crossover outputs or a mastering loudness meter.
 *
 * Returns OK on success or INVALID_ARGUMENT for malformed/non-finite input.
 * The output structure is replaced only after the full analysis succeeds.
 */
int32_t pytyliki_audio_analyze_v1(
    const pytyliki_audio_buffer_view_v1 *audio,
    pytyliki_audio_analysis_v1 *analysis
);

#ifdef __cplusplus
}
#endif

#endif
