#pragma once

#ifdef KYRIA_LEFT_R3_REPAIR
  #if !defined(KEYBOARD_splitkb_kyria_rev2_base) || !defined(CONVERT_TO_LIATRIS)
    #error "KYRIA_LEFT_R3_REPAIR requires splitkb/kyria/rev2/base converted to liatris"
  #endif

  // Liatris pad 12 (Elite-C B7); the active Pro Micro converter lacks the B7 alias.
  #undef MATRIX_ROW_PINS
  #define MATRIX_ROW_PINS { F6, F7, B1, 12U }
#endif
