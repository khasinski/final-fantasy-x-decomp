#include "p4_overlay.h"

static float op_deg_get_5(float x0, float z0, float x1, float z1, float *dist) __asm__("op_deg_get");

#define SHARED_FN opus_shards_init
#include "shared/func_01B01A60_09044.inc.c"
#undef SHARED_FN
