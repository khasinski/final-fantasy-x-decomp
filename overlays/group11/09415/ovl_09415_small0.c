#include "common.h"
#include "ovl_resident.h"
extern int D_01B00570;
extern int D_01B00574;
extern int D_01B00578;
extern int D_01B0057C;

int func_01B01900(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00570
#define SHARED_S2 D_01B00574
#define SHARED_S3 D_01B0057C
#define SHARED_S4 D_01B00578
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
