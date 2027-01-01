#pragma once

#include <math.h>
#include <stdint.h>

static inline uint8_t scale8(uint8_t value, uint8_t scale) {
    return (value * (1 + scale)) >> 8;
}

static inline uint8_t qadd8(uint8_t a, uint8_t b) {
    return a + b > 255 ? 255 : a + b;
}

static inline uint8_t qsub8(uint8_t a, uint8_t b) {
    return a > b ? a - b : 0;
}

static inline uint8_t sqrt16(uint16_t value) {
    return sqrt(value);
}
