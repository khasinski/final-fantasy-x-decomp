/* Shared P6 -O0 helper: EgoNode iterate children (212B, -O0). */
#include "shared/ego/effect_scheduler.h"

#define SHARED_FN EgoNode_visit
#include "shared/ego/node/node_visit.inc.c"
#undef SHARED_FN
