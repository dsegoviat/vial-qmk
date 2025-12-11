#include QMK_KEYBOARD_H

// ───────────────────────────────── Layer enums ────────────────────────────────

#define _QWERTY 0
#define _LOWER 1
#define _RAISE 2
#define _ADJUST 3
// #define _LAYER5 4
// #define _LAYER6 5

enum custom_keycodes {
    QWERTY = SAFE_RANGE,
    LOWER,
    RAISE,
    ADJUST,
    // LAYER5,
    // LAYER6,
};

// ───────────────────────────────── Keymaps ────────────────────────────────────

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_QWERTY] = LAYOUT(KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_BSPC, KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_DEL, KC_LCTL, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT, KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_HOME, KC_END, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT, KC_LGUI, LOWER, KC_ENT, KC_SPC, RAISE, KC_RALT),

    [_LOWER] = LAYOUT(KC_TILD, KC_EXLM, KC_AT, KC_HASH, KC_DLR, KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_BSPC, QK_BOOT, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, _______, KC_DEL, _______, KC_LEFT, KC_RGHT, KC_UP, KC_LBRC, KC_RBRC, KC_P4, KC_P5, KC_P6, KC_PLUS, KC_PIPE, BL_STEP, _______, _______, _______, KC_DOWN, KC_LCBR, KC_LPRN, KC_RPRN, KC_RCBR, KC_P1, KC_P2, KC_P3, KC_MINS, _______, _______, _______, KC_DEL, KC_DEL, _______, KC_P0),

    [_RAISE] = LAYOUT(KC_F12, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, RGB_TOG, KC_EXLM, KC_AT, KC_HASH, KC_DLR, KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______, RGB_MOD, KC_MPRV, KC_MNXT, KC_VOLU, KC_PGUP, KC_UNDS, KC_EQL, KC_HOME, RGB_HUI, RGB_SAI, RGB_VAI, KC_BSLS, KC_MUTE, KC_MSTP, KC_MPLY, KC_VOLD, KC_PGDN, KC_MINS, KC_LPRN, _______, KC_PLUS, KC_END, RGB_HUD, RGB_SAD, RGB_VAD, _______, _______, _______, _______, _______, _______, _______),

    [_ADJUST] = LAYOUT(_______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______),

    // Extra layers (commented out)
    // [_LAYER5] = LAYOUT( ... )
    // [_LAYER6] = LAYOUT( ... )
};

// ─────────────────────────────── Key processing ──────────────────────────────

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case QWERTY:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_QWERTY);
            }
            return false;

        case LOWER:
            if (record->event.pressed) {
                layer_on(_LOWER);
                update_tri_layer(_LOWER, _RAISE, _ADJUST);
            } else {
                layer_off(_LOWER);
                update_tri_layer(_LOWER, _RAISE, _ADJUST);
            }
            return false;

        case RAISE:
            if (record->event.pressed) {
                layer_on(_RAISE);
                update_tri_layer(_LOWER, _RAISE, _ADJUST);
            } else {
                layer_off(_RAISE);
                update_tri_layer(_LOWER, _RAISE, _ADJUST);
            }
            return false;

        case ADJUST:
            if (record->event.pressed) {
                layer_on(_ADJUST);
            } else {
                layer_off(_ADJUST);
            }
            return false;
    }
    return true;
}

// ─────────────────────────────── Encoders ────────────────────────────────────

bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) {
        if (clockwise) {
            tap_code(KC_VOLU);
        } else {
            tap_code(KC_VOLD);
        }
    } else if (index == 1) {
        if (clockwise) {
            tap_code(KC_PGDN);
        } else {
            tap_code(KC_PGUP);
        }
    }
    return false;
}

// ─────────────────────────────── RGBLIGHT layers ─────────────────────────────

#ifdef RGB_MATRIX_ENABLE

// ───────────────────────────── LED indices ─────────────────────────────

#    define LED_1 1
#    define LED_2 2
#    define LED_3 3
#    define LED_4 4
#    define LED_5 5

#    define LED_Q 10
#    define LED_W 9
#    define LED_E 8
#    define LED_T 6
#    define LED_R 7

#    define LED_TAB 11
#    define LED_A 13
#    define LED_S 14
#    define LED_D 15
#    define LED_F 16
#    define LED_G 17
#    define LED_B 18
#    define LED_V 19

#    define LED_CTRL 23
#    define LED_ALT 24
#    define LED_HOME 25
#    define LED_SPACE_LEFT 26

#    define LED_I 42
#    define LED_J 50
#    define LED_K 49
#    define LED_L 48


// Groups to make life easier
static const uint8_t KEYS_F[]         = {LED_1, LED_2, LED_3, LED_4};
static const uint8_t KEYS_WASD[]      = {LED_W, LED_A, LED_S, LED_D};
static const uint8_t KEYS_IJKL[]      = {LED_I, LED_J, LED_K, LED_L};
static const uint8_t KEYS_QWER[]      = {LED_Q, LED_W, LED_E, LED_R};
static const uint8_t KEYS_MODIFIERS[] = {LED_CTRL, LED_ALT, LED_HOME, LED_SPACE_LEFT, LED_TAB};

// ─────────────────────── RGB helper functions ──────────────────────────

// Take an HSV struct, clamp V to RGB_MATRIX_MAXIMUM_BRIGHTNESS, convert to RGB
static RGB rgb_from_hsv(HSV hsv_color) {
    hsv_color.v = RGB_MATRIX_MAXIMUM_BRIGHTNESS;
    return hsv_to_rgb(hsv_color);
}

// Convenience macro: pass HSV_* macros directly
#    define RGB_FROM_HSV(hsv_macro) rgb_from_hsv((HSV){hsv_macro})

// Set a single LED to a given RGB color
static void set_rgb_color(uint8_t led, RGB color) {
    rgb_matrix_set_color(led, color.r, color.g, color.b);
}

// Set multiple LEDs (array) to the same RGB color
static void set_keys_color(const uint8_t *keys, uint8_t count, RGB color) {
    for (uint8_t i = 0; i < count; i++) {
        set_rgb_color(keys[i], color);
    }
}

// Fill the whole board with one color
static void fill_all(RGB color) {
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        set_rgb_color(i, color);
    }
}

#define LEFT 0
#define RIGHT 1

// Fill half board with one color
static void fill_half(uint8_t half, RGB color) {
    uint8_t first_key, last_key;
    if (half == LEFT) {
        first_key = 0;
        last_key = 27;
    } else if (half == RIGHT) {
        first_key = 34;
        last_key = 61;
    } else {
        return;
    }

    for (uint8_t i = first_key; i <= last_key; i++) {
        set_rgb_color(i, color);
    }
}

#ifndef RGB_MATRIX_MAXIMUM_BRIGHTNESS
#    define RGB_MATRIX_MAXIMUM_BRIGHTNESS 255
#endif

// Convert 0–100% → 0–255
static uint8_t pct_to_255(uint8_t pct) {
    if (pct > 100) pct = 100;
    return (uint16_t)pct * 255 / 100;
}

// Convert 0–100% → 0–RGB_MATRIX_MAXIMUM_BRIGHTNESS
static uint8_t pct_to_brightness(uint8_t pct) {
    if (pct > 100) pct = 100;
    return (uint16_t)pct * RGB_MATRIX_MAXIMUM_BRIGHTNESS / 100;
}

// Convert hue in degrees (0–360) to QMK hue (0–255)
static uint8_t deg_to_qmk_h(uint16_t deg) {
    deg %= 360;
    return (uint32_t)deg * 255 / 360;
}

// ───────────────────── Color constructors ─────────────────────

// HSV version: H in degrees, S & V in percent (0–100)
static RGB rgb_from_hsv_deg(uint16_t h_deg, uint8_t s_pct, uint8_t v_pct) {
    HSV hsv = {
        .h = deg_to_qmk_h(h_deg),
        .s = pct_to_255(s_pct),
        .v = pct_to_brightness(v_pct),  // scaled with RGB_MATRIX_MAXIMUM_BRIGHTNESS
    };
    return hsv_to_rgb(hsv);
}

// RGB version: R, G, B in percent (0–100)
// Each channel is capped by RGB_MATRIX_MAXIMUM_BRIGHTNESS.
static RGB rgb_from_rgb_pct(uint8_t r_pct, uint8_t g_pct, uint8_t b_pct) {
    RGB rgb = {
        .r = pct_to_brightness(r_pct),
        .g = pct_to_brightness(g_pct),
        .b = pct_to_brightness(b_pct),
    };
    return rgb;
}

// ───────────────────── rgb_matrix_indicators_user ──────────────────────

bool rgb_matrix_indicators_user(void) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    // ---------- Base color per layer (background) ----------

    RGB base_rgb;

    switch (layer) {
        case _QWERTY: // Layer 0: plain white
            base_rgb = rgb_from_hsv((HSV){0, 0, RGB_MATRIX_MAXIMUM_BRIGHTNESS});
            break;

        case _LOWER: // Layer 1: cyan board
        case _RAISE: // Layer 2: same as layer 1
            base_rgb = RGB_FROM_HSV(HSV_CYAN);
            break;

        case _ADJUST: // Layer 3: everything off by default
            base_rgb = (RGB){0, 0, 0};
            break;

        default:
            base_rgb = rgb_from_hsv((HSV){0, 0, RGB_MATRIX_MAXIMUM_BRIGHTNESS});
            break;
    }

    // Paint whole board with base color
    fill_all(base_rgb);

    // ---------- Layer-specific highlights ----------

    // Layer 1 & 2: cyan board + WASD / IJKL purple
    if (layer == _LOWER || layer == _RAISE) {
        RGB rgb_purple = RGB_FROM_HSV(HSV_PURPLE);

        set_keys_color(KEYS_WASD, sizeof(KEYS_WASD), rgb_purple);
        set_keys_color(KEYS_IJKL, sizeof(KEYS_IJKL), rgb_purple);
    }

    // Layer 3: all off except QWER / F / D / G / V
    // QWER = blue, F = yellow, D = orange, G/T = green, V = red
    if (layer == _ADJUST) {
        RGB rgb_yellow = RGB_FROM_HSV(HSV_YELLOW);
        RGB rgb_red    = RGB_FROM_HSV(HSV_RED);
        RGB rgb_blue   = RGB_FROM_HSV(HSV_BLUE);
        RGB rgb_green  = RGB_FROM_HSV(HSV_GREEN);
        RGB rgb_orange = rgb_from_hsv((HSV){30, 255, 255});
        RGB rgb_cyan = rgb_from_rgb_pct(0, 153, 102);
        RGB rgb_soft_white = rgb_from_rgb_pct(60, 60, 60);
        RGB rbg_purple = rgb_from_hsv_deg(277, 100, 100);

        // Paint right side in white
        fill_half(RIGHT, rgb_soft_white);

        // 1234 in blue
        set_keys_color(KEYS_F, sizeof(KEYS_F), rgb_cyan);

        // QWER in blue
        set_keys_color(KEYS_QWER, sizeof(KEYS_QWER), rbg_purple);

        // Modifiers in blue
        set_keys_color(KEYS_MODIFIERS, sizeof(KEYS_MODIFIERS), rgb_soft_white);

        // S,B = blue
        set_rgb_color(LED_S, rgb_blue);
        set_rgb_color(LED_B, rgb_blue);

        // F = yellow
        set_rgb_color(LED_F, rgb_yellow);

        // D = orange
        set_rgb_color(LED_D, rgb_orange);

        // G, T = green
        set_rgb_color(LED_G, rgb_green);
        set_rgb_color(LED_T, rgb_green);

        // V = red
        set_rgb_color(LED_V, rgb_red);
    }

    return false; // don't block other hooks
}

#endif // RGB_MATRIX_ENABLE
