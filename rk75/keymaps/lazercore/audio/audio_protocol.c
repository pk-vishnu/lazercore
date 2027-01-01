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

#include "audio_protocol.h"
#include "audio_visualizer.h"
#include "patterns/patterns.h"
#include "raw_hid.h"
#include "via.h"
#include <string.h>

#define HEADER_SIZE 3
#define STATUS_SIZE 6

_Static_assert(sizeof(audio_frame_t) == 7, "audio_frame_t must match the FRAME message");
_Static_assert(sizeof(audio_config_t) == 19, "audio_config_t must match the CONFIG message");

static void send_status(uint8_t *data, uint8_t length, bool accepted) {
    // data still holds the magic, version and type of the message being answered
    memset(data + HEADER_SIZE, 0, length - HEADER_SIZE);
    data[3] = accepted;
    data[4] = audio_visualizer_is_enabled();
    data[5] = audio_pattern_count;
    raw_hid_send(data, length);
}

// Called by VIA before it handles a message. Returns true if the message was ours.
bool via_command_kb(uint8_t *data, uint8_t length) {
    if (length < STATUS_SIZE || data[0] != AUDIO_PROTOCOL_MAGIC || data[1] != AUDIO_PROTOCOL_VERSION) {
        return false;
    }

    const uint8_t *payload      = data + HEADER_SIZE;
    uint8_t        payload_size = length - HEADER_SIZE;

    switch (data[2]) {
        case AUDIO_MSG_HELLO:
            send_status(data, length, true);
            return true;

        case AUDIO_MSG_CONFIG: {
            audio_config_t config;
            bool           accepted = false;
            if (payload_size >= sizeof(config)) {
                memcpy(&config, payload, sizeof(config));
                accepted = audio_visualizer_set_config(&config);
            }
            send_status(data, length, accepted);
            return true;
        }

        case AUDIO_MSG_FRAME: {
            audio_frame_t frame;
            if (payload_size >= sizeof(frame)) {
                memcpy(&frame, payload, sizeof(frame));
                audio_visualizer_set_frame(&frame);
            }
            return true;
        }
    }
    return false;
}
