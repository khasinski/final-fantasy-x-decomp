#include "ffx/types.h"

#include "ovl_resident.h"
extern int D_01B003BC;
extern int D_01B003C0;
extern int D_01B003C4;
extern int D_01B003D0;

int func_01B00AE0(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B003BC
#define SHARED_S2 D_01B003C0
#define SHARED_S3 D_01B003D0
#define SHARED_S4 D_01B003C4
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
