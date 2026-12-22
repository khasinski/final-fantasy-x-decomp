#include "p6_overlay.h"

/* F2 TU rank 40: child-list maintenance of EgoNode. Compiled with -O0. */

#define SHARED_FN EgoNode_attach
#include "shared/func_01B03778_09047.inc.c"
#undef SHARED_FN

#define SHARED_FN EgoNode_visit
#include "shared/func_01B03868_09047.inc.c"
#undef SHARED_FN

#define SHARED_FN EgoNode_detach
#include "shared/func_01B03940_09047.inc.c"
#undef SHARED_FN
