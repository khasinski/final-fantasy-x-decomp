#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 40: child-list maintenance of EgoNode. Compiled with -O0. */

#define SHARED_FN EgoNode_attach
#include "node_attach.inc.c"
#undef SHARED_FN

#define SHARED_FN EgoNode_visit
#include "node_visit.inc.c"
#undef SHARED_FN

#define SHARED_FN EgoNode_detach
#include "node_detach.inc.c"
#undef SHARED_FN
