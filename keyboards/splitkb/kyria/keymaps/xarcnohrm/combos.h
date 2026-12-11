#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "keycodes.h"
#include "quantum.h"

// State tracking for NAVR combo layer (defined in keymap.c)
extern bool navr_combo_active;
extern uint8_t navr_combo_mods;

/************************
* COMBOS
***********************/
//Name of combos
enum combo_events  {

    ALT_UP,
    ALT_LEFT,
    ALT_RIGHT,
    ALT_DOWN,
    ALT_F4_COMBO,

    // Hands Down Gold combos
    SEMICOLON_COMBO,
    COLON_COMBO,
    UNDERSCORE_COMBO,
    AE_UMLAUT,
    QU_COMBO,
    GJ_COMBO,

    // H-digraph combos
    TH_COMBO,
    CH_COMBO,
    SH_COMBO,
    GH_COMBO,
    PH_COMBO,
    SCH_COMBO,

    // Leader key combo
    LEADER_COMBO,

    // Specific modifier + key combos (Hands Down Gold)
    GUI_TAB,             // D + Tab = GUI+Tab
    SHT_TAB,             // N + Tab = Shift+Tab
    ALT_TAB,             // R + Tab = Alt+Tab
    CTL_TAB,             // S + Tab = Ctrl+Tab
    // ALT_SPACE,           // R + Space = Alt+Space
    SHT_CTL_TAB,         // S + N + Tab = Shift+Ctrl+Tab

    // // Two-modifier + Space combos
    // GUI_SHT_SPACE,          // D + N + Space = GUI+Shift+Space
    // GUI_CTL_SPACE,          // D + S + Space = GUI+Ctrl+Space
    // GUI_ALT_SPACE,          // D + R + Space = GUI+Alt+Space
    // CTL_SHT_SPACE,          // S + N + Space = Ctrl+Shift+Space
    // CTL_ALT_SPACE,          // S + R + Space = Ctrl+Alt+Space
    // SHT_ALT_SPACE,          // N + R + Space = Shift+Alt+Space

    // // Three-modifier + Space combos
    // GUI_SHT_CTL_SPACE,      // D + N + S + Space = GUI+Shift+Ctrl+Space
    // GUI_SHT_ALT_SPACE,      // D + N + R + Space = GUI+Shift+Alt+Space
    // GUI_CTL_ALT_SPACE,      // D + S + R + Space = GUI+Ctrl+Alt+Space
    // CTL_SHT_ALT_SPACE,      // S + N + R + Space = Ctrl+Shift+Alt+Space

    // Simple cut/copy/paste combos
    COMBO_CUT,         // Z + F = Cut
    COMBO_CUT_SHT,     // Z + F + L = Shift+Cut
    COMBO_COPY,        // F + C = Copy
    COMBO_COPY_SHT,    // F + C + L = Shift+Copy
    COMBO_PASTE,       // L + C = Paste
    COMBO_PASTE_SHT,   // L + C + W = Shift+Paste

    // NAVR layer + held modifier combos (UC_TL3 + left homerow)
    // These activate NAVR layer and register modifier while held
    NAV_ALT_L,         // UC_TL3 + R = NAVR + Alt (held)
    NAV_CTL_L,         // UC_TL3 + S = NAVR + Ctrl (held)
    NAV_SHT_L,         // UC_TL3 + N = NAVR + Shift (held)
    NAV_GUI_L,         // UC_TL3 + D = NAVR + GUI (held)

    // NAVR layer + two-modifier combos
    NAV_CTL_SHT,       // UC_TL3 + S + N = NAVR + Ctrl+Shift (held)
    NAV_CTL_ALT,       // UC_TL3 + S + R = NAVR + Ctrl+Alt (held)
    NAV_CTL_GUI,       // UC_TL3 + S + D = NAVR + Ctrl+GUI (held)
    NAV_SHT_ALT,       // UC_TL3 + N + R = NAVR + Shift+Alt (held)
    NAV_SHT_GUI,       // UC_TL3 + N + D = NAVR + Shift+GUI (held)
    NAV_ALT_GUI,       // UC_TL3 + R + D = NAVR + Alt+GUI (held)

    COMBO_LENGTH

};
int COMBO_LEN = COMBO_LENGTH;

//Combo Activation wenn ich es

// Hands Down Gold combos
const uint16_t PROGMEM semicolon_combo[] = { DE_COMM, DE_DOT, COMBO_END };  // , + . = ;
const uint16_t PROGMEM colon_combo[] = { DE_DOT, DE_DQUO, COMBO_END };      // . + " = :
const uint16_t PROGMEM underscore_combo[] = { DE_DQUO, DE_QUOT, COMBO_END };   // " + ' = _
const uint16_t PROGMEM ae_umlaut_combo[] = { DE_OE, DE_A, COMBO_END };       // A + E = Ä
const uint16_t PROGMEM qu_combo[] = { DE_G, DE_P, COMBO_END };              // G + P = Q

// Combos for efficiency
const uint16_t PROGMEM gj_combo[] = { DE_G, DE_J, COMBO_END };              // G + J = Alt+F4

// H-digraph combos (Hands Down Gold recommended)
const uint16_t PROGMEM th_combo[] = { ALT_R_HD, GUI_D_HD, COMBO_END };      // R + D = TH
const uint16_t PROGMEM ch_combo[] = { GUI_D_HD, SHT_N_HD, COMBO_END };      // D + N = CH
const uint16_t PROGMEM sh_combo[] = { DE_S, DE_N, COMBO_END };              // S + N = SH
const uint16_t PROGMEM gh_combo[] = { DE_G, DE_M, COMBO_END };              // G + M = GH
const uint16_t PROGMEM ph_combo[] = { DE_P, DE_M, COMBO_END };              // P + M = PH
const uint16_t PROGMEM sch_combo[] = { ALT_R_HD, CTL_S_HD, SHT_N_HD, COMBO_END };  // R + S + N = SCH

// Leader key combo
const uint16_t PROGMEM leader_combo[] = { UC_TL3, UC_TR2, COMBO_END };      // Space + Backspace = Leader

// Specific modifier + key combos (Hands Down Gold)
const uint16_t PROGMEM gui_tab_combo[] = { GUI_D_HD, UC_TL4, COMBO_END };
const uint16_t PROGMEM sht_tab_combo[] = { SHT_N_HD, UC_TL4, COMBO_END };
const uint16_t PROGMEM alt_tab_combo[] = { ALT_R_HD, UC_TL4, COMBO_END };
const uint16_t PROGMEM ctl_tab_combo[] = { CTL_S_HD, UC_TL4, COMBO_END };
// const uint16_t PROGMEM alt_space_combo[] = { DE_R, UC_TL3, COMBO_END };

const uint16_t PROGMEM alt_up_combo[] = { ALT_R_HD, KC_UP, COMBO_END };
const uint16_t PROGMEM alt_down_combo[] = { ALT_R_HD, KC_DOWN, COMBO_END };
const uint16_t PROGMEM alt_left_combo[] = { ALT_R_HD, KC_LEFT, COMBO_END };
const uint16_t PROGMEM alt_right_combo[] = { ALT_R_HD, KC_RGHT, COMBO_END };
const uint16_t PROGMEM alt_f4_combo[] = { ALT_H_HD, UC_TR3, KC_F4, COMBO_END };

// Two-modifier + key combos
const uint16_t PROGMEM sht_ctl_tab_combo[] = { CTL_S_HD, SHT_N_HD, UC_TL4, COMBO_END };

// // Two-modifier + Space combos
// const uint16_t PROGMEM gui_sht_space_combo[] = { GUI_D_HD, SHT_N_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM gui_ctl_space_combo[] = { GUI_D_HD, CTL_S_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM gui_alt_space_combo[] = { GUI_D_HD, ALT_R_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM ctl_sht_space_combo[] = { CTL_S_HD, SHT_N_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM ctl_alt_space_combo[] = { CTL_S_HD, ALT_R_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM sht_alt_space_combo[] = { SHT_N_HD, ALT_R_HD, UC_TL3, COMBO_END };

// // Three-modifier + Space combos
// const uint16_t PROGMEM gui_sht_ctl_space_combo[] = { GUI_D_HD, SHT_N_HD, CTL_S_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM gui_sht_alt_space_combo[] = { GUI_D_HD, SHT_N_HD, ALT_R_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM gui_ctl_alt_space_combo[] = { GUI_D_HD, CTL_S_HD, ALT_R_HD, UC_TL3, COMBO_END };
// const uint16_t PROGMEM ctl_sht_alt_space_combo[] = { CTL_S_HD, SHT_N_HD, ALT_R_HD, UC_TL3, COMBO_END };

// Simple cut/copy/paste combos
const uint16_t PROGMEM cut_zf_combo[] = { DE_Z, DE_F, COMBO_END };
const uint16_t PROGMEM cut_sht_zfl_combo[] = { DE_Z, DE_F, DE_L, COMBO_END };
const uint16_t PROGMEM copy_fc_combo[] = { DE_F, DE_C, COMBO_END };
const uint16_t PROGMEM copy_sht_fcl_combo[] = { DE_F, DE_C, DE_L, COMBO_END };
const uint16_t PROGMEM paste_lc_combo[] = { DE_L, DE_C, COMBO_END };
const uint16_t PROGMEM paste_sht_lcw_combo[] = { DE_L, DE_C, DE_W, COMBO_END };

// NAVR layer + held modifier combos (UC_TL3 + left homerow keys)
const uint16_t PROGMEM nav_alt_l_combo[] = { UC_TL3, ALT_R_HD, COMBO_END };
const uint16_t PROGMEM nav_ctl_l_combo[] = { UC_TL3, CTL_S_HD, COMBO_END };
const uint16_t PROGMEM nav_sht_l_combo[] = { UC_TL3, SHT_N_HD, COMBO_END };
const uint16_t PROGMEM nav_gui_l_combo[] = { UC_TL3, GUI_D_HD, COMBO_END };

// NAVR layer + two-modifier combos
const uint16_t PROGMEM nav_ctl_sht_combo[] = { UC_TL3, CTL_S_HD, SHT_N_HD, COMBO_END };
const uint16_t PROGMEM nav_ctl_alt_combo[] = { UC_TL3, CTL_S_HD, ALT_R_HD, COMBO_END };
const uint16_t PROGMEM nav_ctl_gui_combo[] = { UC_TL3, CTL_S_HD, GUI_D_HD, COMBO_END };
const uint16_t PROGMEM nav_sht_alt_combo[] = { UC_TL3, SHT_N_HD, ALT_R_HD, COMBO_END };
const uint16_t PROGMEM nav_sht_gui_combo[] = { UC_TL3, SHT_N_HD, GUI_D_HD, COMBO_END };
const uint16_t PROGMEM nav_alt_gui_combo[] = { UC_TL3, ALT_R_HD, GUI_D_HD, COMBO_END };


//Combo Action
combo_t key_combos[COMBO_LENGTH] = {
    [ALT_UP] = COMBO(alt_up_combo, LALT(KC_UP)),
    [ALT_DOWN] = COMBO(alt_down_combo, LALT(KC_DOWN)),
    [ALT_LEFT] = COMBO(alt_left_combo, LALT(KC_LEFT)),
    [ALT_RIGHT] = COMBO(alt_right_combo, LALT(KC_RGHT)),
    [ALT_F4_COMBO] = COMBO(alt_f4_combo, LALT(KC_F4)),

    // Hands Down Gold combos
    [SEMICOLON_COMBO] = COMBO(semicolon_combo, DE_SCLN),
    [COLON_COMBO] = COMBO(colon_combo, DE_COLN),
    [UNDERSCORE_COMBO] = COMBO(underscore_combo, DE_UNDS),
    [AE_UMLAUT] = COMBO(ae_umlaut_combo, DE_AE),
    [QU_COMBO] = COMBO_ACTION(qu_combo),

    // Combos for efficiency
    [GJ_COMBO] = COMBO_ACTION(gj_combo),

    // H-digraph combos
    [TH_COMBO] = COMBO_ACTION(th_combo),
    [CH_COMBO] = COMBO_ACTION(ch_combo),
    [SH_COMBO] = COMBO_ACTION(sh_combo),
    [GH_COMBO] = COMBO_ACTION(gh_combo),
    [PH_COMBO] = COMBO_ACTION(ph_combo),
    [SCH_COMBO] = COMBO_ACTION(sch_combo),

    // Leader key combo
    [LEADER_COMBO] = COMBO(leader_combo, QK_LEADER),

    // Specific modifier + key combos
    [GUI_TAB] = COMBO_ACTION(gui_tab_combo),
    [SHT_TAB] = COMBO_ACTION(sht_tab_combo),
    [ALT_TAB] = COMBO_ACTION(alt_tab_combo),
    [CTL_TAB] = COMBO_ACTION(ctl_tab_combo),
    // [ALT_SPACE] = COMBO(alt_space_combo, LALT(KC_SPC)),

    // Two-modifier + key combos
    [SHT_CTL_TAB] = COMBO_ACTION(sht_ctl_tab_combo),

    // // Two-modifier + Space combos
    // [GUI_SHT_SPACE] = COMBO(gui_sht_space_combo, LGUI(LSFT(KC_SPC))),
    // [GUI_CTL_SPACE] = COMBO(gui_ctl_space_combo, LGUI(LCTL(KC_SPC))),
    // [GUI_ALT_SPACE] = COMBO(gui_alt_space_combo, LGUI(LALT(KC_SPC))),
    // [CTL_SHT_SPACE] = COMBO(ctl_sht_space_combo, LCTL(LSFT(KC_SPC))),
    // [CTL_ALT_SPACE] = COMBO(ctl_alt_space_combo, LCTL(LALT(KC_SPC))),
    // [SHT_ALT_SPACE] = COMBO(sht_alt_space_combo, LSFT(LALT(KC_SPC))),

    // // Three-modifier + Space combos
    // [GUI_SHT_CTL_SPACE] = COMBO(gui_sht_ctl_space_combo, LGUI(LSFT(LCTL(KC_SPC)))),
    // [GUI_SHT_ALT_SPACE] = COMBO(gui_sht_alt_space_combo, LGUI(LSFT(LALT(KC_SPC)))),
    // [GUI_CTL_ALT_SPACE] = COMBO(gui_ctl_alt_space_combo, LGUI(LCTL(LALT(KC_SPC)))),
    // [CTL_SHT_ALT_SPACE] = COMBO(ctl_sht_alt_space_combo, LCTL(LSFT(LALT(KC_SPC)))),

    // Simple cut/copy/paste combos
    [COMBO_CUT] = COMBO(cut_zf_combo, LCTL(DE_X)),
    [COMBO_CUT_SHT] = COMBO(cut_sht_zfl_combo, LSFT(LCTL(DE_X))),
    [COMBO_COPY] = COMBO(copy_fc_combo, LCTL(DE_C)),
    [COMBO_COPY_SHT] = COMBO(copy_sht_fcl_combo, LSFT(LCTL(DE_C))),
    [COMBO_PASTE] = COMBO(paste_lc_combo, LCTL(DE_V)),
    [COMBO_PASTE_SHT] = COMBO(paste_sht_lcw_combo, LSFT(LCTL(DE_V))),

    // NAVR layer + held modifier combos
    [NAV_ALT_L] = COMBO_ACTION(nav_alt_l_combo),
    [NAV_CTL_L] = COMBO_ACTION(nav_ctl_l_combo),
    [NAV_SHT_L] = COMBO_ACTION(nav_sht_l_combo),
    [NAV_GUI_L] = COMBO_ACTION(nav_gui_l_combo),

    // NAVR layer + two-modifier combos
    [NAV_CTL_SHT] = COMBO_ACTION(nav_ctl_sht_combo),
    [NAV_CTL_ALT] = COMBO_ACTION(nav_ctl_alt_combo),
    [NAV_CTL_GUI] = COMBO_ACTION(nav_ctl_gui_combo),
    [NAV_SHT_ALT] = COMBO_ACTION(nav_sht_alt_combo),
    [NAV_SHT_GUI] = COMBO_ACTION(nav_sht_gui_combo),
    [NAV_ALT_GUI] = COMBO_ACTION(nav_alt_gui_combo),
};


//Combo Processing
#ifdef XARC_WINM_ONESHOT
// nav_tap.h
bool nav_combo_event(uint16_t combo_index, bool pressed);
void nav_tap_task(void);
#endif

void process_combo_event(uint16_t combo_index, bool pressed) {
    action_tapping_process((keyrecord_t){});
#ifdef XARC_WINM_ONESHOT
    if (nav_combo_event(combo_index, pressed)) return;
#endif
    switch(combo_index) {
        case GUI_TAB:
            if (pressed) {
                register_code(KC_LGUI); // Hold GUI
                tap_code(KC_TAB);       // Press TAB once
            } else {
                unregister_code(KC_LGUI); // Release GUI
            }
            break;
        case SHT_TAB:
            if (pressed) {
                register_code(KC_LSFT); // Hold ALT
                tap_code(KC_TAB);       // Press TAB once
            } else {
                unregister_code(KC_LSFT); // Release SHIFT
            }
            break;
        case ALT_TAB:
            if (pressed) {
                register_code(KC_LALT); // Hold ALT
                tap_code(KC_TAB);       // Press TAB once
            } else {
                unregister_code(KC_LALT); // Release ALT
            }
            break;
        case CTL_TAB:
            if (pressed) {
                register_code(KC_LCTL); // Hold CTRL
                tap_code(KC_TAB);       // Press TAB once
            } else {
                unregister_code(KC_LCTL); // Release CTRL
            }
            break;
        case SHT_CTL_TAB:
            if (pressed) {
                register_code(KC_LSFT); // Hold Shift
                register_code(KC_LCTL); // Hold Ctrl
                tap_code(KC_TAB);       // Press TAB once
            } else {
                unregister_code(KC_LSFT); // Release Shift
                unregister_code(KC_LCTL); // Release Ctrl
            }
            break;

        // Hands Down Gold combos
        case QU_COMBO:
            if (pressed) {
                tap_code16(DE_Q);
                tap_code16(DE_U);
            }
            break;

        // Combo for efficency
        case GJ_COMBO:
            if (pressed) {
                tap_code16(LALT(KC_F4));
            }
            break;

        // H-digraph combos
        case TH_COMBO:
            if (pressed) {
                tap_code16(DE_T);
                tap_code16(DE_H);
            }
            break;
        case CH_COMBO:
            if (pressed) {
                tap_code16(DE_C);
                tap_code16(DE_H);
            }
            break;
        case SH_COMBO:
            if (pressed) {
                tap_code16(DE_S);
                tap_code16(DE_H);
            }
            break;
        case GH_COMBO:
            if (pressed) {
                tap_code16(DE_G);
                tap_code16(DE_H);
            }
            break;
        case PH_COMBO:
            if (pressed) {
                tap_code16(DE_P);
                tap_code16(DE_H);
            }
            break;
        case SCH_COMBO:
            if (pressed) {
                tap_code16(DE_S);
                tap_code16(DE_C);
                tap_code16(DE_H);
            }
            break;

        // NAVR layer + held modifier combos
        // These activate NAVR and set mod flags on press
        // Actual mod register/unregister handled in housekeeping_task_user
        case NAV_ALT_L:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LALT);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LALT));
            }
            break;
        case NAV_CTL_L:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LCTL);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LCTL));
            }
            break;
        case NAV_SHT_L:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LSFT);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LSFT));
            }
            break;
        case NAV_GUI_L:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LGUI);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LGUI));
            }
            break;

        // NAVR + two-modifier combos
        case NAV_CTL_SHT:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT));
            }
            break;
        case NAV_CTL_ALT:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT));
            }
            break;
        case NAV_CTL_GUI:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI));
            }
            break;
        case NAV_SHT_ALT:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LALT));
            }
            break;
        case NAV_SHT_GUI:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI));
            }
            break;
        case NAV_ALT_GUI:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI));
            }
            break;

    }
}

bool get_combo_must_tap(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        // NAVR + held modifier combos should trigger on press, not tap
        case NAV_ALT_L:
        case NAV_CTL_L:
        case NAV_SHT_L:
        case NAV_GUI_L:
        case NAV_CTL_SHT:
        case NAV_CTL_ALT:
        case NAV_CTL_GUI:
        case NAV_SHT_ALT:
        case NAV_SHT_GUI:
        case NAV_ALT_GUI:
            return false;
        default:
            return true;
    }
}

uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        // Hands Down Gold combos
        case QU_COMBO:
        case SEMICOLON_COMBO:
        case COLON_COMBO:
        case UNDERSCORE_COMBO:
        case GJ_COMBO:
            return 30;
        case AE_UMLAUT:
            return 20;  // Shorter window to prevent misfires on common A-E sequences

        // H-digraph combos
        case TH_COMBO:
        case CH_COMBO:
        case SH_COMBO:
        case GH_COMBO:
        case PH_COMBO:
            return 20;
        case SCH_COMBO:
            return 30;  // 3 keys

        // Modifier + key combos (single modifier)
        case GUI_TAB:
        case SHT_TAB:
        case ALT_TAB:
        case CTL_TAB:
        // case ALT_SPACE:
            return 50;  // Preserve the single-modifier Tab term from xarcdev.

        // // Two-modifier + Space combos
        // case GUI_SHT_SPACE:
        // case GUI_CTL_SPACE:
        // case GUI_ALT_SPACE:
        // case CTL_SHT_SPACE:
        // case CTL_ALT_SPACE:
        // case SHT_ALT_SPACE:
        //     return 60;  // 3 keys

        // // Three-modifier + Space combos
        // case GUI_SHT_CTL_SPACE:
        // case GUI_SHT_ALT_SPACE:
        // case GUI_CTL_ALT_SPACE:
        // case CTL_SHT_ALT_SPACE:
        //     return 80;  // 4 keys

        // Leader key combo
        case LEADER_COMBO:
            return 50;  // 2 thumb keys - give some room

        // Simple cut/copy/paste combos
        case COMBO_CUT:
        case COMBO_COPY:
        case COMBO_PASTE:
            return 30;  // 2 keys
        case COMBO_CUT_SHT:
        case COMBO_COPY_SHT:
        case COMBO_PASTE_SHT:
            return 50;  // 3 keys

        // NAVR + held modifier combos (thumb + homerow)
        case NAV_ALT_L:
        case NAV_CTL_L:
        case NAV_SHT_L:
        case NAV_GUI_L:
            return 50;  // 2 keys

        // NAVR + two-modifier combos (3 keys)
        case NAV_CTL_SHT:
        case NAV_CTL_ALT:
        case NAV_CTL_GUI:
        case NAV_SHT_ALT:
        case NAV_SHT_GUI:
        case NAV_ALT_GUI:
            return 60;  // 3 keys need slightly more time
    }
    return COMBO_TERM;  // Default 40ms from config.h
}

bool get_combo_must_press_in_order(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        // Hands Down Gold combos
        case QU_COMBO:
        case SEMICOLON_COMBO:
        case COLON_COMBO:
        case UNDERSCORE_COMBO:
        case AE_UMLAUT: // currently ö is tapdance so it will not work probably

        // H-digraph combos
        case TH_COMBO:
        case CH_COMBO:
        case SH_COMBO:
        case GH_COMBO:
        case PH_COMBO:
        case SCH_COMBO:

        // Modifier + key combos (single modifier)
        case GUI_TAB:
        case SHT_TAB:
#ifdef XARC_WINM_ONESHOT
        case ALT_TAB:
#endif
        case CTL_TAB:
        // case ALT_SPACE:
        case ALT_F4_COMBO:
        case SHT_CTL_TAB:

        // // Two-modifier + Space combos
        // case GUI_SHT_SPACE:
        // case GUI_CTL_SPACE:
        // case GUI_ALT_SPACE:
        // case CTL_SHT_SPACE:
        // case CTL_ALT_SPACE:
        // case SHT_ALT_SPACE:

        // // Three-modifier + Space combos
        // case GUI_SHT_CTL_SPACE:
        // case GUI_SHT_ALT_SPACE:
        // case GUI_CTL_ALT_SPACE:
        // case CTL_SHT_ALT_SPACE:

        // Leader key combo
        case LEADER_COMBO:

        // Simple cut/copy/paste combos
        case COMBO_CUT:
        case COMBO_CUT_SHT:
        case COMBO_COPY:
        case COMBO_COPY_SHT:
        case COMBO_PASTE:
        case COMBO_PASTE_SHT:

        // NAVR + held modifier combos (thumb or homerow can come first)
        case NAV_ALT_L:
        case NAV_CTL_L:
        case NAV_SHT_L:
        case NAV_GUI_L:
        case NAV_CTL_SHT:
        case NAV_CTL_ALT:
        case NAV_CTL_GUI:
        case NAV_SHT_ALT:
        case NAV_SHT_GUI:
        case NAV_ALT_GUI:
            return false;
    }
    return true;
}
