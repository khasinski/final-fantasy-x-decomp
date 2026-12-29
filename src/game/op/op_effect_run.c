/* tu_326 0x2b1720-0x2b1e08: low; ~op (config/tu_map.tsv) */
/* Runs the resident effect scripts and their particles. The run functions lend the packet buffer to script pool 0 and
 * call its interpreter opu_main_host for one of its three lists; the second one also advances the texture and sound
 * cue queues first, copies the current camera matrices and draws. The particle functions start, step and free the ppp
 * particle systems of scripts in 256 slots that share one heap. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_slot.h"
#include "ffx/particle_step.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

#define OP_PARTICLE_HEAP_SIZE 0x80000
#define OP_EFFECT_PACKET_SIZE 0xF0000 /* the shared packet buffer at g_OpEffectPacketBufPtr */

#ifndef FFX_PARTIAL_EE
/* op_effect_init supplies exactly this many bytes to pppInitEnv.
 * The three script passes use the same end pointer for shared packets.
 * Storage beyond that limit belongs to neither of these definitions. */
u8 g_OpPartHeapBuf[OP_PARTICLE_HEAP_SIZE] PAL_DATA("op_particle_heap") __attribute__((aligned(16))) = { 0 };
u8 g_OpEffectPacketBuf[OP_EFFECT_PACKET_SIZE] PAL_DATA("op_effect_packets") __attribute__((aligned(16))) = { 0 };
#endif

/* Clears the slots of the particle systems and the heap they share. */
void op_effect_init(int unused)
{
    Slot80 *slot = g_OpPartSlots;
    int i;

    g_OpusResidentStorage.header.pool.callbacks = &g_OpusCallbacks;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        memset(slot, 0, sizeof(Slot80));
        slot->slotIndex = i;
        slot++;
        g_OpPartSlotKeys[i] = 0;
    }
    pppInitEnv(&g_OpPartHeapMgr, 0, g_OpPartHeapBuf, OP_PARTICLE_HEAP_SIZE);
}

void op_debug_reset(void)
{
    D_007649A1 = 0;
}

void op_effect_callback08_stub(void) {
}

extern s16 g_OpEffectRunBeforeTime;

void op_effect_run_before(void)
{
    u16 startTime = EE_T0_COUNT;
    OpDebugControls *debug = &g_OpDebugControls;
    OpusPool *pool;

    if (g_OpDebugMode != 0 && debug->textEnabled != 0) {
        func_002B4280(debug->textBlock << 8);
    }
    pool = g_OpusPools[0];
    if (pool->packetBase != 0) {
        pool->packetCursor = pool->packetBase;
        g_OpEffectPacketEnd = 0;
    } else {
        pool->packetCursor = g_OpEffectPacketCursor;
        g_OpEffectPacketEnd = g_OpEffectPacketBufPtr + OP_EFFECT_PACKET_SIZE;
    }
    opu_main_host(0, 0);
    if (pool->packetBase == 0) {
        g_OpEffectPacketCursor = pool->packetCursor;
    }
    g_OpEffectPacketEnd = 0;
    g_OpEffectRunBeforeTime = EE_T0_COUNT - startTime;
}

extern u8 g_OpCameraMatrix[];
extern u8 g_OpScreenMatrix[];
extern s16 g_OpEffectRunAfterTime;

void op_effect_run_after(void)
{
    u16 startTime = EE_T0_COUNT;
    OpDebugControls *debug;
    OpusPool *pool;

    op_oef2_tex_clut_cue_loop();
    op_oef2_tex_clut_ovl_trans(0xFFFFFFFF);
    op_oef2_sound_cue_loop();
    debug = &g_OpDebugControls;
    if (g_OpDebugMode != 0 && debug->textEnabled != 0) {
        func_002B4280(debug->textBlock << 8);
    }
    pool = g_OpusPools[0];
    if (pool->packetBase == 0) {
        pool->packetCursor = g_OpEffectPacketCursor;
        g_OpEffectPacketEnd = g_OpEffectPacketBufPtr + OP_EFFECT_PACKET_SIZE;
    }
    MsCopyCameraMatrix(g_OpCameraMatrix);
    MsCopyScreenMatrix(g_OpScreenMatrix);
    opu_main_host(0, 1);
    opp_main(0);
    pool = g_OpusPools[0];
    if (pool->packetBase == 0) {
        g_OpEffectPacketCursor = pool->packetCursor;
    }
    g_OpEffectPacketEnd = 0;
    g_OpEffectRunAfterTime = EE_T0_COUNT - startTime;
}

void op_effect_callback3c_stub(void) {
}

void opu_run_battle_host(void)
{
    OpusPool *pool = g_OpusPools[0];

    if (pool->packetBase == 0) {
        pool->packetCursor = g_OpEffectPacketCursor;
        g_OpEffectPacketEnd = g_OpEffectPacketBufPtr + OP_EFFECT_PACKET_SIZE;
    }
    opu_main_host(0, 2);
    if (pool->packetBase == 0) {
        g_OpEffectPacketCursor = pool->packetCursor;
    }
    g_OpEffectPacketEnd = 0;
}

/* The models, shapes and groups that the particle programs of this file refer to by number. */
static inline void set_particle_resources(HeapMgr *manager, const HeapCfg *config)
{
    manager->res = DISC_PTR(struct T6_LtRes, config->res);
    manager->tbl = DISC_PTR(DISC_WORD(ShapeAnimation), config->tbl);
    manager->grp = DISC_PTR(struct T6_LtGrp, config->grp);
}

void op_part_fp_init(ScriptSub *sub)
{
    HeapCfg *config = sub->data.particle.config;
    HeapMgr *manager = &g_OpPartHeapMgr;

    set_particle_resources(manager, config);
    g_PppCurrentHeapMgr = manager;
    if (op_part_init_check(config) == 0) {
        _pppInitData(config, g_pppPropOps);
    }
}

extern char g_OpPartAllUsedMsg[];
/* Starts the particle system of a slot of a script. A system that the same slot has started before is freed first. */
void op_part_init(ScriptSub *sub)
{
    HeapCfg *config = sub->data.particle.config;
    HeapMgr *manager = &g_OpPartHeapMgr;
    s16 i;
    int key;

    set_particle_resources(manager, config);
    g_PppCurrentHeapMgr = manager;
    key = (sub->resourceIndex << 16) + sub->serial;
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
    OpDebugPrintf(g_OpPartAllUsedMsg);
    func_002EA328(1);
found:
    g_PppCurrentHeapMgr = &g_OpPartHeapMgr;
    g_OpPartSlotKeys[i] = key;
    {
        Slot80 **particle = &sub->work.particle;
        *particle = &g_OpPartSlots[i];
    }
    _pppStartPart(&g_OpPartSlots[i], 0x1000, PARTICLE_PART(sub->data.particle.config->parts, sub->data.particle.partIndex), 1);
}

/* One step of the particle system. Frees it and returns nonzero when it has ended. */
int op_part_run(ScriptSub *sub)
{
    Slot80 *slot = sub->work.particle;
    HeapCfg *config = sub->data.particle.config;
    HeapMgr *manager = &g_OpPartHeapMgr;
    int finished;

    g_PppCurrentHeapMgr = manager;
    set_particle_resources(manager, config);
    finished = _pppRunPart(slot, PARTICLE_STEP_CALLBACKS);
    if (finished != 0) {
        g_PppCurrentHeapMgr = manager;
        g_OpPartSlotKeys[slot->slotIndex] = 0;
        _pppAllFreePObject(slot);
    }
    return finished;
}

void op_part_save_data_stub(void) {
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

int op_part_free(ScriptSub *sub)
{
    if (sub->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &sub->work.particle;
        Slot80 *slot = *particle;
        if (slot != 0) {
            g_PppCurrentHeapMgr = &g_OpPartHeapMgr;
            _pppAllFreePObject(slot);
            *particle = 0;
            g_OpPartSlotKeys[slot->slotIndex] = 0;
            sub->drawSelector = 0;
        }
    }
    NO_RESULT;
}

void opus_callback_nop(void) {
}

#ifndef FFX_PARTIAL_EE
/* Overlay dispatch passes an effect ID to the resident stubs too.
 * The resident code ignores it and leaves some results unspecified. */
#define OP_NOP { .withoutResult = opus_callback_nop }
OpusCallbacks g_OpusCallbacks PAL_DATA("opus_callbacks") = {
    .effect = {
        .start = (int (*)(int))op_effect_init,
        .release = (int (*)(int))op_debug_reset,
        .callback08 = { .withoutResult = op_effect_callback08_stub },
        .beforeCamera = (void (*)(int))op_effect_run_before,
        .drawPass = (void (*)(int))op_effect_run_after,
        .callbacks14 = { OP_NOP, OP_NOP },
        .callbacks20 = {
            OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP,
            { .withoutResult = op_effect_callback3c_stub }
        }
    },
    .pool = {
        .prepareParticle = op_part_fp_init,
        .startParticle = (int (*)(ScriptSub *))op_part_init,
        .runParticle = op_part_run,
        .saveParticleData = (void (*)(int))op_part_save_data_stub,
        .releaseParticles = (int (*)(int))opu_free_all_pobjects,
        .releaseSub = (void (*)(ScriptSub *))op_part_free
    },
    .timed = (OpTimedHandler)opu_run_battle_host
};
#undef OP_NOP
#endif

#ifndef FFX_PARTIAL_EE
/* The draw pass copies four quadwords from each battle matrix. */
u8 g_OpCameraMatrix[4 * sizeof(Vec4)] PAL_DATA("op_camera_matrix") __attribute__((aligned(16))) = { 0 };
u8 g_OpScreenMatrix[4 * sizeof(Vec4)] PAL_DATA("op_screen_matrix") __attribute__((aligned(16))) = { 0 };
#endif
