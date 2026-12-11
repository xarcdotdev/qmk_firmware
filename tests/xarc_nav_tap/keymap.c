// Left keys at their real Kyria matrix positions, because the NAVR code reads the
// matrix directly; right-hand E and O on spare row 0.
#define LAYOUT(p0,p1,p2,p3,p4,p5,p6,p7,p8,p9,p10,p11,p12,p13,p14,p15,p16,p17,p18,p19,p20,p21,p22,p23,p24,p25,p26,p27,p28,p29,p30,p31,p32,p33,p34,p35,p36,p37,p38,p39,p40,p41,p42,p43,p44,p45,p46,p47,p48,p49) { [0] = { p20, p36 }, [1] = { [3] = p16, [4] = p15, [5] = p14, [6] = p13 }, [3] = { [1] = p43, [2] = p42 } }
#define QMK_KEYBOARD_H "quantum.h"
#define gpio_set_pin_output(pin) ((void)0)
#define gpio_write_pin_high(pin) ((void)0)
#include "../../keyboards/splitkb/kyria/keymaps/xarcnohrm/keymap.c"
