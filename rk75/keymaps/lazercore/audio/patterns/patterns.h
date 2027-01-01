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

#include "../audio_visualizer.h"

// To add a pattern:
//   1. Write patterns/<name>.c with an update and a color function.
//   2. Declare it below, add it to the list in patterns.c and to SRC in rules.mk.
//   3. Add its name and sliders to lazersync/settings.py, in the same position.
typedef struct {
    // Called once per drawn frame, to move the animation on by step_ms
    void (*update)(const audio_frame_t *frame, const audio_config_t *config, uint16_t step_ms);
    // Called once per key. Brightness is applied afterwards.
    audio_color_t (*color)(uint8_t led, const audio_frame_t *frame, const audio_config_t *config);
} audio_pattern_t;

extern const audio_pattern_t ripple_pattern;
extern const audio_pattern_t spectrum_pattern;

extern const audio_pattern_t *const audio_patterns[];
extern const uint8_t                audio_pattern_count;

// Adds color to base, dimmed by amount (255 is full)
void add_color(audio_color_t *base, audio_color_t color, uint8_t amount);
