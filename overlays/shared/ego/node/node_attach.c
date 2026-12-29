/* Shared P6 -O0 helper: EgoNode attach (236B, -O0). */
#include "shared/ego/effect_scheduler.h"

#define SHARED_FN EgoNode_attach
#include "node_attach.inc.c"
#undef SHARED_FN
