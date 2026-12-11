#pragma once
#include "../xarcdev/keycodes.h"

#ifdef XARC_WINM_ONESHOT
// No Esc on tap: a fumbled modifier must not send Esc (it has its own right-thumb
// key). As a plain layer key it also switches at once, before BASE combos can
// match the home-row keys.
#undef UC_TL2
#define UC_TL2 MO(WINM)
#endif
