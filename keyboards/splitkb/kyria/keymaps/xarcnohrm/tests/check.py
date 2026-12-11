"""Check the derivative and compare the compiled combo tables (host cc, no QMK build)."""

from itertools import combinations
import os
from pathlib import Path
import shlex
import subprocess
from tempfile import TemporaryDirectory


HERE = Path(__file__).resolve().parent
MAP = HERE.parent
REFERENCE = MAP.with_name("xarcdev")
ROOT = MAP.parents[4]


def dump(keymap, tmp):
    binary = tmp / keymap.name
    includes = (keymap, tmp, *(ROOT / path for path in (
        "quantum", "quantum/keymap_extras", "quantum/process_keycode", "quantum/sequencer",
        "platforms", "tmk_core/protocol",
    )))
    cmd = shlex.split(os.environ.get("CC", "cc")) + ["-std=gnu11", "-Werror", "-DCOMBO_ENABLE"]
    cmd += [arg for path in includes for arg in ("-I", str(path))]
    subprocess.run(cmd + ["-include", str(keymap / "config.h"), str(HERE / "combo_table.c"),
                          "-o", str(binary)], check=True)
    codes, *entries = subprocess.check_output([binary], text=True).splitlines()
    return tuple(map(int, codes.split())), [
        (tuple(map(int, keys.split())), behavior) for keys, behavior in (row.split("|", 1) for row in entries)
    ]


def main():
    expected = (REFERENCE / "keymap.c").read_bytes().rstrip(b"\n") + b"\n"
    expected = expected.replace(b"| ESC        |   R  |", b"| SHIFT      |   R  |", 1)
    expected = expected.replace(b"  KC_ESC,   DE_R,", b"  KC_LSFT,  DE_R,", 1)
    for old, new in (  # A plain Ö key, so that the Ö + A combo can see it.
        (b"    TD_UMLAUT,\n", b""),
        (b"    [TD_UMLAUT] = ACTION_TAP_DANCE_DOUBLE(DE_OE, DE_AE),\n", b""),
        (b"TD(TD_UMLAUT), DE_A,", b"DE_OE,   DE_A,"),
    ):
        assert expected.count(old) == 1
        expected = expected.replace(old, new)
    winm_mods = (
        b"#ifdef KYRIA_LEFT_R3_REPAIR\n"
        b"// This UF2 is only for the repaired half. Do not probe R3 to determine handedness.\n"
        b"bool is_keyboard_left_impl(void) {\n    return true;\n}\n#endif\n"
    )
    winm_mods += (
        b"\n#ifdef XARC_WINM_ONESHOT\n"
        b"    #define WINM_ALT  OSM(MOD_LALT)\n"
        b"    #define WINM_CTRL OSM(MOD_LCTL)\n"
        b"    #define WINM_SHFT OSM(MOD_LSFT)\n"
        b"    #define WINM_GUI  OSM(MOD_LGUI)\n"
        b"    #define RTHUMB_ESC KC_ESC\n"
        b"#else\n"
        b"    #define WINM_ALT  KC_LALT\n"
        b"    #define WINM_CTRL KC_LCTL\n"
        b"    #define WINM_SHFT KC_LSFT\n"
        b"    #define WINM_GUI  KC_LGUI\n"
        b"    #define RTHUMB_ESC KC_NU\n"
        b"#endif\n"
    )
    expected = expected.replace(
        b"#ifdef KYRIA_LEFT_R3_REPAIR\n// This UF2 is only for the repaired half. Do not probe R3 to determine handedness.\n"
        b"bool is_keyboard_left_impl(void) {\n    return true;\n}\n#endif\n",
        winm_mods, 1,
    )
    expected = expected.replace(
        b"  KC_TRNS,   KC_LALT,       KC_LCTL,       KC_LSFT,      KC_LGUI,       LCG(DE_U),"
        b"                                KC_TRNS,       KC_LGUI,       KC_LSFT,       KC_LCTL,      KC_LALT,       KC_NU,",
        b"  KC_TRNS,   WINM_ALT,      WINM_CTRL,     WINM_SHFT,    WINM_GUI,      LCG(DE_U),"
        b"                                KC_TRNS,       WINM_GUI,      WINM_SHFT,    WINM_CTRL,    WINM_ALT,      KC_NU,",
        1,
    )
    expected = expected.replace(
        b"\n                       KC_NU, UC_TL1, UC_TL2, UC_TL3, UC_TL4,  UC_TR1, UC_TR2, UC_TR3, KC_NU, KC_TRNS\n",
        b"\n                       KC_NU, UC_TL1, UC_TL2, UC_TL3, UC_TL4,  UC_TR1, UC_TR2, UC_TR3, RTHUMB_ESC, KC_TRNS\n",
        1,
    )
    nav_end = (
        b"                navr_combo_mods &= ~MOD_BIT(KC_LGUI);\n            }\n        }\n    }\n"
    )
    assert expected.count(nav_end) == 1
    expected = expected.replace(nav_end, nav_end + b"#ifdef XARC_WINM_ONESHOT\n    nav_tap_task();\n#endif\n")
    expected += b'\n#ifdef XARC_WINM_ONESHOT\n#include "winm_oneshot.h"\n#endif\n'
    actual_keymap = (MAP / "keymap.c").read_bytes()
    assert actual_keymap == expected, "Unexpected keymap change beyond BASE Shift, plain Ö and conditional WINM modifiers"
    rules = (MAP / "rules.mk").read_text()
    assert "ifeq ($(XARC_WINM_ONESHOT),yes)\n    OPT_DEFS += -DXARC_WINM_ONESHOT\nendif" in rules
    print("Keymap: default WINM retains all eight held modifiers; opt-in changes only those to side-matched OSM")

    with TemporaryDirectory() as directory:
        tmp = Path(directory)
        # The probe itself includes the platform-independent subset used by combos.h.
        (tmp / "quantum.h").touch()
        ref_codes, reference = dump(REFERENCE, tmp)
        codes, actual = dump(MAP, tmp)

    assert codes == ref_codes
    space, tab, thumb, r, s, n, d, a, e, i, h = codes
    expected_family = {frozenset((thumb, *keys)) for hand in ((r, s, n, d), (a, e, i, h))
                       for size in range(1, 5) for keys in combinations(hand, size)}
    removed = [(keys, behavior) for keys, behavior in reference if frozenset(keys) in expected_family]
    assert len(removed) == len(expected_family) == 30
    assert {frozenset(keys) for keys, _ in removed} == expected_family
    assert all(keys[0] == thumb and " oneshot=" in behavior for keys, behavior in removed)
    assert not any(" oneshot=" in behavior for _, behavior in actual)
    # Letter R + arrow (Right, Left, Down, Up) and H + T thumb + F4 could never fire.
    dead = [entry for entry in reference if {0x3D, 0x4F, 0x50, 0x51, 0x52} & set(entry[0])]
    assert len(dead) == 5
    removed += dead
    # Space or Tab + left home row: 40 ms instead of 50 or 60.
    expected = []
    for keys, behavior in reference:
        if (keys, behavior) in removed:
            continue
        if {space, tab} & set(keys) and {r, s, n, d} & set(keys):
            keycode, term, rest = behavior.split(maxsplit=2)
            assert term in ("40", "50", "60")
            behavior = f" {keycode} 40 {rest}"
        expected.append((keys, behavior))
    assert actual == expected, "Active combo tables differ"
    print(f"Combo table: {len(reference)} -> {len(actual)} dense entries; only the 30 one-shot chords and 5 dead combos removed")
    print("Surviving keys, order, actions and tap/order policies match; only Space/Tab + home-row terms differ")

    candidates = {key for keys, _ in actual for key in keys}
    assert {a, r} <= candidates and not {e, i, h, thumb} & candidates
    print("Combo candidates: A and R remain; E, I, H and UC_TL2 are absent")


if __name__ == "__main__":
    main()
