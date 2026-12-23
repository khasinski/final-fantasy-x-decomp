#include "common.h"
#include "ovl_resident.h"
extern int D_01B004E8;
extern int D_01B004EC;
extern int D_01B004F0;
extern int D_01B00504;

int func_01B19F50(void)
{
    return 1;
}

int func_01B19F58(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll_ungated
#define SHARED_S1 D_01B004E8
#define SHARED_S2 D_01B004EC
#define SHARED_S3 D_01B00504
#define SHARED_S4 D_01B004F0
#include "shared/func_01B03510_09420.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
