#include "common.h"
#include "shared/draw/packet/packet_state.h"

extern void TOBtlDrawWakkaLimitWindow(void);

#define LIMIT_WINDOW_DRAW reels_limit_window_draw
#define LIMIT_WINDOW_EXTRA
#include "shared/battle/overdrive/limit_window_draw.inc.c"
