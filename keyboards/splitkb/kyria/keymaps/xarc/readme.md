# Kyria xarc

My [shared keymap](../../../../../users/xarc/readme.md) on the Kyria rev2 / Liatris.

From the repository root:

```sh
# Standard
make splitkb/kyria/rev2/base:xarc

# Repaired left half only (R3 on GP12, forces left handedness)
make splitkb/kyria/rev2/base:xarc KYRIA_LEFT_R3_REPAIR=yes \
    TARGET=splitkb_kyria_rev2_base_xarc_LEFT_R3_GP12
```

The first writes `splitkb_kyria_rev2_base_xarc.uf2`, the second `<TARGET>.uf2`.
**Never flash the repair build to the right half.**
