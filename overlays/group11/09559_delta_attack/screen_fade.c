#include "shared/battle/oef_overlay.h"

void op_packet_add_ot_after_ppp(void *p, int a, int b, int c);

#define SHARED_FN scene_screen_fade_in_draw
#include "screen_fade_in.inc.c"
#undef SHARED_FN
