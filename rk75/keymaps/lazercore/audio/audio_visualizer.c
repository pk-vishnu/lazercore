/*
 * Copyright 2025 Lazercore
 * Author: P K, Vishnu
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "audio_visualizer.h"
#include "patterns/patterns.h"
#include "quantum.h"
#include "rgb_matrix.h"
#include "lib/lib8tion/lib8tion.h"

#define AUDIO_LAYER 3

// When the PC stops sending, hold the picture briefly and then fade to black
#define SIGNAL_TIMEOUT_MS 500
#define SIGNAL_FADE_MS 500

// Caps the step after a pause so that animations do not jump
#define MAX_STEP_MS 100

static bool           enabled     = false;
static bool           has_signal  = false;
static uint32_t       last_frame  = 0;
static uint32_t       last_render = 0;
static audio_frame_t  frame;
static audio_config_t config = {
    .brightness = 150,
    .bass       = {255, 0, 60},
    .mid        = {120, 0, 255},
    .high       = {0, 200, 255},
    .params     = {100, 90, 18, 60, 120, 55},
};

void audio_visualizer_toggle(void) {
    enabled    = !enabled;
    has_signal = false;
    layer_clear();
    layer_on(enabled ? AUDIO_LAYER : 0);
}

bool audio_visualizer_is_enabled(void) {
    return enabled;
}

void audio_visualizer_set_frame(const audio_frame_t *new_frame) {
    // Frames can arrive faster than they are drawn, so keep a beat until it has been used
    uint8_t beat = MAX(frame.beat, new_frame->beat);

    frame      = *new_frame;
    frame.beat = beat;
    has_signal = true;
    last_frame = timer_read32();
}

bool audio_visualizer_set_config(const audio_config_t *new_config) {
    if (new_config->pattern >= audio_pattern_count) {
        return false;
    }
    config            = *new_config;
    config.brightness = MIN(config.brightness, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    return true;
}

static uint8_t faded_brightness(void) {
    uint32_t silence = timer_elapsed32(last_frame);

    if (silence <= SIGNAL_TIMEOUT_MS) {
        return config.brightness;
    }
    silence -= SIGNAL_TIMEOUT_MS;
    if (silence >= SIGNAL_FADE_MS) {
        return 0;
    }
    return config.brightness * (SIGNAL_FADE_MS - silence) / SIGNAL_FADE_MS;
}

void audio_visualizer_render(void) {
    if (!enabled || !has_signal) {
        return;
    }

    const audio_pattern_t *pattern    = audio_patterns[config.pattern];
    uint8_t                brightness = faded_brightness();
    uint16_t               step_ms    = MIN(timer_elapsed32(last_render), MAX_STEP_MS);

    last_render = timer_read32();
    pattern->update(&frame, &config, step_ms);
    frame.beat = 0;

    for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
        audio_color_t color = pattern->color(led, &frame, &config);
        rgb_matrix_set_color(led, scale8(color.r, brightness), scale8(color.g, brightness), scale8(color.b, brightness));
    }
}
