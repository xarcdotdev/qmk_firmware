// WINM one-shots: neither press order, release order nor a late thumb may matter.
// Included by keymap.c when XARC_WINM_ONESHOT is set.
#include "nav_tap.h"

// With plain PERMISSIVE_HOLD, D down, N down, N up, D up makes D a *held* Super,
// which is dropped on release instead of arming. Overlapping one-shots are taps;
// holding past the tapping term still holds.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    // Not `keycode`: a key pressed before the thumb was cached from BASE.
    keypos_t key = record->event.key;
    return !IS_QK_ONE_SHOT_MOD(keymap_key_to_keycode(layer_switch_get_layer(key), key));
}

// Left home-row letters already sit in the combo buffer for a few ms. If the thumb
// lands meanwhile, turn on WINM and flush them there, so they become one-shots
// instead of letters. Typing pays nothing: no key waits longer than before. This is
// also needed for a perfectly simultaneous press, where the matrix scan reports the
// home row before the thumb row.
static void claim_buffered_mods(void) {
    layer_on(WINM);  // MO() would be too late; its release still turns it off.
    combo_disable(); // Drops pending combos (D+N = ch) and flushes the keys.
    combo_enable();
}

#ifdef XARC_SHIFT_TAP
// Outer-left Shift: a real Shift the moment it is pressed, plus a one-shot when
// tapped alone; tapping again cancels. Not OSM(): digraph combos bypass tap-hold, so
// a still-undecided OSM would miss "th" and shift the letter after it instead.
static bool     shift_alone;
static uint16_t shift_time;

// BASE is the only layer whose KC_LSFT is the outer key.
static bool is_outer_shift(uint16_t keycode, keyrecord_t *record) {
    return keycode == KC_LSFT && read_source_layers_cache(record->event.key) == BASE;
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed && shift_alone && is_outer_shift(keycode, record)) {
        shift_alone = false;
        if (TIMER_DIFF_16(record->event.time, shift_time) < TAPPING_TERM) {
            set_oneshot_mods(get_oneshot_mods() ^ MOD_BIT(KC_LSFT));
        }
    }
}
#endif

// Runs before combos and tap-hold, so it sees every key even if it is buffered.
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        nav_press(keycode, record);
#ifdef XARC_SHIFT_TAP
        shift_alone = is_outer_shift(keycode, record);
        shift_time  = record->event.time;
#endif
        if (keycode == UC_TL2) claim_buffered_mods();
    }
    return true;
}
