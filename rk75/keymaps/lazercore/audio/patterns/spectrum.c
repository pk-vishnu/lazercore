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

#include "patterns.h"
#include "quantum.h"
#include "rgb_matrix.h"
#include "lib/lib8tion/lib8tion.h"

// One bar per key column, bass on the left and highs on the right. The color
// changes from the bottom row to the top.

enum spectrum_params {
    PARAM_FALL,   // How fast the bars drop
    PARAM_MIRROR, // 1 puts the bass in the middle
};

#define ROWS 6
#define MAX_X 224
#define MAX_Y 64

static uint8_t bars[AUDIO_BANDS];

static void update(const audio_frame_t *frame, const audio_config_t *config, uint16_t step_ms) {
    // At least 1 per frame, so that the bars always reach the bottom
    uint32_t fall = (uint32_t)MAX(config->params[PARAM_FALL], 1) * step_ms / 100;

    for (uint8_t i = 0; i < AUDIO_BANDS; i++) {
        bars[i] = MAX(frame->levels[i], qsub8(bars[i], MIN(MAX(fall, 1), UINT8_MAX)));
    }
}

// Height of the bar at x, blended between the two nearest bands
static uint8_t bar_height(uint8_t x, bool mirror) {
    if (mirror) {
        x = (x > MAX_X / 2 ? x - MAX_X / 2 : MAX_X / 2 - x) * 2;
    }
    uint16_t position = (uint16_t)x * (AUDIO_BANDS - 1);
    uint8_t  band     = position / MAX_X;
    if (band >= AUDIO_BANDS - 1) {
        return bars[AUDIO_BANDS - 1];
    }
    uint16_t blend = position % MAX_X;
    return ((uint32_t)bars[band] * (MAX_X - blend) + (uint32_t)bars[band + 1] * blend) / MAX_X;
}

static audio_color_t color(uint8_t led, const audio_frame_t *frame, const audio_config_t *config) {
    led_point_t point = g_led_config.point[led];
    uint8_t     row   = ((MAX_Y - point.y) * (ROWS - 1) + MAX_Y / 2) / MAX_Y; // 0 is the bottom row

    // The bar fills the rows one by one, and the last one partly
    int16_t fill   = (int16_t)bar_height(point.x, config->params[PARAM_MIRROR]) * ROWS - row * UINT8_MAX;
    uint8_t amount = MAX(0, MIN(fill, UINT8_MAX));

    audio_color_t result = {0};
    add_color(&result, row < 2 ? config->bass : row < 4 ? config->mid : config->high, amount);
    return result;
}

const audio_pattern_t spectrum_pattern = {.update = update, .color = color};
