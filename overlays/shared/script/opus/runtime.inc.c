/* The part of an overlay that runs its Opus program: its own pool, up to 64 particles and the callbacks of the pool.
 * OPUS_RUNTIME_BOOTS: with the function that starts the program and the one that prepares a particle slot.
 * OPUS_RUNTIME_KEEPS_VRAM: the includer has an init that does not clear video memory.
 * OPUS_RUNTIME_NO_SHUTDOWN: the includer has a shutdown of its own. */
#include "ffx/particle_step.h"
#include "shared/particle/particle_bindings.h"
#include "runtime.h"

#ifdef FFX_EFFECT_QUIET_RUNTIME
#define OPUS_RUNTIME_PRINT(message) ((void)0)
#elif defined(FFX_EFFECT_JP_STDIO)
extern int printf(const char *, ...);
#define OPUS_RUNTIME_PRINT printf
#else
#define OPUS_RUNTIME_PRINT DebugPrintf
#endif

#ifndef OPUS_RUNTIME_KEEPS_VRAM
extern OpusCallbacks g_overlay_header;
#endif
#ifdef OPUS_RUNTIME_BOOTS
extern T6_PrOps *g_particle_prop_ops_tbl[];
#endif
extern PartPointers g_part_pointers;
extern char g_msg_opus_packet_overflow[];
extern char g_msg_no_free_slot[];
extern HeapCfg *g_particle_cfgs[64];
extern HeapCfg *g_saved_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;
#ifdef OPUS_RUNTIME_BOOTS
extern Oef2Hdr g_effect_oef2;
extern u8 g_work_mem[];

OpusPool *opu_init(int poolKind, u16 *entryPc, Oef2Hdr *effect, OpusPool *pool, int capacity, int unused, int effectKey);
#endif

void opus_ovl_part_reset_all(int a);

#ifndef OPUS_RUNTIME_KEEPS_VRAM
void opus_ovl_init(OpusPool *pool)
{
    Slot80 *s;
    int i;

    op_vram_clear(0x3400, 0x800);
    if (g_OpDebugMode != 0) {
        OpDebugControls *hw = &g_OpDebugControls;

        if (hw->resourceMask & OP_TEST_EXTRA) {
            s16 saved = hw->resourceMask;

            hw->resourceMask = OP_TEST_EXTRA;
            opu_test_data_read(1);
            hw->resourceMask = saved;
        }
    }
    pool->callbacks = &g_overlay_header;
    s = g_particle_slots;
    for (i = 0; i < 64; i++) {
        memset(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        g_particle_slot_keys[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        g_particle_cfgs[i] = 0;
    }
    memset(&g_particle_heap_mgr, 0, sizeof(HeapMgr));
    pool->slots.memory = (u8 *)pool + 0x21200;
}
#else
void opus_ovl_init_no_vram_clear(OpusPool *o);
#endif

#ifndef OPUS_RUNTIME_NO_SHUTDOWN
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
#endif

void opus_ovl_callback08_stub(void)
{
}

void opus_ovl_run_before(void)
{
    OpusPool *o = g_OpusPools[1];
    u16 startTime = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT timer register (HW MMIO) */

    if (o->packetBase != 0) {
        o->packetCursor = o->packetBase;
    } else {
        o->packetCursor = g_OpEffectPacketCursor;
    }
    opu_main_host(1, 0);
    if (o->packetBase == 0) {
        g_OpEffectPacketCursor = o->packetCursor;
    } else if (o->packetBase != o->packetCursor) {
        OPUS_RUNTIME_PRINT(g_msg_opus_packet_overflow);
        func_002EA328(1);
    }
    g_OpEffectRunBeforeTime = *(volatile u32 *)0x10000000 - startTime; /* volatile: EE T0_COUNT timer register (HW MMIO) */
}

void opus_ovl_run_after(void)
{
    OpusPool *o = g_OpusPools[1];
    u16 startTime = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT timer register (HW MMIO) */

    if (o->packetBase != 0) {
        o->packetCursor = o->packetBase;
    } else {
        o->packetCursor = g_OpEffectPacketCursor;
    }
    MsCopyCameraMatrix(g_OpCameraMatrix);
    MsCopyScreenMatrix(g_OpScreenMatrix);
    opu_main_host(1, 1);
    opp_main(1);
    if (o->packetBase == 0) {
        g_OpEffectPacketCursor = o->packetCursor;
    }
    if (g_OpDebugMode != 0) {
        g_OpEffectRunAfterTime = *(volatile u32 *)0x10000000 - startTime; /* volatile: EE T0_COUNT timer register (HW MMIO) */
        if (o->buffer != 0) {
            opd_heap_display_set_par(o->packetCursor - o->packetBase, o->packetSize, 1);
            opd_heap_display_set_par(opd_heap_seg_size_sum(o->heap), o->heapSize, 2);
        }
    }
}

void opus_ovl_callback3c_stub(void)
{
}

void opus_ovl_run_post(void)
{
    OpusPool *o = g_OpusPools[1];

    (void)*(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT timer register (HW MMIO) */
    if (o != 0) {
        if (o->packetBase == 0) {
            o->packetCursor = g_OpEffectPacketCursor;
        }
        opu_main_host(1, 2);
        if (o->packetBase == 0) {
            g_OpEffectPacketCursor = o->packetCursor;
        }
    }
}

void opus_ovl_part_start(ScriptSub *sub)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = sub->data.particle.config;
    BindParticleResources(&g_particle_heap_mgr, c);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    key = (sub->resourceIndex << 16) + sub->serial;
    for (i = 0; i < 64; i++) {
        if (g_particle_slot_keys[i] == key) {
            goto found; /* goto: search hit: skip free-slot scan and error path */
        }
    }
    for (i = 0; i < 64; i++) {
        if (g_particle_slot_keys[i] == 0) {
            goto alloc; /* goto: search hit: skip error path and free step */
        }
    }
    OPUS_RUNTIME_PRINT(g_msg_no_free_slot);
    func_002EA328(1);
found:
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_particle_slots[i]);
alloc:
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    g_particle_slot_keys[i] = key;
    {
        Slot80 **particle = &sub->work.particle;
        *particle = &g_particle_slots[i];
    }
    _pppStartPart(&g_particle_slots[i], 0x1000, PARTICLE_PART(sub->data.particle.config->parts, sub->data.particle.partIndex), 1);
}

int opus_ovl_part_run(ScriptSub *sub)
{
    Slot80 *s = sub->work.particle;
    HeapCfg *c = sub->data.particle.config;
    HeapMgr *m = &g_particle_heap_mgr;
    int r;

    g_PppCurrentHeapMgr = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, PARTICLE_STEP_CALLBACKS);
    if (r != 0) {
        g_PppCurrentHeapMgr = m;
        g_particle_slot_keys[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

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

void opus_ovl_callback64_stub(void)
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

#ifdef OPUS_RUNTIME_BOOTS
void opus_ovl_boot(int effectKey)
{
    OpDebugControls *hw = &g_OpDebugControls;
    OpusPool *pool = (OpusPool *)g_work_mem;
    Oef2Hdr *h;

    if (g_OpDebugMode == 0) {
        (&g_OpusHandlePool)->ovl = &g_effect_oef2;
    } else if (hw->resourceMask & OP_TEST_EXTRA) {
        (&g_OpusHandlePool)->ovl = hw->extra.header;
    } else {
        (&g_OpusHandlePool)->ovl = &g_effect_oef2;
    }
    h = (&g_OpusHandlePool)->ovl;
    op_oef2_set2(h);
#ifndef OPUS_RUNTIME_KEEPS_VRAM
    opus_ovl_init(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, pool, OPUS_RESIDENT_CAPACITY, 0, effectKey));
#else
    opus_ovl_init_no_vram_clear(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, pool, OPUS_RESIDENT_CAPACITY, 0, effectKey));
#endif
}
#endif

#ifdef OPUS_RUNTIME_BOOTS
/* Counterpart of op_part_fp_init for the particles of an overlay. Called through the pool callbacks, which return int;
 * the value is left open after the first test (compare OpusPoolCallbacks in ffx/types_op.h). */
int opus_ovl_part_init_slot(ScriptSub *sub)
{
    HeapCfg *c = sub->data.particle.config;
    int slot;

    BindParticleResources(&g_particle_heap_mgr, c);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    slot = opus_ovl_part_find_cfg(sub->data.particle.config);
    if (slot < 0) {
        return slot;
    }
    if (g_particle_cfgs[slot] == 0) {
        g_particle_cfgs[slot] = sub->data.particle.config;
        _pppInitData(sub->data.particle.config, g_particle_prop_ops_tbl[slot]);
    }
}
#endif

#undef OPUS_RUNTIME_PRINT
