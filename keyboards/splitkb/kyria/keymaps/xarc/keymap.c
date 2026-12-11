// Kyria rev2. The keymap itself is shared: users/xarc/xarc.c.
#include QMK_KEYBOARD_H

// Left-half matrix positions of Space and R, S, N, D, which the Space + R/S/N/D
// chords read directly.
#define UC_TL3_ROW 3
#define UC_TL3_COL 1
#define HRM_ROW 1
#define HRM_R_COL 6 // ALT
#define HRM_S_COL 5 // CTL
#define HRM_N_COL 4 // SHT
#define HRM_D_COL 3 // GUI

#include "xarc.c"

#ifdef KYRIA_LEFT_R3_REPAIR
// This UF2 is only for the repaired half. Do not probe R3 to determine handedness.
bool is_keyboard_left_impl(void) {
    return true;
}
#endif
