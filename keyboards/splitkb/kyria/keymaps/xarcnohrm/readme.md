# Kyria xarcnohrm

Hands Down Gold experiment derived from `xarcdev`. The BASE outer-left home key
is now held Left Shift instead of Esc. All 30 `UC_TL2` + home-row one-shot
chords are gone, including the two-, three- and four-modifier variants on both
hands. The other 39 combos keep their terms, order and actions. `keymap.c` and
`combos.h` are local derivatives; keycodes, QMK settings and Layer Lock source
are shared with `xarcdev`.

## Build

From the QMK repository root, for Kyria rev2 / Liatris:

```sh
make splitkb/kyria/rev2/base:xarcnohrm
make splitkb/kyria/rev2/base:xarcnohrm KYRIA_LEFT_R3_REPAIR=yes \
    TARGET=splitkb_kyria_rev2_base_xarcnohrm_LEFT_R3_GP12
```

The second command is optional and only for the repaired left half (R3 wired to
Liatris pad 12, forces left handedness). It uses a separate build directory and
produces `splitkb_kyria_rev2_base_xarcnohrm_LEFT_R3_GP12.uf2`, not the
normal `splitkb_kyria_rev2_base_xarcnohrm.uf2`. Both use the Liatris converter
from the inherited `rules.mk`.

### Optional WINM one-shot modifiers

By default, the eight WINM home-row modifiers remain ordinary held modifiers.
Set `XARC_WINM_ONESHOT=yes` to use standard QMK `OSM()` actions on those same
keys: left Alt, Ctrl, Shift and GUI on each side. Overlapping taps stack in any
order, and on the left hand the thumb may land last. In this variant the WINM thumb (`UC_TL2`) is a plain layer key with no Esc
tap; Esc is the fourth right thumb key instead. Space + R/S/N/D still
holds NAVR plus that modifier, but a quick tap now types the space and the letter.
Other layers and the default build are unchanged. Use distinct targets so these experimental UF2s do not
overwrite the default artifacts:

```sh
make splitkb/kyria/rev2/base:xarcnohrm XARC_WINM_ONESHOT=yes \\
    TARGET=splitkb_kyria_rev2_base_xarcnohrm_WINM_OSM
make splitkb/kyria/rev2/base:xarcnohrm XARC_WINM_ONESHOT=yes KYRIA_LEFT_R3_REPAIR=yes \\
    TARGET=splitkb_kyria_rev2_base_xarcnohrm_WINM_OSM_LEFT_R3_GP12
```

Add `XARC_SHIFT_TAP=yes` (off by default, not tried on hardware) to make
outer-left Shift also shift the next key when tapped alone; a second tap cancels.

The second invocation is only for the repaired left half and includes the
required repair flag. These targets produce separately named UF2 files.

## Check

```sh
python3 keyboards/splitkb/kyria/keymaps/xarcnohrm/tests/check.py
```

The host check uses `cc` and QMK's combo definitions, without building firmware.
It compares both dense tables and their callbacks, and checks that the only
keymap change is the BASE Shift substitution.

- In native QMK tests with isolated 10 ms taps after debounce, `xarcdev`
  emitted E/I only on release; this trial emitted both on press. O emitted
  on press in both. This tests report ordering, not switch-to-screen latency.
- Test rolls with E and I: neither keycode is in a surviving combo. A and R
  still appear in the table. R can start digraphs or participate in NAVR and
  Tab combos; A remains the second key of the ordered umlaut combo. Table
  membership does not mean every press is buffered.
- Hold the outer-left home key while typing, then release it. It shifts while
  held and does not latch Shift for the next key.
- Tap `UC_TL2` for Esc. Hold it first to enter WINM, then hold a home-row
  modifier there. It acts only while held; tapping the former chords should
  not latch one-shot modifiers. Space+home-row NAVR held-mod chords still work.
- Check that T and Space tap normally and hold for FUNL and NAVR respectively.
