// The Kyria's xarcnohrm keymap on the Aurora Sofle v2. Layers, combos and behavior all
// come from the Kyria files; this one only adds what the Sofle has extra.
#include QMK_KEYBOARD_H

// Left-half matrix positions of Space and R, S, N, D, which the Space + R/S/N/D
// chords read directly.
#define UC_TL3_ROW 4
#define UC_TL3_COL 2
#define HRM_ROW 2
#define HRM_R_COL 4
#define HRM_S_COL 3
#define HRM_N_COL 2
#define HRM_D_COL 1

// Takes a Kyria layer. The number row and encoder press are the same on every layer;
// the Kyria's four inner keys (i0-i3), unused there, do not exist here.
// Columns run from the inner to the outer edge on both halves.
#undef LAYOUT
// clang-format off
#define LAYOUT( \
    l00, l01, l02, l03, l04, l05,                  r00, r01, r02, r03, r04, r05, \
    l10, l11, l12, l13, l14, l15,                  r10, r11, r12, r13, r14, r15, \
    l20, l21, l22, l23, l24, l25, i0, i1,  i2, i3, r20, r21, r22, r23, r24, r25, \
                   t0, t1, t2, t3, t4,          t5, t6, t7, t8, t9) { \
    { KC_5,    KC_4, KC_3, KC_2, KC_1, KC_ESC }, \
    { l05,     l04,  l03,  l02,  l01,  l00    }, \
    { l15,     l14,  l13,  l12,  l11,  l10    }, \
    { l25,     l24,  l23,  l22,  l21,  l20    }, \
    { KC_MUTE, t4,   t3,   t2,   t1,   t0     }, \
    \
    { KC_6,    KC_7, KC_8, KC_9, KC_0, KC_DEL }, \
    { r00,     r01,  r02,  r03,  r04,  r05    }, \
    { r10,     r11,  r12,  r13,  r14,  r15    }, \
    { r20,     r21,  r22,  r23,  r24,  r25    }, \
    { KC_MUTE, t5,   t6,   t7,   t8,   t9     }, \
}
// clang-format on

#include "../../../../kyria/keymaps/xarcnohrm/keymap.c"

#ifdef ENCODER_MAP_ENABLE
// {left, right}. Layers left out fall through to BASE.
#    define BOTH(ccw, cw) {ENCODER_CCW_CW(ccw, cw), ENCODER_CCW_CW(ccw, cw)}
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0 ... WINM] = BOTH(KC_TRNS, KC_TRNS),
    [BASE]       = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGUP, KC_PGDN)},
    [NAVR]       = BOTH(KC_PGUP, KC_PGDN),
    // LEDs, on the three layers of the right thumb.
    [FUNL]       = BOTH(RM_VALD, RM_VALU), // Brightness; all the way down is off.
    [NSL]        = BOTH(RM_PREV, RM_NEXT), // Effect.
    [SYMBOL]     = BOTH(RM_HUED, RM_HUEU), // Color.
};
#endif
