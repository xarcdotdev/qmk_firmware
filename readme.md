# Quantum Mechanical Keyboard Firmware

[![Current Version](https://img.shields.io/github/tag/qmk/qmk_firmware.svg)](https://github.com/qmk/qmk_firmware/tags)
[![Discord](https://img.shields.io/discord/440868230475677696.svg)](https://discord.gg/qmk)
[![Docs Status](https://img.shields.io/badge/docs-ready-orange.svg)](https://docs.qmk.fm)
[![GitHub contributors](https://img.shields.io/github/contributors/qmk/qmk_firmware.svg)](https://github.com/qmk/qmk_firmware/pulse/monthly)
[![GitHub forks](https://img.shields.io/github/forks/qmk/qmk_firmware.svg?style=social&label=Fork)](https://github.com/qmk/qmk_firmware/)

This is a keyboard firmware based on the [tmk\_keyboard firmware](https://github.com/tmk/tmk_keyboard) with some useful features for Atmel AVR and ARM controllers, and more specifically, the [OLKB product line](https://olkb.com), the [ErgoDox EZ](https://ergodox-ez.com) keyboard, and the Clueboard product line.

## My Kyria rev2.1 / Liatris

The current keymap is [`xarcnohrm`](keyboards/splitkb/kyria/keymaps/xarcnohrm/readme.md), built with `XARC_WINM_ONESHOT=yes`. Without that flag you get the older modifier behavior. The previous keymap, `xarcdev`, is still here.

On the left half, thumb row R3 is wired to GP12 instead of B3/GP20. Build its firmware with the repair flag, which also forces left handedness:

```sh
make splitkb/kyria/rev2/base:xarcnohrm XARC_WINM_ONESHOT=yes KYRIA_LEFT_R3_REPAIR=yes \
    TARGET=splitkb_kyria_rev2_base_xarcnohrm_WINM_OSM_LEFT_R3_GP12
```

**Never flash the repair build to the right half.** It can stay on its normal firmware, because the keymap runs on the half connected to USB.

To flash the left half:

1. Unplug USB, then disconnect the split cable.
2. Connect USB to the left half and double-tap RESET.
3. Copy `splitkb_kyria_rev2_base_xarcnohrm_WINM_OSM_LEFT_R3_GP12.uf2` to `RPI-RP2`.
4. Unplug USB, then reconnect the split cable.

## Documentation

* [See the official documentation on docs.qmk.fm](https://docs.qmk.fm)

The docs are powered by [VitePress](https://vitepress.dev/). They are also viewable offline; see [Previewing the Documentation](https://docs.qmk.fm/#/contributing?id=previewing-the-documentation) for more details.

You can request changes by making a fork and opening a [pull request](https://github.com/qmk/qmk_firmware/pulls).

## Supported Keyboards

* [Planck](/keyboards/planck/)
* [Preonic](/keyboards/preonic/)
* [ErgoDox EZ](/keyboards/ergodox_ez/)
* [Clueboard](/keyboards/clueboard/)
* [Cluepad](/keyboards/clueboard/17/)
* [Atreus](/keyboards/atreus/)

The project also includes community support for [lots of other keyboards](/keyboards/).

## Maintainers

QMK is developed and maintained by Jack Humbert of OLKB with contributions from the community, and of course, [Hasu](https://github.com/tmk). The OLKB product firmwares are maintained by [Jack Humbert](https://github.com/jackhumbert), the Ergodox EZ by [ZSA Technology Labs](https://github.com/zsa), the Clueboard by [Zach White](https://github.com/skullydazed), and the Atreus by [Phil Hagelberg](https://github.com/technomancy).

## Official Website

[qmk.fm](https://qmk.fm) is the official website of QMK, where you can find links to this page, the documentation, and the keyboards supported by QMK.
