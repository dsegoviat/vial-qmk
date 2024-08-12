/*
Copyright 2017 Danny Nguyen <danny@keeb.io>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// #define USE_I2C
#define EE_HANDS

// Personal custom layers
#define VIAL_TAP_DANCE_ENTRIES 6
// #define VIAL_COMBO_ENTRIES 6 -> maybe when I have less keys
#define DYNAMIC_KEYMAP_LAYER_COUNT 4
#define DYNAMIC_KEYMAP_MACRO_COUNT 0

// Added by Brian C. Arnold to support Vial.
#define VIAL_KEYBOARD_UID {0xBC, 0x99, 0xF2, 0x61, 0x45, 0x7C, 0xC8, 0xB9}
#define VIAL_UNLOCK_COMBO_ROWS {0,9}
#define VIAL_UNLOCK_COMBO_COLS {0,5}

// QMK advanced settings
#define TAPPING_TERM 260
#define QUICK_TAP_TERM 0
//#define PERMISSIVE_HOLD
//#define HOLD_ON_OTHER_KEY_PRESS
//#define IGNORE_MOD_TAP_INTERRUPTfdfdf

// Lighting
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYERS_RETAIN_VAL
#define RGBLIGHT_LAYERS_OVERRIDE_RGB_OFF

// TODO: uncomment when done
#define SPLIT_LAYER_STATE_ENABLE
// #undef RGB_MATRIX_MAXIMUM_BRIGHTNESS
// #define RGB_MATRIX_MAXIMUM_BRIGHTNESS 50

// RGBLIGHT config
// #define RGBLIGHT_EFFECT_BREATHING       // enable breathing modes
// #undef RGBLIGHT_LIMIT_VAL
// #define RGBLIGHT_LIMIT_VAL 120          // ≈80% of 255 max brightness

#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 120   // similar safety as RGBlight
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR
#define SPLIT_LAYER_STATE_ENABLE          // you already had this; keep it
#define RGB_DISABLE_WHEN_USB_SUSPENDED
