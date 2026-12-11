# xarc

My Hands Down Gold keymap, shared by all my keyboards. Layers, combos, timings and
behavior are all here, so a change applies to every keyboard; rebuild each one.

| Keyboard | Build |
|---|---|
| [Kyria rev2](../../keyboards/splitkb/kyria/keymaps/xarc/readme.md) | `make splitkb/kyria/rev2/base:xarc` |
| [Aurora Sofle v2](../../keyboards/splitkb/aurora/sofle_v2/keymaps/xarc/readme.md) | `make splitkb/aurora/sofle_v2/rev1:xarc` |

The Kyria's left half and the Sofle's right half are rewired and need their own builds;
see their pages.

## Files

| File | Contents |
|---|---|
| `xarc.c` | Layers and custom keys. Each keyboard's `keymap.c` includes it. |
| `combos.h` | Combos and their terms. |
| `keycodes.h` | Thumb keys, layer names and key aliases. |
| `config.h`, `rules.mk` | Timings and QMK features. QMK loads both by itself, because the folder is named like the keymap. |
| `winm_oneshot.h`, `nav_tap.h` | One-shot modifiers and the Space chords. |

A keyboard's own folder holds only its hardware: matrix positions, `CONVERT_TO`,
encoders and LEDs.

## Options

| Flag | Effect |
|---|---|
| `XARC_WINM_ONESHOT=no` | Turns off the behavior described below: the modifiers act only while held. |
| `XARC_SHIFT_TAP=yes` | Tapping outer-left Shift alone shifts the next key; a second tap cancels. Not tried on hardware. |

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

- **Esc** is G + M pressed together, or the fourth right thumb key. The modifier thumb no longer sends it, so a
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
make test:xarc_sofle_nav_tap
```

They run the real keymap in QMK's simulator, without debounce or hardware.

## Old keymap

The previous keymap, `xarcdev`, is kept in git: `git switch --detach xarcdev-last`.
