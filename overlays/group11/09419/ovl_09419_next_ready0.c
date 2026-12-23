#include "common.h"
#include "ovl_resident.h"
extern int D_01B007B8;
extern int D_01B007BC;
extern int D_01B007C0;
extern int D_01B007D8;

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B007B8
#define SHARED_S2 D_01B007BC
#define SHARED_S3 D_01B007D8
#define SHARED_S4 D_01B007C0
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
