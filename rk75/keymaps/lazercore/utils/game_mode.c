#include "game_mode.h"
#include "quantum.h"

static uint8_t previous_rgb_matrix_mode;

bool game_mode_enabled = false;

void enable_game_mode(void) {
    // Leave the dimmed layer and save first, then switch effect without saving it
    layer_clear();
    layer_on(0);
    eeconfig_force_flush_rgb_matrix();
    game_mode_enabled        = true;
    previous_rgb_matrix_mode = rgb_matrix_get_mode();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_game_mode_effect);
}

void disable_game_mode(void) {
    game_mode_enabled = false;
    layer_clear();
    layer_on(0);
    rgb_matrix_mode(previous_rgb_matrix_mode);
}
