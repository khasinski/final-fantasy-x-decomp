/* Shared P6 -O0 helper: EgoNode detach (256B, -O0). */
#include "ego_runtime.h"

#define SHARED_FN EgoNode_detach
#include "ego_node_detach.inc.c"
#undef SHARED_FN
