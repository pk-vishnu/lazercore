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

#pragma once

#include <stdbool.h>
#include <stdint.h>

#define AUDIO_BANDS 6
#define AUDIO_PARAMS 8

typedef struct {
    uint8_t r, g, b;
} audio_color_t;

// What the PC hears right now
typedef struct {
    uint8_t levels[AUDIO_BANDS]; // Low to high frequencies
    uint8_t beat;                // Strength of a new beat, 0 if there is none
} audio_frame_t;

// How it should look, set from the PC
typedef struct {
    uint8_t       pattern;
    uint8_t       brightness;
    audio_color_t bass;
    audio_color_t mid;
    audio_color_t high;
    uint8_t       params[AUDIO_PARAMS]; // Each pattern gives these its own meaning
} audio_config_t;

void audio_visualizer_toggle(void);
bool audio_visualizer_is_enabled(void);

void audio_visualizer_set_frame(const audio_frame_t *frame);
bool audio_visualizer_set_config(const audio_config_t *config); // False if the pattern does not exist
void audio_visualizer_render(void);
