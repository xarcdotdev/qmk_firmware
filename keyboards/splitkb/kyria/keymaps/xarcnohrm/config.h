#pragma once
#include "../xarcdev/config.h"

#ifdef XARC_WINM_ONESHOT
#define PERMISSIVE_HOLD_PER_KEY // see winm_oneshot.h
// Four modifiers plus the thumb overflow the default 8 (7 usable), which drops the
// thumb release and leaves WINM stuck on.
#define WAITING_BUFFER_SIZE 16
#endif
