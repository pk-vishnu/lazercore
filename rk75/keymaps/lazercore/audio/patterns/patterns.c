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

// The position in this list is the pattern number used by lazersync
const audio_pattern_t *const audio_patterns[] = {
    &ripple_pattern,
    &spectrum_pattern,
};

const uint8_t audio_pattern_count = ARRAY_SIZE(audio_patterns);

void add_color(audio_color_t *base, audio_color_t color, uint8_t amount) {
    base->r = qadd8(base->r, scale8(color.r, amount));
    base->g = qadd8(base->g, scale8(color.g, amount));
    base->b = qadd8(base->b, scale8(color.b, amount));
}
