#define V6_SHARED_POOL
#include "ffx/particle_step.h"
#include "shared/particle/particle_bindings.h"
#include "runtime.h"

#ifdef FFX_EFFECT_QUIET_RUNTIME
#define V6_RT0_PRINT(message) ((void)0)
#elif defined(FFX_EFFECT_JP_STDIO)
extern int printf(const char *, ...);
#define V6_RT0_PRINT printf
#else
#define V6_RT0_PRINT DebugPrintf
#endif

#ifdef V6_RT0_FN_INIT
extern OpusCallbacks V6_RT0_VT50;
#endif
#ifdef V6_RT0_FN_INIT_SLOT
extern T6_PrOps *V6_RT0_PR_OPS[];
#endif
extern PartPointers V6_RT0_PART_PTRS;
extern char V6_RT0_ERR_MEM[];
extern char V6_RT0_ERR_SLOT[];
extern HeapCfg *V6_RT0_CFGS[64];
extern HeapCfg *V6_RT0_SAVED_CFGS[64];
extern int V6_RT0_KEYS[64];
extern Slot80 V6_RT0_SLOTS[64];
extern HeapMgr V6_RT0_HEAP;
#ifdef V6_RT0_FN_BOOT
extern Oef2Hdr V6_RT0_OEF2_HDR;
extern u8 V6_RT0_OEF2_END[];

OpusPool *opu_init(int poolKind, u16 *entryPc, Oef2Hdr *effect, OpusPool *pool, int capacity, int unused, int effectKey);
#endif

void V6_RT0_FN_RESET(int a);

#ifdef V6_RT0_FN_INIT
void V6_RT0_FN_INIT(OpusPool *o)
{
    Slot80 *s;
    int i;

    op_vram_clear(0x3400, 0x800);
    if (g_OpDebugMode != 0) {
        HwRegs2008250 *hw = &g_OpDebugControls;

        if (hw->resourceMask & OP_TEST_EXTRA) {
            s16 saved = hw->resourceMask;

            hw->resourceMask = OP_TEST_EXTRA;
            opu_test_data_read(1);
            hw->resourceMask = saved;
        }
    }
    o->callbacks = &V6_RT0_VT50;
    s = V6_RT0_SLOTS;
    for (i = 0; i < 64; i++) {
        memset(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        V6_RT0_KEYS[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        V6_RT0_CFGS[i] = 0;
    }
    memset(&V6_RT0_HEAP, 0, sizeof(HeapMgr));
    o->slots.memory = (u8 *)o + 0x21200;
}
#elif defined(V6_RT0_FN_INIT_DECL)
void V6_RT0_FN_INIT_DECL(OpusPool *o);
#endif

#ifdef V6_RT0_FN_SHUTDOWN
void V6_RT0_FN_SHUTDOWN(void)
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

void V6_RT0_FN_NOOP1(void)
{
}

void V6_RT0_FN_STEP(void)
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
        V6_RT0_PRINT(V6_RT0_ERR_MEM);
        func_002EA328(1);
    }
    g_OpEffectRunBeforeTime = *(volatile u32 *)0x10000000 - startTime; /* volatile: EE T0_COUNT timer register (HW MMIO) */
}

void V6_RT0_FN_DRAW(void)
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

void V6_RT0_FN_NOOP2(void)
{
}

void V6_RT0_FN_POST(void)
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

void V6_RT0_FN_START(ScriptSub *o)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = o->data.particle.config;
    BindParticleResources(&V6_RT0_HEAP, c);
    g_PppCurrentHeapMgr = &V6_RT0_HEAP;
    key = (o->resourceIndex << 16) + o->serial;
    for (i = 0; i < 64; i++) {
        if (V6_RT0_KEYS[i] == key) {
            goto found; /* goto: search hit: skip free-slot scan and error path */
        }
    }
    for (i = 0; i < 64; i++) {
        if (V6_RT0_KEYS[i] == 0) {
            goto alloc; /* goto: search hit: skip error path and free step */
        }
    }
    V6_RT0_PRINT(V6_RT0_ERR_SLOT);
    func_002EA328(1);
found:
    g_PppCurrentHeapMgr = &V6_RT0_HEAP;
    _pppAllFreePObject(&V6_RT0_SLOTS[i]);
alloc:
    g_PppCurrentHeapMgr = &V6_RT0_HEAP;
    V6_RT0_KEYS[i] = key;
    {
        Slot80 **particle = &o->work.particle;
        *particle = &V6_RT0_SLOTS[i];
    }
    _pppStartPart(&V6_RT0_SLOTS[i], 0x1000, PARTICLE_PART(o->data.particle.config->parts, o->data.particle.partIndex), 1);
}

int V6_RT0_FN_RUN(ScriptSub *o)
{
    Slot80 *s = o->work.particle;
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &V6_RT0_HEAP;
    int r;

    g_PppCurrentHeapMgr = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, PARTICLE_STEP_CALLBACKS);
    if (r != 0) {
        g_PppCurrentHeapMgr = m;
        V6_RT0_KEYS[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

void V6_RT0_FN_PUSH(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        V6_RT0_SAVED_CFGS[i] = V6_RT0_CFGS[i];
    }
    V6_RT0_FN_RESET(0);
}

void V6_RT0_FN_POP(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        V6_RT0_CFGS[i] = V6_RT0_SAVED_CFGS[i];
    }
}

void V6_RT0_FN_RESET(int a)
{
    int i;
    int j;

    g_PppCurrentHeapMgr = &V6_RT0_HEAP;
    for (i = 63; i >= 0; i--) {
        V6_RT0_CFGS[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (V6_RT0_KEYS[j] != 0) {
            V6_RT0_KEYS[j] = 0;
            g_PppCurrentHeapMgr = &V6_RT0_HEAP;
            _pppAllFreePObject(&V6_RT0_SLOTS[j]);
        }
    }
}

int V6_RT0_FN_STOP(ScriptSub *o)
{
    if (o->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &o->work.particle;
        Slot80 *s = *particle;
        if (s != 0) {
            HeapMgr *m = &V6_RT0_HEAP;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            V6_RT0_KEYS[s->slotIndex] = 0;
            *particle = 0;
            o->drawSelector = 0;
        }
    }
    NO_RESULT;
}

void V6_RT0_FN_UNLOAD(Oef2Hdr *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->cnt[8]; i++) {
        p = op_oef2_a_get(res, OEF2_TABLE_PARTICLES, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (V6_RT0_CFGS[j] == p) {
                    V6_RT0_CFGS[j] = 0;
                }
            }
        }
    }
}

void V6_RT0_FN_INIT_HEAP(OpusPool *o)
{
    HeapMgr *m = &V6_RT0_HEAP;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->buffer, o->bufferSize);
        if (g_OpDebugMode != 0) {
            op_heap_display_set_heap(m, 0x8003);
        }
    }
}

void V6_RT0_FN_BIND(ScriptWork *work, void *context)
{
    bindPartData(&V6_RT0_PART_PTRS, work, context);
}

void V6_RT0_FN_NOOP3(void)
{
}

int V6_RT0_FN_FIND_CFG(void *target)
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

#ifdef V6_RT0_FN_BOOT
void V6_RT0_FN_BOOT(int effectKey)
{
    HwRegs2008250 *hw = &g_OpDebugControls;
    OpusPool *pool = (OpusPool *)V6_RT0_OEF2_END;
    Oef2Hdr *h;

    if (g_OpDebugMode == 0) {
        (&g_OpusHandlePool)->ovl = &V6_RT0_OEF2_HDR;
    } else if (hw->resourceMask & OP_TEST_EXTRA) {
        (&g_OpusHandlePool)->ovl = hw->extra.header;
    } else {
        (&g_OpusHandlePool)->ovl = &V6_RT0_OEF2_HDR;
    }
    h = (&g_OpusHandlePool)->ovl;
    op_oef2_set2(h);
#ifdef V6_RT0_FN_INIT
    V6_RT0_FN_INIT(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, pool, OPUS_RESIDENT_CAPACITY, 0, effectKey));
#else
    V6_RT0_FN_INIT_DECL(opu_init(1, op_oef2_a_get(h, OEF2_TABLE_SCRIPTS, 0), h, pool, OPUS_RESIDENT_CAPACITY, 0, effectKey));
#endif
}
#endif

#ifdef V6_RT0_FN_INIT_SLOT
/* Counterpart of op_part_fp_init for the particles of an overlay. Called through the pool callbacks, which return int;
 * the value is left open after the first test (compare OpusPoolCallbacks in ffx/types_op.h). */
int V6_RT0_FN_INIT_SLOT(ScriptSub *o)
{
    HeapCfg *c = o->data.particle.config;
    int slot;

    BindParticleResources(&V6_RT0_HEAP, c);
    g_PppCurrentHeapMgr = &V6_RT0_HEAP;
    slot = V6_RT0_FN_FIND_CFG(o->data.particle.config);
    if (slot < 0) {
        return slot;
    }
    if (V6_RT0_CFGS[slot] == 0) {
        V6_RT0_CFGS[slot] = o->data.particle.config;
        _pppInitData(o->data.particle.config, V6_RT0_PR_OPS[slot]);
    }
}
#endif

#undef V6_RT0_PRINT
