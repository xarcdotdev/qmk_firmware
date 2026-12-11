// Space + home-row NAVR chords: tapped quickly they type the keys, so rolling from a
// space into R, S, N or D no longer swallows both. Held, they are NAVR plus the
// modifier as before. Included by winm_oneshot.h.
//
// The modifier is held back until it is needed: otherwise every fast " r" or " d"
// would also send a bare Alt or Super tap.
static uint16_t nav_recent[3];    // Latest key presses, newest last.
static uint8_t  nav_undecided;    // Number of chord keys; 0 once it is a hold.
static uint8_t  nav_waiting_mods; // Not registered yet.
static uint16_t nav_space_time;

static uint8_t nav_mod(uint16_t keycode) {
    switch (keycode) {
        case ALT_R_HD:
            return MOD_BIT(KC_LALT);
        case CTL_S_HD:
            return MOD_BIT(KC_LCTL);
        case SHT_N_HD:
            return MOD_BIT(KC_LSFT);
        case GUI_D_HD:
            return MOD_BIT(KC_LGUI);
    }
    return 0;
}

static void nav_hold(void) {
    uint8_t held = (matrix_is_on(HRM_ROW, HRM_R_COL) ? MOD_BIT(KC_LALT) : 0) | (matrix_is_on(HRM_ROW, HRM_S_COL) ? MOD_BIT(KC_LCTL) : 0) |
                   (matrix_is_on(HRM_ROW, HRM_N_COL) ? MOD_BIT(KC_LSFT) : 0) | (matrix_is_on(HRM_ROW, HRM_D_COL) ? MOD_BIT(KC_LGUI) : 0);
    navr_combo_mods |= nav_waiting_mods & held; // housekeeping_task_user() releases these.
    register_mods(nav_waiting_mods & held);
    nav_waiting_mods = 0;
    nav_undecided    = 0;
}

// Replaces the NAV_* cases of process_combo_event().
bool nav_combo_event(uint16_t combo_index, bool pressed) {
    if (combo_index < NAV_ALT_L || combo_index > NAV_ALT_GUI) return false;
    if (pressed) {
        const uint16_t *keys = key_combos[combo_index].keys;
        nav_undecided = nav_waiting_mods = 0;
        for (uint16_t keycode; (keycode = pgm_read_word(&keys[nav_undecided])) != COMBO_END; ++nav_undecided) {
            nav_waiting_mods |= nav_mod(keycode);
        }
        navr_combo_active = true;
        layer_on(NAVR);
        // The press of a key outside the chord can be what made it fire.
        if (nav_recent[2] != UC_TL3 && !nav_mod(nav_recent[2])) nav_hold();
    }
    return true;
}

// From pre_process_record_user(): every physical press, before combos see it.
static void nav_press(uint16_t keycode, keyrecord_t *record) {
    if (nav_undecided) nav_hold();
    nav_recent[0] = nav_recent[1];
    nav_recent[1] = nav_recent[2];
    nav_recent[2] = keycode;
    if (keycode == UC_TL3) nav_space_time = record->event.time;
}

// From housekeeping_task_user(), after it has ended a chord whose Space came up.
void nav_tap_task(void) {
    if (!nav_undecided) return;
    if (navr_combo_active) {
        if (timer_elapsed(nav_space_time) >= TAPPING_TERM) nav_hold();
        return;
    }
    for (uint8_t i = 3 - nav_undecided; i < 3; ++i) {
        if (nav_recent[i] == UC_TL3) {
#ifdef CAPS_WORD_ENABLE
            caps_word_off();
#endif
            tap_code(KC_SPC);
        } else {
#ifdef CAPS_WORD_ENABLE
            if (is_caps_word_on()) add_weak_mods(MOD_BIT(KC_LSFT));
#endif
            tap_code16(nav_recent[i]);
            del_weak_mods(MOD_BIT(KC_LSFT));
        }
    }
    nav_undecided = nav_waiting_mods = 0;
}
