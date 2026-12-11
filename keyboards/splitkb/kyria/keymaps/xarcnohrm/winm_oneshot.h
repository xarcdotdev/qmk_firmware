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

// Letters already sitting in the combo buffer. If the thumb lands meanwhile, turn on
// WINM and flush them there, so they become one-shots instead of letters. Typing
// pays nothing: no key waits longer than before. This is also needed for a perfectly
// simultaneous press, where the matrix scan reports the left home row before the
// thumb row.
static void claim_buffered_mods(void) {
    layer_on(WINM);  // MO() would be too late; its release still turns it off.
    combo_disable(); // Drops pending combos (D+N = ch) and flushes the keys.
    combo_enable();
}

// E and I are in no combo, so they are typed at once, and the thumb can only find
// them too late. Rather than slow them down, take them back: Backspace, then press
// the same key again on WINM. A letter counts only if it is still held, was pressed
// within COMBO_TERM, and nothing else was typed since.
static struct {
    keypos_t key;
    uint16_t time;
    uint8_t  code; // 0: a press that must not be undone.
} recent[4]; // Newest first.

static void remember_press(uint16_t keycode, keyrecord_t *record) {
    keypos_t key = record->event.key;
    for (uint8_t i = ARRAY_SIZE(recent) - 1; i > 0; --i) {
        recent[i] = recent[i - 1];
    }
    // With a modifier it was a shortcut: there is no letter to delete.
    bool letter = IS_BASIC_KEYCODE(keycode) && !get_mods() && !get_oneshot_mods() && layer_switch_get_layer(key) == BASE && IS_QK_ONE_SHOT_MOD(keymap_key_to_keycode(WINM, key));
    recent[0].key  = key;
    recent[0].time = record->event.time;
    recent[0].code = letter ? keycode : 0;
}

static void claim_mods(uint16_t time) {
    keypos_t typed[ARRAY_SIZE(recent)];
    uint8_t  count = 0;

    if (!get_mods() && !get_oneshot_mods()) { // Ctrl+Backspace deletes a word.
        for (uint8_t i = 0; i < ARRAY_SIZE(recent); ++i) {
            keypos_t key = recent[i].key;
            if (!recent[i].code || TIMER_DIFF_16(time, recent[i].time) > COMBO_TERM || !matrix_is_on(key.row, key.col)) break;
            if (is_key_pressed(recent[i].code)) typed[count++] = key; // Otherwise still buffered.
        }
    }
    // Straight to tap-hold: these are not physical events, so combos must not see them.
    for (uint8_t i = 0; i < count; ++i) {
        action_tapping_process((keyrecord_t){.event = MAKE_KEYEVENT(typed[i].row, typed[i].col, false)});
    }
    for (uint8_t i = 0; i < count; ++i) {
        tap_code(KC_BSPC);
    }
    claim_buffered_mods();
    while (count--) { // Oldest first.
        action_tapping_process((keyrecord_t){.event = MAKE_KEYEVENT(typed[count].row, typed[count].col, true)});
    }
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
        if (keycode == UC_TL2) claim_mods(record->event.time);
        remember_press(keycode, record);
    }
    return true;
}
