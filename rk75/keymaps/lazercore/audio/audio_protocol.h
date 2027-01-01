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

// Raw HID messages from lazersync (https://github.com/pk-vishnu/lazersync).
// Every message starts with MAGIC, VERSION and a type. Keep this in step with
// lazersync/protocol.py.
//
//   HELLO   no data                                            replies with STATUS
//   CONFIG  pattern, brightness, 3 RGB colors, 8 parameters    replies with STATUS
//   FRAME   6 band levels, beat                                no reply
//
//   STATUS  the message type it answers, accepted, enabled, number of patterns

#define AUDIO_PROTOCOL_MAGIC 0xA5
#define AUDIO_PROTOCOL_VERSION 2

enum audio_message_type {
    AUDIO_MSG_HELLO  = 1,
    AUDIO_MSG_CONFIG = 2,
    AUDIO_MSG_FRAME  = 3,
};
