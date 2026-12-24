#include "common.h"
#include "ovl_resident.h"
extern int D_01B004E8;
extern int D_01B004EC;
extern int g_motion_ready;
extern int g_effect_id;

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll_ungated
#define SHARED_S1 D_01B004E8
#define SHARED_S2 D_01B004EC
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/func_01B03510_09420.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
