// Thumb-first WINM one-shots: stacking must not depend on press or release order.
// Included by keymap.c when XARC_WINM_ONESHOT is set.

// With plain PERMISSIVE_HOLD, D down, N down, N up, D up makes D a *held* Super,
// which is dropped on release instead of arming. Overlapping one-shots are taps;
// holding past the tapping term still holds.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return !IS_QK_ONE_SHOT_MOD(keycode);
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

// Runs before combos and tap-hold, so it sees every other key even if it is buffered.
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        shift_alone = is_outer_shift(keycode, record);
        shift_time  = record->event.time;
    }
    return true;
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
