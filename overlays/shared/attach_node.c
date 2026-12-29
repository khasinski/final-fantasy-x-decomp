/* Shared P6 -O0 helper: EgoNode attach (236B, -O0). */
#include "ego_runtime.h"

#define SHARED_FN EgoNode_attach
#include "ego_node_attach.inc.c"
#undef SHARED_FN
