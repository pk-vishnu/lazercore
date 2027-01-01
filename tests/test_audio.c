// PC tests for the audio visualizer. Run tests/run.sh from the repository root.
#include "audio_protocol.h"
#include "audio_visualizer.h"
#include "patterns/patterns.h"
#include "quantum.h"
#include "raw_hid.h"
#include "rgb_matrix.h"
#include "via.h"
#include "lib/lib8tion/lib8tion.h"
#include <stdio.h>
#include <string.h>

#define PACKET_SIZE 32
#define COLUMNS 15
#define CENTER_LED 7

static uint32_t now;
static uint8_t  reply[PACKET_SIZE];
static int      replies;
static int      failures;
static uint8_t  leds[RGB_MATRIX_LED_COUNT][3];
led_config_t    g_led_config;

uint32_t timer_read32(void) {
    return now;
}
uint32_t timer_elapsed32(uint32_t last) {
    return now - last;
}
void layer_clear(void) {}
void layer_on(uint8_t layer) {}
void raw_hid_send(uint8_t *data, uint8_t length) {
    memcpy(reply, data, length);
    replies++;
}
void rgb_matrix_set_color(int index, uint8_t red, uint8_t green, uint8_t blue) {
    leds[index][0] = red;
    leds[index][1] = green;
    leds[index][2] = blue;
}

#define CHECK(condition)                                        \
    do {                                                        \
        if (!(condition)) {                                     \
            printf("FAIL line %d: %s\n", __LINE__, #condition); \
            failures++;                                         \
        }                                                       \
    } while (0)

static bool send(uint8_t version, uint8_t type, const uint8_t *payload, uint8_t size) {
    uint8_t packet[PACKET_SIZE] = {AUDIO_PROTOCOL_MAGIC, version, type};
    if (size) memcpy(packet + 3, payload, size);
    return via_command_kb(packet, sizeof(packet));
}

static void send_levels(uint8_t level, uint8_t beat) {
    uint8_t payload[] = {level, level, level, level, level, level, beat};
    CHECK(send(AUDIO_PROTOCOL_VERSION, AUDIO_MSG_FRAME, payload, sizeof(payload)));
}

static void send_config(uint8_t pattern, uint8_t brightness, const uint8_t params[AUDIO_PARAMS]) {
    uint8_t payload[19] = {pattern, brightness, 255, 0, 0, 0, 255, 0, 0, 0, 255};
    memcpy(payload + 11, params, AUDIO_PARAMS);
    CHECK(send(AUDIO_PROTOCOL_VERSION, AUDIO_MSG_CONFIG, payload, sizeof(payload)));
}

static void render_after(uint32_t ms) {
    now += ms;
    audio_visualizer_render();
}

static int lit(void) {
    int count = 0;
    for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        count += leds[i][0] || leds[i][1] || leds[i][2];
    }
    return count;
}

static void test_protocol(void) {
    uint8_t via_packet[PACKET_SIZE] = {0x01};
    CHECK(!via_command_kb(via_packet, sizeof(via_packet))); // VIA's own messages are left alone
    CHECK(!send(1, AUDIO_MSG_HELLO, NULL, 0));              // Old protocol
    CHECK(!send(AUDIO_PROTOCOL_VERSION, 99, NULL, 0));
    CHECK(replies == 0);

    CHECK(send(AUDIO_PROTOCOL_VERSION, AUDIO_MSG_HELLO, NULL, 0));
    CHECK(replies == 1);
    CHECK(reply[2] == AUDIO_MSG_HELLO && reply[3] == 1 && reply[4] == 0 && reply[5] == audio_pattern_count);

    uint8_t params[AUDIO_PARAMS] = {0};
    send_config(audio_pattern_count, 100, params);
    CHECK(reply[2] == AUDIO_MSG_CONFIG && reply[3] == 0); // Unknown pattern
    send_config(0, 100, params);
    CHECK(reply[3] == 1);

    replies = 0;
    send_levels(10, 0);
    CHECK(replies == 0); // Frames are not answered

    uint8_t short_packet[] = {AUDIO_PROTOCOL_MAGIC, AUDIO_PROTOCOL_VERSION, AUDIO_MSG_FRAME, 1, 2, 3};
    CHECK(via_command_kb(short_packet, sizeof(short_packet)));
}

static void test_ripple(void) {
    uint8_t params[AUDIO_PARAMS] = {100, 90, 18, 0, 0, CENTER_LED};
    send_config(0, 255, params);

    send_levels(0, 0);
    render_after(16);
    CHECK(lit() == 0); // No beat, no ring

    send_levels(0, 255);
    send_levels(0, 0); // The beat must survive a second frame before drawing
    render_after(16);
    CHECK(leds[CENTER_LED][0] > 100 && leds[CENTER_LED][0] <= RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    CHECK(leds[0][0] == 0);

    for (int i = 0; i < 30; i++) { // 480 ms at 200 per second: about 96 from the center
        send_levels(0, 0);
        render_after(16);
    }
    CHECK(leds[CENTER_LED][0] == 0);
    CHECK(leds[CENTER_LED - 6][0] > 0);

    for (int i = 0; i < 30; i++) { // Past its 900 ms lifetime
        send_levels(0, 0);
        render_after(16);
    }
    CHECK(lit() == 0);

    memset(params, 0, sizeof(params)); // All zero must not divide by zero
    send_config(0, 255, params);
    send_levels(255, 255);
    render_after(16);
}

static void test_spectrum(void) {
    uint8_t params[AUDIO_PARAMS] = {50, 0};
    send_config(1, 200, params);
    send_levels(255, 0);
    render_after(16);
    CHECK(lit() == RGB_MATRIX_LED_COUNT);

    for (int i = 0; i < 200; i++) {
        send_levels(0, 0);
        render_after(16);
    }
    CHECK(lit() == 0);

    uint8_t bass_only[] = {255, 0, 0, 0, 0, 0, 0};
    send(AUDIO_PROTOCOL_VERSION, AUDIO_MSG_FRAME, bass_only, sizeof(bass_only));
    render_after(16);
    CHECK(leds[0][2] > 0 && leds[COLUMNS - 1][2] == 0); // Left column full, right empty

    params[1] = 1;
    send_config(1, 200, params);
    send(AUDIO_PROTOCOL_VERSION, AUDIO_MSG_FRAME, bass_only, sizeof(bass_only));
    render_after(16);
    CHECK(leds[0][2] == 0 && leds[CENTER_LED][2] > 0); // Mirrored: bass in the middle
}

static void test_signal_loss(void) {
    uint8_t params[AUDIO_PARAMS] = {1, 0};
    send_config(1, 200, params);
    send_levels(255, 0);
    render_after(400);
    CHECK(leds[0][2] == scale8(255, 200));
    render_after(350);
    CHECK(leds[0][2] > 0 && leds[0][2] < 150);
    render_after(300);
    CHECK(lit() == 0);

    memset(leds, 7, sizeof(leds));
    audio_visualizer_toggle();
    render_after(16);
    CHECK(leds[0][0] == 7); // Off: normal lighting is not touched
}

int main(void) {
    for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        g_led_config.point[i].x = (i % COLUMNS) * 224 / (COLUMNS - 1);
        g_led_config.point[i].y = (i / COLUMNS) * 64 / 5;
    }
    test_protocol();
    audio_visualizer_toggle();
    test_ripple();
    test_spectrum();
    test_signal_loss();
    printf(failures ? "%d checks failed\n" : "All audio tests passed\n", failures);
    return failures != 0;
}
