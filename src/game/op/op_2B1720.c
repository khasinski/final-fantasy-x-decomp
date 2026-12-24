/* tu_326 0x2b1720-0x2b1e08: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: wrappers (see w10.h). */
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

void op_effect_init(int unused)
{
    Slot80 *s = g_OpPartSlots;
    int i;

    g_OpusResidentStorage.header.pool.callbacks = &g_OpusCallbacks;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        memset(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        g_OpPartSlotKeys[i] = 0;
    }
    pppInitEnv(&g_OpPartHeapMgr, 0, g_OpPartHeapBuf, 0x80000);
}

void op_debug_reset(void)
{
    D_007649A1 = 0;
}

void op_effect_callback08_stub(void) {
}

extern s16 g_OpEffectRunBeforeTime;

#define EE_T0_COUNT (*(volatile u32 *)0x10000000) /* volatile: EE T0_COUNT (HW MMIO) */

void op_effect_run_before(void)
{
    u16 t0 = EE_T0_COUNT;
    HwRegs2008250 *v = &g_OpDebugControls;
    OpusPool *o;

    if (g_OpDebugMode != 0 && v->b2 != 0) {
        func_002B4280(v->h42 << 8);
    }
    o = g_OpusPools[0];
    if (o->packetBase != 0) {
        o->packetCursor = o->packetBase;
        g_OpEffectPacketEnd = 0;
    } else {
        o->packetCursor = g_OpEffectPacketCursor;
        g_OpEffectPacketEnd = g_OpEffectPacketBufPtr + 0xF0000;
    }
    opu_main_host(0, 0);
    if (o->packetBase == 0) {
        g_OpEffectPacketCursor = o->packetCursor;
    }
    {
        volatile u32 *t0p = &EE_T0_COUNT; /* volatile: EE T0_COUNT (HW MMIO) */
        g_OpEffectPacketEnd = 0;
        g_OpEffectRunBeforeTime = *t0p - t0;
    }
}

extern u8 g_OpCameraMatrix[];
extern u8 g_OpScreenMatrix[];
extern s16 g_OpEffectRunAfterTime;

void op_effect_run_after(void)
{
    u16 t0 = EE_T0_COUNT;
    HwRegs2008250 *v;
    OpusPool *o;

    op_oef2_tex_clut_cue_loop();
    op_oef2_tex_clut_ovl_trans(0xFFFFFFFF);
    op_oef2_sound_cue_loop();
    v = &g_OpDebugControls;
    if (g_OpDebugMode != 0 && v->b2 != 0) {
        func_002B4280(v->h42 << 8);
    }
    o = g_OpusPools[0];
    if (o->packetBase == 0) {
        o->packetCursor = g_OpEffectPacketCursor;
        g_OpEffectPacketEnd = g_OpEffectPacketBufPtr + 0xF0000;
    }
    MsCopyCameraMatrix(g_OpCameraMatrix);
    MsCopyScreenMatrix(g_OpScreenMatrix);
    opu_main_host(0, 1);
    opp_main(0);
    o = g_OpusPools[0];
    if (o->packetBase == 0) {
        g_OpEffectPacketCursor = o->packetCursor;
    }
    {
        volatile u32 *t0p = (volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
        g_OpEffectPacketEnd = 0;
        g_OpEffectRunAfterTime = *t0p - t0;
    }
}

void op_effect_callback3c_stub(void) {
}

void opu_run_battle_host(void)
{
    OpusPool *o = g_OpusPools[0];

    if (o->packetBase == 0) {
        o->packetCursor = g_OpEffectPacketCursor;
        g_OpEffectPacketEnd = g_OpEffectPacketBufPtr + 0xF0000;
    }
    opu_main_host(0, 2);
    if (o->packetBase == 0) {
        g_OpEffectPacketCursor = o->packetCursor;
    }
    g_OpEffectPacketEnd = 0;
}

void op_part_fp_init(ScriptSub *o)
{
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &g_OpPartHeapMgr;

    m->res = DISC_PTR(struct T6_LtRes, c->res);
    m->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), c->tbl);
    m->grp = DISC_PTR(struct T6_LtGrp, c->grp);
    g_PppCurrentHeapMgr = m;
    if (op_part_init_check(c) == 0) {
        _pppInitData(c, g_pppPropOps);
    }
}

extern char g_OpPartAllUsedMsg[];
void op_part_init(ScriptSub *o)
{
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &g_OpPartHeapMgr;
    s16 i;
    int key;

    m->res = DISC_PTR(struct T6_LtRes, c->res);
    m->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), c->tbl);
    m->grp = DISC_PTR(struct T6_LtGrp, c->grp);
    g_PppCurrentHeapMgr = m;
    key = (o->resourceIndex << 16) + o->serial;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        if (g_OpPartSlotKeys[i] == key) {
            g_PppCurrentHeapMgr = &g_OpPartHeapMgr;
            _pppAllFreePObject(&g_OpPartSlots[i]);
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        if (g_OpPartSlotKeys[i] == 0) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    DebugPrintf(g_OpPartAllUsedMsg);
    func_002EA328(1);
found:
    g_PppCurrentHeapMgr = &g_OpPartHeapMgr;
    g_OpPartSlotKeys[i] = key;
    {
        Slot80 **particle = &o->work.particle;
        *particle = &g_OpPartSlots[i];
    }
    _pppStartPart(&g_OpPartSlots[i], 0x1000, DISC_PTR(PppPdt, DISC_PTR(DISC_WORD(PppPdt), o->data.particle.config->parts)[o->data.particle.partIndex]), 1);
}

int op_part_run(ScriptSub *o)
{
    Slot80 *s = o->work.particle;
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &g_OpPartHeapMgr;
    int r;

    g_PppCurrentHeapMgr = m;
    m->res = DISC_PTR(struct T6_LtRes, c->res);
    m->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), c->tbl);
    m->grp = DISC_PTR(struct T6_LtGrp, c->grp);
    r = _pppRunPart(s, 0x30);
    if (r != 0) {
        g_PppCurrentHeapMgr = m;
        g_OpPartSlotKeys[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

void op_part_callback4c_stub(void) {
}

void opu_free_all_pobjects(int unused)
{
    int i;

    g_PppCurrentHeapMgr = &g_OpPartHeapMgr;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        if (g_OpPartSlotKeys[i] != 0) {
            g_OpPartSlotKeys[i] = 0;
            g_PppCurrentHeapMgr = &g_OpPartHeapMgr;
            _pppAllFreePObject(&g_OpPartSlots[i]);
        }
    }
}

void op_part_free(ScriptSub *sub)
{
    if (sub->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &sub->work.particle;
        Slot80 *slot = *particle;
        if (slot != 0) {
            /* DEBT(FAKE): split the g_PppCurrentHeapMgr store to put its high half
             * in the branch delay slot before loading the manager address. */
            u32 hi = 0x006A0000;
            HeapMgr *manager;
            Slot80 *arg;

            __asm__(""); /* DEBT(ORDER): load the store base first */
            manager = &g_OpPartHeapMgr;
            __asm__(""); /* DEBT(ORDER): complete the manager address before a0 */
            arg = slot;
            __asm__ volatile("" : "+r"(arg)); /* DEBT(ORDER): keep the store in the call delay slot */
#if defined(_R5900) || defined(__R5900__)
            *(HeapMgr **)(hi + 0x3924) = manager;
#else
            g_PppCurrentHeapMgr = manager;
#endif
            _pppAllFreePObject(arg);
            *particle = 0;
            g_OpPartSlotKeys[slot->slotIndex] = 0;
            sub->drawSelector = 0;
        }
    }
}

void opus_callback_nop(void) {
}
