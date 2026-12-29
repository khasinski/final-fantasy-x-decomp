#include "ffx/particle_step.h"
#include "shared/script/opus/runtime.h"

extern char g_msg_opus_no_particle_slot[];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;

extern int printf(char *fmt, ...);

void opus_ovl_run_post_unchecked(void)
{
    OvlR6Obj *o = g_OpusPools[1];

    (void)*(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    if (o->w58 == 0) {
        o->w54 = g_OpEffectPacketCursor;
    }
    opu_main_host(1, 2);
    if (o->w58 == 0) {
        g_OpEffectPacketCursor = o->w54;
    }
}

#define SHARED_DEBUG_PRINTF printf
#include "shared/script/opus/particle_start.inc.c"
#undef SHARED_DEBUG_PRINTF

#include "shared/script/opus/particle_update.inc.c"
