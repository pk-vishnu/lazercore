#pragma once

#include <stdint.h>

#define RGB_MATRIX_LED_COUNT 80
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 200

typedef struct {
    uint8_t x, y;
} led_point_t;

typedef struct {
    led_point_t point[RGB_MATRIX_LED_COUNT];
} led_config_t;

extern led_config_t g_led_config;

void rgb_matrix_set_color(int index, uint8_t red, uint8_t green, uint8_t blue);
