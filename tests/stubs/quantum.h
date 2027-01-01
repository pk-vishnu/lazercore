// Just enough of QMK to run the audio code on a PC
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ARRAY_SIZE(array) (sizeof(array) / sizeof((array)[0]))

uint32_t timer_read32(void);
uint32_t timer_elapsed32(uint32_t last);
void     layer_clear(void);
void     layer_on(uint8_t layer);
