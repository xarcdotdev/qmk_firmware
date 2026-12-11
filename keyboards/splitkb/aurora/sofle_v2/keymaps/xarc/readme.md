# Aurora Sofle v2 xarc

My [shared keymap](../../../../../../users/xarc/readme.md) on the Aurora Sofle v2 /
Liatris.

From the repository root:

```sh
make splitkb/aurora/sofle_v2/rev1:xarc
```

This writes `splitkb_aurora_sofle_v2_rev1_xarc.uf2`. Flash it to both halves.

## Sofle extras

- **Number row**, on every layer: Esc, 1 to 5, 6 to 0, Delete.
- **Encoder press**: mute, if it sits in the inner position.

| Encoder turn | Left | Right |
|---|---|---|
| Normally | Volume | Page up / down |
| Space held (navigation) | Page up / down | Page up / down |
| T thumb held (function) | LED brightness | LED brightness |
| Backspace thumb held (numbers) | LED effect | LED effect |
| Enter thumb held (symbols) | LED color | LED color |

OLED displays are off, as on the Kyria.

## Test

`make test:xarc_sofle_nav_tap` runs the Space chord tests at the Sofle's matrix
positions.
