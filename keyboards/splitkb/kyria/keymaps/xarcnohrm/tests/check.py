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
    assert (MAP / "keymap.c").read_bytes() == expected, "Expected only a BASE Shift change"
    print("Keymap: only BASE outer-left home changes (Esc -> held Shift)")

    with TemporaryDirectory() as directory:
        tmp = Path(directory)
        # The probe itself includes the platform-independent subset used by combos.h.
        (tmp / "quantum.h").touch()
        ref_codes, reference = dump(REFERENCE, tmp)
        codes, actual = dump(MAP, tmp)

    assert codes == ref_codes
    thumb, r, s, n, d, a, e, i, h = codes
    expected_family = {frozenset((thumb, *keys)) for hand in ((r, s, n, d), (a, e, i, h))
                       for size in range(1, 5) for keys in combinations(hand, size)}
    removed = [(keys, behavior) for keys, behavior in reference if frozenset(keys) in expected_family]
    assert len(removed) == len(expected_family) == 30
    assert {frozenset(keys) for keys, _ in removed} == expected_family
    assert all(keys[0] == thumb and " oneshot=" in behavior for keys, behavior in removed)
    assert not any(" oneshot=" in behavior for _, behavior in actual)
    assert actual == [entry for entry in reference if entry not in removed], "Active combo tables differ"
    print(f"Combo table: {len(reference)} -> {len(actual)} dense entries; only the 30 one-shot chords removed")
    print("Surviving keys, order, actions, terms and tap/order policies match")

    candidates = {key for keys, _ in actual for key in keys}
    assert {a, r} <= candidates and not {e, i, thumb} & candidates
    print("Combo candidates: A and R remain; E, I and UC_TL2 are absent")


if __name__ == "__main__":
    main()
