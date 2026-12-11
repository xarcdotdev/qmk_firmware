#pragma once

// As in the Sofle's default keymap.
#define RGB_MATRIX_SLEEP
#define RGB_MATRIX_KEYPRESSES
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE
#define ENABLE_RGB_MATRIX_SOLID_SPLASH
#define ENABLE_RGB_MATRIX_RAINBOW_BEACON
#define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT

#ifdef SOFLE_RIGHT_R1_R2_REPAIR
  #if !defined(KEYBOARD_splitkb_aurora_sofle_v2_rev1) || !defined(CONVERT_TO_LIATRIS)
    #error "SOFLE_RIGHT_R1_R2_REPAIR requires splitkb/aurora/sofle_v2/rev1 converted to liatris"
  #endif

  // R1 and R2 are wired to Liatris pads 12 and 13 instead of B1 and F7.
  #undef MATRIX_ROW_PINS_RIGHT
  #define MATRIX_ROW_PINS_RIGHT { B3, 12U, 13U, F6, F5 }
#endif
