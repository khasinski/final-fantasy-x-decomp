/* Effect 09065 (Power Break): the Opus runtime of the overlay. The start entry loads the effect archive stored in the
 * overlay and starts the Opus script in it; MsEffectProcess then calls the run functions every frame, which let the
 * resident opu_main_host execute the script. The rest starts, runs and frees up to 64 particle parts for script
 * commands. The same source is linked into 116 other containers, most of them with a different archive. */
#include "ffx/particle_step.h"
#include "particle_bindings.h"
#include "v6_runtime.h"
#include "ffx/op_debug.h"

extern u8 g_overlay_header[];
extern T6_PrOps *g_particle_prop_ops_tbl[];
extern PartPointers g_part_pointers;
extern char D_01B0A578[];
extern char D_01B0A5A8[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapCfg *g_saved_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;
extern Oef2Hdr D_01B0F8D0;
extern u8 D_01B78720[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void opus_ovl_part_reset_all(int a);

#define SHARED_FN opus_ovl_init
#define SHARED_S1 g_particle_slots
#define SHARED_S2 g_particle_slot_keys
#define SHARED_S3 g_particle_cfgs
#define SHARED_S4 g_particle_heap_mgr
#include "shared/func_01B00878_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void opus_ovl_shutdown(void)
{
    V6MirrorState *d = &g_OpRuntimeState;

    g_OpusPools[1] = 0;
    d->b11 = 0;
    if (d->mirror != 0) {
        opd_heap_display_set(1);
        opd_heap_display_set(2);
        opd_heap_display_set(0x8003);
    }
}

void effect_callback08_stub(void)
{
}

#define SHARED_FN opus_ovl_run_before
#define SHARED_S1 OpDebugPrintf
#define SHARED_S2 D_01B0A578
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN opus_ovl_run_after
#include "shared/func_01B00AA8_09065.inc.c"
#undef SHARED_FN

void effect_callback3c_stub(void)
{
}

void opus_ovl_run_post(void)
{
    OvlR6Obj *o = g_OpusPools[1];

    (void)*(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    if (o != 0) {
        if (o->w58 == 0) {
            o->w54 = g_OpEffectPacketCursor;
        }
        opu_main_host(1, 2);
        if (o->w58 == 0) {
            g_OpEffectPacketCursor = o->w54;
        }
    }
}

#define SHARED_FN opus_ovl_part_start
#define SHARED_S1 g_particle_heap_mgr
#define SHARED_S2 g_particle_slot_keys
#define SHARED_S3 OpDebugPrintf
#define SHARED_S4 D_01B0A5A8
#define SHARED_S5 g_particle_slots
#include "shared/func_01B007C0_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN opus_ovl_part_run
#define SHARED_S1 g_particle_heap_mgr
#define SHARED_S2 g_particle_slot_keys
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void opus_ovl_part_push_cfgs(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        g_saved_particle_cfgs[i] = g_particle_cfgs[i];
    }
    opus_ovl_part_reset_all(0);
}

void opus_ovl_part_pop_cfgs(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        g_particle_cfgs[i] = g_saved_particle_cfgs[i];
    }
}

void opus_ovl_part_reset_all(int a)
{
    int i;
    int j;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    for (i = 63; i >= 0; i--) {
        g_particle_cfgs[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (g_particle_slot_keys[j] != 0) {
            g_particle_slot_keys[j] = 0;
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_particle_slots[j]);
        }
    }
}

int opus_ovl_part_free(ScriptSub *o)
{
    if (o->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &o->work.particle;
        Slot80 *s = *particle;
        if (s != 0) {
            HeapMgr *m = &g_particle_heap_mgr;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            g_particle_slot_keys[s->slotIndex] = 0;
            *particle = 0;
            o->drawSelector = 0;
        }
    }
    NO_RESULT;
}

void opus_ovl_part_unload_oef2(Oef2Hdr *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->cnt[8]; i++) {
        p = op_oef2_a_get(res, OEF2_TABLE_PARTICLES, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (g_particle_cfgs[j] == p) {
                    g_particle_cfgs[j] = 0;
                }
            }
        }
    }
}

void opus_ovl_part_init_heap(OvlR6Obj *o)
{
    HeapMgr *m = &g_particle_heap_mgr;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap(m, 0x8003);
        }
    }
}

void opus_ovl_part_bind_data(ScriptWork *work, void *context)
{
    bindPartData(&g_part_pointers, work, context);
}

void effect_optional_callbacks_stub(void)
{
}

int opus_ovl_part_find_cfg(void *target)
{
    Oef2Hdr *res = g_OpusHandlePool.ovl;
    int i;

    if (res != 0) {
        for (i = 0; i < res->cnt[8]; i++) {
            if (op_oef2_a_get(res, OEF2_TABLE_PARTICLES, i) == target) {
                return i;
            }
        }
    }
    return -1;
}

#define SHARED_FN opus_ovl_boot
#define SHARED_S1 D_01B78720
#define SHARED_S2 D_01B0F8D0
#define SHARED_S3 opus_ovl_init
#include "shared/func_01B012B8_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#include "opus_ovl_part_init_slot.inc.c"

void opus_ovl_callback64_stub(void)
{
}
