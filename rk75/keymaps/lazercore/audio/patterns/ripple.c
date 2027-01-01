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

// Every beat sends out a ring from the center key. Mids widen the rings and
// highs light up the keys far from the center.

enum ripple_params {
    PARAM_SPEED,    // Distance per second, in steps of 2
    PARAM_LIFETIME, // In steps of 10 ms
    PARAM_WIDTH,
    PARAM_MID_WIDTH, // Extra width at full mids
    PARAM_SPARKLE,
    PARAM_CENTER, // LED index
};

#define MAX_RIPPLES 6
#define NO_CENTER UINT8_MAX

typedef struct {
    uint8_t  strength; // 0 if unused
    uint16_t age_ms;
} ripple_t;

static ripple_t ripples[MAX_RIPPLES];
static uint8_t  distances[RGB_MATRIX_LED_COUNT]; // From the center key
static uint8_t  center = NO_CENTER;

static void set_center(uint8_t led) {
    center = led;
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        int16_t dx   = g_led_config.point[i].x - g_led_config.point[led].x;
        int16_t dy   = g_led_config.point[i].y - g_led_config.point[led].y;
        distances[i] = sqrt16(dx * dx + dy * dy);
    }
}

static void start_ripple(uint8_t strength) {
    // Use a free slot, or replace the oldest ripple
    ripple_t *slot = &ripples[0];
    for (uint8_t i = 0; i < MAX_RIPPLES; i++) {
        if (!ripples[i].strength) {
            slot = &ripples[i];
            break;
        }
        if (ripples[i].age_ms > slot->age_ms) {
            slot = &ripples[i];
        }
    }
    slot->strength = strength;
    slot->age_ms   = 0;
}

static uint16_t lifetime_ms(const audio_config_t *config) {
    return MAX(config->params[PARAM_LIFETIME], 1) * 10;
}

static void update(const audio_frame_t *frame, const audio_config_t *config, uint16_t step_ms) {
    uint8_t new_center = MIN(config->params[PARAM_CENTER], RGB_MATRIX_LED_COUNT - 1);
    if (center != new_center) {
        set_center(new_center);
    }

    for (uint8_t i = 0; i < MAX_RIPPLES; i++) {
        ripples[i].age_ms += step_ms;
        if (ripples[i].age_ms >= lifetime_ms(config)) {
            ripples[i].strength = 0;
            ripples[i].age_ms   = 0;
        }
    }

    if (frame->beat) {
        start_ripple(frame->beat);
    }
}

static uint8_t ring_brightness(uint8_t distance, uint8_t width, const audio_config_t *config) {
    uint16_t lifetime = lifetime_ms(config);
    uint8_t  total    = 0;

    for (uint8_t i = 0; i < MAX_RIPPLES; i++) {
        if (!ripples[i].strength) continue;

        uint32_t radius = (uint32_t)ripples[i].age_ms * config->params[PARAM_SPEED] * 2 / 1000;
        uint32_t offset = radius > distance ? radius - distance : distance - radius;
        if (offset >= width) continue;

        uint8_t energy = (uint32_t)ripples[i].strength * (lifetime - ripples[i].age_ms) / lifetime;
        total          = qadd8(total, energy * (width - offset) / width);
    }
    return total;
}

static audio_color_t color(uint8_t led, const audio_frame_t *frame, const audio_config_t *config) {
    uint8_t mid     = (frame->levels[2] + frame->levels[3]) / 2;
    uint8_t high    = (frame->levels[4] + frame->levels[5]) / 2;
    uint8_t width   = qadd8(MAX(config->params[PARAM_WIDTH], 1), scale8(mid, config->params[PARAM_MID_WIDTH]));
    uint8_t ring    = ring_brightness(distances[led], width, config);
    uint8_t sparkle = scale8(scale8(high, distances[led]), config->params[PARAM_SPARKLE]);

    audio_color_t result = {0};
    add_color(&result, config->bass, ring);
    add_color(&result, config->mid, scale8(ring, mid));
    add_color(&result, config->high, sparkle);
    return result;
}

const audio_pattern_t ripple_pattern = {.update = update, .color = color};
