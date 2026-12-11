# Kyria xarcnohrm

Hands Down Gold for the Kyria rev2 / Liatris, derived from `xarcdev` to make
typing feel quicker. `xarcdev` had 30 modifier thumb + home-row combos, so letters
such as E and I had to wait in case the thumb followed. Those combos are gone, and
one-shot modifiers on the modifier thumb's layer replace them.

`keymap.c` and `combos.h` are copies. Keycodes and QMK settings, including the
timings, come from `xarcdev`. Only the Space and Tab + home-row combos are shorter:
40 ms, so that R, S, N and D are typed sooner.

## Build

From the repository root:

```sh
# Standard
make splitkb/kyria/rev2/base:xarcnohrm XARC_WINM_ONESHOT=yes \
    TARGET=splitkb_kyria_rev2_base_xarcnohrm_WINM_OSM

# Repaired left half only (R3 on GP12, forces left handedness)
make splitkb/kyria/rev2/base:xarcnohrm XARC_WINM_ONESHOT=yes KYRIA_LEFT_R3_REPAIR=yes \
    TARGET=splitkb_kyria_rev2_base_xarcnohrm_WINM_OSM_LEFT_R3_GP12
```

Each command writes `<TARGET>.uf2` to the repository root.

| Flag | Effect |
|---|---|
| `XARC_WINM_ONESHOT=yes` | The behavior described below. Without it, the modifiers act only while held. |
| `KYRIA_LEFT_R3_REPAIR=yes` | Required for the repaired left half. Never flash it to the right half. |
| `XARC_SHIFT_TAP=yes` | Needs `XARC_WINM_ONESHOT`. Tapping outer-left Shift alone shifts the next key; a second tap cancels. Not tried on hardware. |

## Using it

### One-shot modifiers

Hold the modifier thumb (`UC_TL2`, third key from the right on the left half), tap
one or more home-row keys, let go, then press the target key. For Super+Shift+Space,
tap thumb + N + D, then Space.

| | Alt | Ctrl | Shift | Super |
|---|---|---|---|---|
| Left hand | R | S | N | D |
| Right hand | H | I | E | A |

- The keys work in any order, and the thumb may land up to 40 ms late. A letter that
  was already typed by then, usually E, I or H, is taken back with a Backspace.
- A modifier held past 200 ms is an ordinary held modifier and does not carry over
  to the next key.

### Esc and Shift

- **Esc** is the fourth right thumb key. The modifier thumb no longer sends it, so a
  fumbled modifier cannot. `UC_TL1` still taps Esc. While the modifier thumb is
  held, the right thumb key sends Delete.
- **Shift** is the outer-left home key, while held. It does nothing on the
  navigation layer; use N there.

### Ä

Press Ö + A together.

### Space + R, S, N or D

- **Held:** the navigation layer plus Alt, Ctrl, Shift or Super. Space + N + an arrow
  selects text.
- **Tapped quickly:** types the space and the letter.

### Tab thumb + R, S, N or D

Alt, Ctrl, Shift or Super + Tab, in any press order. S + N + Tab is Ctrl+Shift+Tab.

## Tests

```sh
make test:xarc_winm_oneshot
make test:xarc_nav_tap
python3 keyboards/splitkb/kyria/keymaps/xarcnohrm/tests/check.py
```

The first two run the real keymap in QMK's simulator, without debounce or hardware.
`check.py` confirms that the build without `XARC_WINM_ONESHOT` differs from `xarcdev`
only in the outer-left Shift, the plain Ö key, the 35 removed combos and the 40 ms term
of the Space and Tab + home-row combos.
