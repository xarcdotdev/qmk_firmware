/* Host probe: compile the real combo table and log callback effects in place of HID. */
#include <assert.h>
#include <stdio.h>

#include "process_combo.h"
#include "action_layer.h"
#include "action_tapping.h"
#include "action_util.h"
#include "keymap_german.h"

void action_tapping_process(keyrecord_t record) { printf(" flush"); }
void register_code(uint8_t code) { printf(" down=%u", code); }
void unregister_code(uint8_t code) { printf(" up=%u", code); }
void tap_code(uint8_t code) { printf(" tap=%u", code); }
void tap_code16(uint16_t code) { printf(" tap16=%u", code); }
void set_oneshot_mods(uint8_t mods) { printf(" oneshot=%u", mods); }
void register_mods(uint8_t mods) { printf(" mods=%u", mods); }
void layer_on(uint8_t layer) { printf(" layer=%u", layer); }

bool navr_combo_active;
uint8_t navr_combo_mods;
#include "combos.h"

int main(void) {
    printf("%u %u %u %u %u %u %u %u %u %u %u\n", UC_TL3, UC_TL4, UC_TL2, DE_R, DE_S, DE_N, DE_D, DE_A, DE_E, DE_I, DE_H);
    assert(COMBO_LEN == sizeof(key_combos) / sizeof(key_combos[0]));
    for (uint16_t i = 0; i < COMBO_LEN; ++i) {
        combo_t *combo = &key_combos[i];
        assert(combo->keys && !combo->disabled && *combo->keys != COMBO_END);
        for (const uint16_t *key = combo->keys; *key != COMBO_END; ++key) {
            printf("%u ", *key);
        }
        printf("| %u %u %u %u |", combo->keycode, get_combo_term(i, combo),
               get_combo_must_tap(i, combo), get_combo_must_press_in_order(i, combo));
        if (!combo->keycode) {
            navr_combo_active = false;
            navr_combo_mods = 0;
            process_combo_event(i, true);
            printf(" state=%u,%u /", navr_combo_active, navr_combo_mods);
            process_combo_event(i, false);
            printf(" state=%u,%u", navr_combo_active, navr_combo_mods);
        }
        puts("");
    }
}
