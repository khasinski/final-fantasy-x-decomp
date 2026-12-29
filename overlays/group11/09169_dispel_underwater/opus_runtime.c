/* Effect 09169 (Dispel and Purifying Salt under water, Mimic3): the image is byte for byte the same as 09168, the
 * version on land. The scene is an Opus program in the embedded OEF2 archive; this file starts it in the overlay's
 * own pool, runs it in three phases per frame and manages up to 64 particle parts for it. */
#include "ffx/particle_step.h"
#include "shared/particle/particle_bindings.h"
#include "shared/script/opus/runtime.h"
#include "ffx/op_debug.h"

extern u8 g_overlay_header[];
extern T6_PrOps *g_particle_prop_ops_tbl[];
extern PartPointers g_part_pointers;
extern char g_msg_opus_packet_overflow[];
extern char g_msg_opus_no_particle_slot[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapCfg *g_saved_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;
extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

OpusPool *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void opus_ovl_part_reset_all(int a);

#include "shared/script/opus/pool_init.inc.c"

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

void opus_ovl_callback08_stub(void)
{
}

#define SHARED_DEBUG_PRINTF OpDebugPrintf
#include "shared/script/opus/before_run.inc.c"
#undef SHARED_DEBUG_PRINTF

#include "shared/script/opus/after_run.inc.c"

void opus_ovl_callback3c_stub(void)
{
}

void opus_ovl_run_post(void)
{
    OpusPool *pool = g_OpusPools[1];

    (void)*(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    if (pool != 0) {
        if (pool->packetBase == 0) {
            pool->packetCursor = g_OpEffectPacketCursor;
        }
        opu_main_host(1, 2);
        if (pool->packetBase == 0) {
            g_OpEffectPacketCursor = pool->packetCursor;
        }
    }
}

#define SHARED_DEBUG_PRINTF OpDebugPrintf
#include "shared/script/opus/particle_start.inc.c"
#undef SHARED_DEBUG_PRINTF

#include "shared/script/opus/particle_update.inc.c"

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

int opus_ovl_part_free(ScriptSub *sub)
{
    if (sub->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &sub->work.particle;
        Slot80 *s = *particle;
        if (s != 0) {
            HeapMgr *m = &g_particle_heap_mgr;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            g_particle_slot_keys[s->slotIndex] = 0;
            *particle = 0;
            sub->drawSelector = 0;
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

void opus_ovl_part_init_heap(OpusPool *pool)
{
    HeapMgr *m = &g_particle_heap_mgr;

    if (m->res == 0) {
        pppInitEnv(m, 0, pool->buffer, pool->bufferSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap(m, 0x8003);
        }
    }
}

void opus_ovl_part_bind_data(ScriptWork *work, void *context)
{
    bindPartData(&g_part_pointers, work, context);
}

void opus_ovl_optional_callbacks_stub(void)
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

#include "shared/script/opus/script_start.inc.c"

#include "shared/script/opus/particle_slot_init.inc.c"
