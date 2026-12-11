
# TODO

# QMK COMPILE COMMAND
qmk compile -kb splitkb/kyria/rev2 -km xarcdev -e CONVERT_TO=liatris


# Current Problems with OneShotModifiers




[Testing] When activating a multi-modifier like Move + Alt releasing Alt does not release it until Move is also released:
--- Biggest pain: Hold(modLayer) + alt + tab and wanting reverse order by pressing shift (but modlayer is inactive at that poitn) 
-> soultion: i did remove navlayer driven combos

- [Testing] " + ' for _ sucks espeecially with ___. better symbol layer sp
-> ssolution: symbol layer , = _

- [testing] rearranged winm layer buttons and introducteed left side top layer

- [Testing] Misfiring:  
-> Soution: ö is stap dancer now

- [testing] 
- Leader Key for quick jumping workspaces:
leaderkeycombo + f -> lgui(1)
leaderkeycombo + l -> lgui(2)
leaderkeycombo + c -> lgui(3)
leaderkeycombo + s -> lgui(4)
leaderkeycombo + n -> lgui(5)
leaderkeycombo + d -> lgui(6)
leaderkeycombo + g -> lgui(7)
leaderkeycombo + m -> lgui(8)
leaderkeycombo + p -> lgui(9)




# Todo

- WINM Layer left side bottom Row is unused
- Leader key + right side is completely unused (especially homerow)


---  



# Remember

- use symbol layer for _  (sym + ,)
- nav layer can undo, redo, paste etc
- leader key + left side is quick jump to workspaces
- symbol has ```
- winm layer + b = master/dwindle

## combos
d=gui, n=shift, s=ctrl, r=alt, t=thumb(uc_tl2)

z+f        cut
z+f+l      shift cut
f+c        copy
f+c+l      shift copy
l+c        paste
l+c+w      shift paste

## need combos for
ctl+o, ctl+p, ctl+r, ctl+s, ctl+a, ctl+t, ctl+z, ctl+u, ctl+w
:wq, :q
esc, backtick, triple backtick
alt+f4


## implement

- winmove layer: workspace switching top row, window move between workspaces, layout toggle
- workspace combo: t + Num + # => gui + #
- NAV + mods combo (alt/ctl/shift) - order independent
- right side thumb gated multi-mod combos
- leader + key => ctl+alt+shft+gui+key
- add combo for replacing win + s and win + p




---

# Intelligent NAV + Modifier Implementation Plan

## Problem
Current combo-based NAV+modifier approach has a flaw: releasing ANY key in the combo releases BOTH the modifier AND the layer. We want independent control:
- Release modifier key → modifier releases, layer stays (if NAV key still held)
- Release NAV key → layer releases

The combo approach was removed because of this. But native LT() behavior has downsides:
1. **Order matters** - must hold UC_TL3 first, then press modifier key
2. **Timing sensitive** - tapping UC_TL3 too briefly triggers Space instead of layer

## Solution: Custom State Tracking in process_record_user

Track NAV key and modifier keys independently, handle logic manually.

### State Variables (add near top of keymap.c, after adaptive keys section)

```c
// NAV layer + modifier independent tracking
static bool nav_key_held = false;
static bool nav_alt_active = false;
static bool nav_ctl_active = false;
static bool nav_sht_active = false;
static bool nav_gui_active = false;
```

### Logic in process_record_user (add before custom keycodes switch)

```c
// ===== NAV + Modifier Independent Tracking =====
// Track UC_TL3 (NAV layer key) physical state
if (keycode == UC_TL3) {
    if (record->event.pressed) {
        nav_key_held = true;
        // If any modifier key already held, activate them now
        if (nav_alt_active) register_code(KC_LALT);
        if (nav_ctl_active) register_code(KC_LCTL);
        if (nav_sht_active) register_code(KC_LSFT);
        if (nav_gui_active) register_code(KC_LGUI);
    } else {
        nav_key_held = false;
        // Unregister all nav-triggered modifiers
        if (nav_alt_active) { unregister_code(KC_LALT); nav_alt_active = false; }
        if (nav_ctl_active) { unregister_code(KC_LCTL); nav_ctl_active = false; }
        if (nav_sht_active) { unregister_code(KC_LSFT); nav_sht_active = false; }
        if (nav_gui_active) { unregister_code(KC_LGUI); nav_gui_active = false; }
    }
}

// Handle R key (Alt) - works on both BASE (DE_R) and NAVR (KC_LALT) layer
if (keycode == DE_R || keycode == KC_LALT) {
    if (record->event.pressed) {
        if (nav_key_held) {
            // NAV key is held, activate modifier
            layer_on(NAVR);
            register_code(KC_LALT);
            nav_alt_active = true;
            return false;  // Suppress the letter/default behavior
        } else {
            // NAV key not held yet, mark as pending
            nav_alt_active = true;
        }
    } else {
        if (nav_alt_active) {
            unregister_code(KC_LALT);
            nav_alt_active = false;
            if (nav_key_held) return false;  // Suppress if we handled it
        }
    }
}

// Handle S key (Ctrl)
if (keycode == DE_S || keycode == KC_LCTL) {
    if (record->event.pressed) {
        if (nav_key_held) {
            layer_on(NAVR);
            register_code(KC_LCTL);
            nav_ctl_active = true;
            return false;
        } else {
            nav_ctl_active = true;
        }
    } else {
        if (nav_ctl_active) {
            unregister_code(KC_LCTL);
            nav_ctl_active = false;
            if (nav_key_held) return false;
        }
    }
}

// Handle N key (Shift)
if (keycode == DE_N || keycode == KC_LSFT) {
    if (record->event.pressed) {
        if (nav_key_held) {
            layer_on(NAVR);
            register_code(KC_LSFT);
            nav_sht_active = true;
            return false;
        } else {
            nav_sht_active = true;
        }
    } else {
        if (nav_sht_active) {
            unregister_code(KC_LSFT);
            nav_sht_active = false;
            if (nav_key_held) return false;
        }
    }
}

// Handle D key (GUI)
if (keycode == DE_D || keycode == KC_LGUI) {
    if (record->event.pressed) {
        if (nav_key_held) {
            layer_on(NAVR);
            register_code(KC_LGUI);
            nav_gui_active = true;
            return false;
        } else {
            nav_gui_active = true;
        }
    } else {
        if (nav_gui_active) {
            unregister_code(KC_LGUI);
            nav_gui_active = false;
            if (nav_key_held) return false;
        }
    }
}
// ===== End NAV + Modifier Tracking =====
```

## How It Works

### Scenario 1: NAV first, then modifier
1. Press UC_TL3 → `nav_key_held = true`, NAVR layer activates via LT()
2. Press R → keycode is KC_LALT (from NAVR), `nav_key_held` is true, register Alt
3. Release R → unregister Alt, layer stays active
4. Release UC_TL3 → layer deactivates

### Scenario 2: Modifier first, then NAV (order independent!)
1. Press R → `nav_key_held = false`, set `nav_alt_active = true` (pending), let DE_R through
2. Press UC_TL3 → `nav_key_held = true`, sees `nav_alt_active`, registers Alt immediately
3. Release R → unregister Alt
4. Release UC_TL3 → layer deactivates

### Scenario 3: Quick simultaneous press
1. Press R + UC_TL3 almost together
2. Whichever fires first, the logic handles it correctly
3. Modifiers are tracked independently of layer activation timing

## Benefits
- **Order independent** - press NAV and modifier keys in any order
- **Independent release** - release modifier without affecting layer
- **Multiple modifiers** - hold NAV + R + S + N for Alt+Ctrl+Shift
- **No timing issues** - works even with quick presses

## Potential Issues to Watch
1. **Conflict with NAVR layer modifiers** - The NAVR layer has modifiers on homerow. When layer is active via LT(), those keys send modifiers. We intercept both DE_R (base) and KC_LALT (NAVR) to handle both cases.

2. **Normal typing of R/S/N/D** - When `nav_key_held` is false and keys are released without NAV activation, need to ensure letters still type normally. The `nav_*_active` flags are cleared on release.

3. **Interaction with adaptive keys** - If adaptive keys are enabled, they buffer certain keys. May need to ensure NAV logic runs before adaptive key logic.

4. **Scenario 2 side effect** - When pressing R first (before NAV), it will type 'r' AND set the pending flag. If NAV is then pressed, the modifier activates but the letter was already sent. This might be acceptable or we could suppress the letter entirely when the flag is set and only send it on release if NAV was never pressed.
