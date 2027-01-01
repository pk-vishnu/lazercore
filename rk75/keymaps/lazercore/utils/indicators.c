#include "indicators.h"
#include "sentence_case.h"
#include "type_alchemy.h"
#include "../audio/audio_visualizer.h"

// LED indices of the keys used as indicators
enum indicator_leds {
    LED_LEFT   = 2,
    LED_DOWN   = 3,
    LED_RIGHT  = 4,
    LED_PGUP   = 6,
    LED_F3     = 18,
    LED_F2     = 19,
    LED_F1     = 20,
    LED_ESC    = 21,
    LED_CAPS   = 50,
    LED_G      = 55,
    LED_UP     = 63,
    LED_RSHIFT = 64,
    LED_SPACE  = 79,
};

// Runs once per frame, when the whole keyboard has been drawn
bool rgb_matrix_indicators_user(void) {
    audio_visualizer_render();
    return false;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    for (uint8_t i = led_min; i < led_max; i++) {
        if (layer == 0) {
            if (i == LED_SPACE) {
                rgb_matrix_set_color(i, 0, 0, 0);
            }

            if (is_sentence_case_on() && i == LED_CAPS) rgb_matrix_set_color(i, 0xFF, 0x00, 0x00);

            if (is_type_alchemy_on() && i == LED_F1) {
                uint8_t unicode_mode = get_unicode_input_mode();
                if (unicode_mode == UNICODE_MODE_WINCOMPOSE)
                    rgb_matrix_set_color(i, 0x00, 0xFF, 0x00);
                else if (unicode_mode == UNICODE_MODE_LINUX)
                    rgb_matrix_set_color(i, 0xFF, 0x00, 0x00);
                else if (unicode_mode == UNICODE_MODE_MACOS)
                    rgb_matrix_set_color(i, 0x00, 0x00, 0xFF);
                else
                    rgb_matrix_set_color(i, 0xFF, 0xFF, 0x00);
            }

            if (autocorrect_is_enabled() && i == LED_F3) rgb_matrix_set_color(i, 0x00, 0xFF, 0x00);
        }

        if (layer == 1) {
            if (i == LED_PGUP)
                rgb_matrix_set_color(i, 0xFF, 0xFF, 0xFF);
            else if (i == LED_DOWN || i == LED_UP)
                rgb_matrix_set_color(i, 0xE4, 0x00, 0xFF);
            else if (i == LED_LEFT || i == LED_RIGHT)
                rgb_matrix_set_color(i, 0xFB, 0x98, 0xFF);
            else if (i == LED_RSHIFT)
                rgb_matrix_set_color(i, 0xFF, 0x00, 0x12);
            else if (i == LED_CAPS || i == LED_F2 || i == LED_F1 || i == LED_F3)
                rgb_matrix_set_color(i, 0xFF, 0x00, 0x00);
        }

        if (layer == 2) {
            if (i == LED_ESC || i == LED_G || i == LED_SPACE) {
                rgb_matrix_set_color(i, 0xFF, 0x00, 0x00);
            }
        }
    }

    return false;
}
