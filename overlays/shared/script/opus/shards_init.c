#include "shared/draw/mesh/shard_types.h"

static float op_deg_get_5(float x0, float z0, float x1, float z1, float *dist) __asm__("op_deg_get");

#define SHARED_FN opus_shards_init
#include "shard_init.inc.c"
#undef SHARED_FN
