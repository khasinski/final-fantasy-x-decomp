#include "ffx/particle_step.h"
#include "v6_runtime.h"

extern char D_01B09B98[];
extern int D_01B09DB0[64];
extern Slot80 D_01B09EB0[64];
extern HeapMgr D_01B0BEB0;

extern int func_002EF240(char *fmt, ...);

void opus_ovl_run_post_unchecked(void)
{
    OvlR6Obj *o = D_0054D5E8[1];

    (void)*(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    if (o->w58 == 0) {
        o->w54 = g_OpEffectPacketCursor;
    }
    opu_main_host(1, 2);
    if (o->w58 == 0) {
        g_OpEffectPacketCursor = o->w54;
    }
}

#define SHARED_FN opus_ovl_part_start
#define SHARED_S1 D_01B0BEB0
#define SHARED_S2 D_01B09DB0
#define SHARED_S3 func_002EF240
#define SHARED_S4 D_01B09B98
#define SHARED_S5 D_01B09EB0
#include "shared/func_01B007C0_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN opus_ovl_part_run
#define SHARED_S1 D_01B0BEB0
#define SHARED_S2 D_01B09DB0
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
