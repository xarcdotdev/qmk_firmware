# Thumb Layer + Modifier Combo System

This document explains how to implement instant thumb-layer + modifier activation using combos, where modifiers can be released independently while staying in the layer.

## Problem

With standard `LT(layer, keycode)` thumb keys, pressing the layer key + a modifier key simultaneously often results in the base layer key being sent instead of activating the layer + modifier. This is because the layer-tap timing hasn't resolved yet.

## Solution Overview

Use combos to detect simultaneous thumb + modifier keypresses, then:
1. Activate the layer immediately
2. Register the modifier(s)
3. Track state via `housekeeping_task_user` to detect key releases
4. Unregister modifiers individually as their keys are released
5. Deactivate the layer when the thumb key is released

## Implementation Steps

### 1. Define Matrix Positions (keymap.c)

Find the matrix row/column for your thumb key and modifier keys from your keyboard's `info.json`:

```c
// State tracking for layer combo activation
// Check your keyboard's info.json for correct matrix positions
#define UC_TL3_ROW 3
#define UC_TL3_COL 1

// Homerow modifier key matrix positions (row 1 for Kyria)
#define HRM_ROW 1
#define HRM_R_COL 6  // ALT position
#define HRM_S_COL 5  // CTL position
#define HRM_N_COL 4  // SHT position
#define HRM_D_COL 3  // GUI position

bool navr_combo_active = false;
uint8_t navr_combo_mods = 0;  // Bitmask tracking registered mods
```

### 2. Add Extern Declarations (combos.h)

```c
extern bool navr_combo_active;
extern uint8_t navr_combo_mods;
```

### 3. Define Combo Enums (combos.h)

```c
enum combo_events {
    // ... existing combos ...

    // Single modifier combos
    NAV_ALT_L,
    NAV_CTL_L,
    NAV_SHT_L,
    NAV_GUI_L,

    // Two-modifier combos
    NAV_CTL_SHT,
    NAV_CTL_ALT,
    // ... etc

    COMBO_LENGTH
};
```

### 4. Define Combo Key Sequences (combos.h)

```c
// Single modifiers
const uint16_t PROGMEM nav_alt_l_combo[] = { UC_TL3, DE_R, COMBO_END };
const uint16_t PROGMEM nav_ctl_l_combo[] = { UC_TL3, DE_S, COMBO_END };
const uint16_t PROGMEM nav_sht_l_combo[] = { UC_TL3, DE_N, COMBO_END };
const uint16_t PROGMEM nav_gui_l_combo[] = { UC_TL3, DE_D, COMBO_END };

// Two modifiers
const uint16_t PROGMEM nav_ctl_sht_combo[] = { UC_TL3, DE_S, DE_N, COMBO_END };
const uint16_t PROGMEM nav_ctl_alt_combo[] = { UC_TL3, DE_S, DE_R, COMBO_END };
```

### 5. Register Combos with COMBO_ACTION (combos.h)

```c
combo_t key_combos[] = {
    [NAV_ALT_L] = COMBO_ACTION(nav_alt_l_combo),
    [NAV_CTL_L] = COMBO_ACTION(nav_ctl_l_combo),
    // ... etc
};
```

### 6. Handle Combo Events (combos.h)

```c
void process_combo_event(uint16_t combo_index, bool pressed) {
    switch(combo_index) {
        case NAV_CTL_L:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LCTL);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LCTL));
            }
            // NOTE: No else branch - release handled by housekeeping
            break;

        case NAV_CTL_SHT:
            if (pressed) {
                navr_combo_active = true;
                navr_combo_mods |= MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT);
                layer_on(NAVR);
                register_mods(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LSFT));
            }
            break;
        // ... etc
    }
}
```

### 7. Configure Combo Behavior (combos.h)

These combos must trigger on press (not tap) and allow any key order:

```c
bool get_combo_must_tap(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case NAV_ALT_L:
        case NAV_CTL_L:
        case NAV_SHT_L:
        case NAV_GUI_L:
        case NAV_CTL_SHT:
        case NAV_CTL_ALT:
            return false;  // Trigger on press, not tap
        default:
            return true;
    }
}

bool get_combo_must_press_in_order(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case NAV_ALT_L:
        case NAV_CTL_L:
        // ... etc
            return false;  // Order doesn't matter
    }
    return true;
}

uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case NAV_ALT_L:
        case NAV_CTL_L:
        case NAV_SHT_L:
        case NAV_GUI_L:
            return 50;  // 2 keys
        case NAV_CTL_SHT:
        case NAV_CTL_ALT:
            return 60;  // 3 keys need more time
    }
    return COMBO_TERM;
}
```

### 8. Housekeeping Task for Key Release Detection (keymap.c)

This is the key part - it monitors the physical matrix state to detect when keys are released:

```c
void housekeeping_task_user(void) {
    if (navr_combo_active) {
        // Check if thumb key is still held
        if (!matrix_is_on(UC_TL3_ROW, UC_TL3_COL)) {
            // Thumb released - clean up everything
            unregister_mods(navr_combo_mods);
            navr_combo_mods = 0;
            layer_off(NAVR);
            navr_combo_active = false;
        } else {
            // Thumb still held - check each modifier key individually

            if ((navr_combo_mods & MOD_BIT(KC_LALT)) && !matrix_is_on(HRM_ROW, HRM_R_COL)) {
                unregister_mods(MOD_BIT(KC_LALT));
                navr_combo_mods &= ~MOD_BIT(KC_LALT);
            }
            if ((navr_combo_mods & MOD_BIT(KC_LCTL)) && !matrix_is_on(HRM_ROW, HRM_S_COL)) {
                unregister_mods(MOD_BIT(KC_LCTL));
                navr_combo_mods &= ~MOD_BIT(KC_LCTL);
            }
            if ((navr_combo_mods & MOD_BIT(KC_LSFT)) && !matrix_is_on(HRM_ROW, HRM_N_COL)) {
                unregister_mods(MOD_BIT(KC_LSFT));
                navr_combo_mods &= ~MOD_BIT(KC_LSFT);
            }
            if ((navr_combo_mods & MOD_BIT(KC_LGUI)) && !matrix_is_on(HRM_ROW, HRM_D_COL)) {
                unregister_mods(MOD_BIT(KC_LGUI));
                navr_combo_mods &= ~MOD_BIT(KC_LGUI);
            }
        }
    }
}
```

## How It Works

1. **Combo triggers**: When thumb + modifier pressed within COMBO_TERM (50-60ms), combo fires immediately (`get_combo_must_tap` returns false)

2. **Layer + mod activated**: `process_combo_event` sets flags, activates layer, registers modifier

3. **Continuous monitoring**: `housekeeping_task_user` runs every matrix scan cycle, checking physical key states via `matrix_is_on(row, col)`

4. **Individual mod release**: When a modifier key is released (detected via matrix), only that modifier is unregistered. Layer stays active.

5. **Layer deactivation**: When thumb key is released, layer turns off and all remaining mods are cleared

## Why Combo Release Callbacks Don't Work

QMK combo release callbacks (`pressed = false` in `process_combo_event`) fire when ANY combo key is released, but:
- They don't tell you WHICH key was released
- For multi-modifier combos, you want to release mods independently

Using `housekeeping_task_user` with direct matrix checks solves both issues.

## Finding Matrix Positions

Check your keyboard's `info.json` for the `"layouts"` section:

```json
{"matrix": [1, 6], "x": 1, "y": 1.75},  // Row 1, Col 6
```

The LAYOUT macro maps positions in order, so count from your keymap to find which matrix position corresponds to which key.

## Adapting for Other Layers

To implement this for another layer (e.g., SYMBOL layer with UC_TR1):

1. Add new state variables: `symbol_combo_active`, `symbol_combo_mods`
2. Find UC_TR1's matrix position
3. Create new combo definitions with UC_TR1 + modifier keys
4. Add handlers in `process_combo_event`
5. Add checks in `housekeeping_task_user` for the new thumb key and its associated mods
