/* Shared P6 -O0 helper: EgoNode detach (256B, -O0). */
#include "shared/ego/effect_scheduler.h"

#define SHARED_FN EgoNode_detach
#include "node_detach.inc.c"
#undef SHARED_FN
