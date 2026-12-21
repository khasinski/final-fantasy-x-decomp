/* tu_326 0x2b1720-0x2b1e08: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: wrappers (see w10.h). */
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

int op_effect_init(int unused)
{
    Slot80 *s = D_006EACB0;
    int i;

    D_00764A30.header.pool.callbacks = &D_003737A0;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        func_002EF0D0(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        D_006EA8B0[i] = 0;
    }
    pppInitEnv(&D_006F2CB0, 0, D_00373820, 0x80000);
}

void op_debug_reset(void)
{
    D_007649A1 = 0;
}

void func_002B17C8(void) {
}

extern s16 D_00551C98;

#define EE_T0_COUNT (*(volatile u32 *)0x10000000) /* volatile: EE T0_COUNT (HW MMIO) */

void op_effect_run_before(void)
{
    u16 t0 = EE_T0_COUNT;
    HwRegs2008250 *v = &D_2008250;
    OpusPool *o;

    if (D_007649A0 != 0 && v->b2 != 0) {
        func_002B4280(v->h42 << 8);
    }
    o = D_0054D5E8[0];
    if (o->packetBase != 0) {
        o->packetCursor = o->packetBase;
        D_003F3948 = 0;
    } else {
        o->packetCursor = D_003F3944;
        D_003F3948 = D_003F3940 + 0xF0000;
    }
    opu_main_host(0, 0);
    if (o->packetBase == 0) {
        D_003F3944 = o->packetCursor;
    }
    {
        volatile u32 *t0p = &EE_T0_COUNT; /* volatile: EE T0_COUNT (HW MMIO) */
        D_003F3948 = 0;
        D_00551C98 = *t0p - t0;
    }
}

extern u8 D_004F3FD0[];
extern u8 D_004F4010[];
extern s16 D_00551CA0;

void op_effect_run_after(void)
{
    u16 t0 = EE_T0_COUNT;
    HwRegs2008250 *v;
    OpusPool *o;

    op_oef2_tex_clut_cue_loop();
    op_oef2_tex_clut_ovl_trans(0xFFFFFFFF);
    op_oef2_sound_cue_loop();
    v = &D_2008250;
    if (D_007649A0 != 0 && v->b2 != 0) {
        func_002B4280(v->h42 << 8);
    }
    o = D_0054D5E8[0];
    if (o->packetBase == 0) {
        o->packetCursor = D_003F3944;
        D_003F3948 = D_003F3940 + 0xF0000;
    }
    MsCopyCameraMatrix(D_004F3FD0);
    MsCopyScreenMatrix(D_004F4010);
    opu_main_host(0, 1);
    opp_main(0);
    o = D_0054D5E8[0];
    if (o->packetBase == 0) {
        D_003F3944 = o->packetCursor;
    }
    {
        volatile u32 *t0p = (volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
        D_003F3948 = 0;
        D_00551CA0 = *t0p - t0;
    }
}

void func_002B19C0(void) {
}

void opu_run_battle_host(void)
{
    OpusPool *o = D_0054D5E8[0];

    if (o->packetBase == 0) {
        o->packetCursor = D_003F3944;
        D_003F3948 = D_003F3940 + 0xF0000;
    }
    opu_main_host(0, 2);
    if (o->packetBase == 0) {
        D_003F3944 = o->packetCursor;
    }
    D_003F3948 = 0;
}

void op_part_fp_init(ScriptSub *o)
{
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &D_006F2CB0;

    m->res = c->res;
    m->tbl = c->tbl;
    m->grp = c->grp;
    D_006A3924 = m;
    if (op_part_init_check(c) == 0) {
        _pppInitData(c, D_0036F210);
    }
}

extern char D_00575AF0[];
int op_part_init(ScriptSub *o)
{
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &D_006F2CB0;
    s16 i;
    int key;

    m->res = c->res;
    m->tbl = c->tbl;
    m->grp = c->grp;
    D_006A3924 = m;
    key = (o->resourceIndex << 16) + o->serial;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        if (D_006EA8B0[i] == key) {
            D_006A3924 = &D_006F2CB0;
            _pppAllFreePObject(&D_006EACB0[i]);
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        if (D_006EA8B0[i] == 0) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    func_00120108(D_00575AF0);
    func_002EA328(1);
found:
    D_006A3924 = &D_006F2CB0;
    D_006EA8B0[i] = key;
    {
        Slot80 **particle = &o->work.particle;
        *particle = &D_006EACB0[i];
    }
    _pppStartPart(&D_006EACB0[i], 0x1000, o->data.particle.config->parts[o->data.particle.partIndex], 1);
}

int op_part_run(ScriptSub *o)
{
    Slot80 *s = o->work.particle;
    HeapCfg *c = o->data.particle.config;
    HeapMgr *m = &D_006F2CB0;
    int r;

    D_006A3924 = m;
    m->res = c->res;
    m->tbl = c->tbl;
    m->grp = c->grp;
    r = _pppRunPart(s, 0x30);
    if (r != 0) {
        D_006A3924 = m;
        D_006EA8B0[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

void func_002B1CF0(void) {
}

int opu_free_all_pobjects(int unused)
{
    int i;

    D_006A3924 = &D_006F2CB0;
    for (i = 0; i < OP_PARTICLE_SLOTS; i++) {
        if (D_006EA8B0[i] != 0) {
            D_006EA8B0[i] = 0;
            D_006A3924 = &D_006F2CB0;
            _pppAllFreePObject(&D_006EACB0[i]);
        }
    }
}

void op_part_free(ScriptSub *sub)
{
    if (sub->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &sub->work.particle;
        Slot80 *slot = *particle;
        if (slot != 0) {
            /* DEBT(FAKE): split the D_006A3924 store to put its high half
             * in the branch delay slot before loading the manager address. */
            u32 hi = 0x006A0000;
            HeapMgr *manager;
            Slot80 *arg;

            __asm__(""); /* DEBT(ORDER): load the store base first */
            manager = &D_006F2CB0;
            __asm__(""); /* DEBT(ORDER): complete the manager address before a0 */
            arg = slot;
            __asm__ volatile("" : "+r"(arg)); /* DEBT(ORDER): keep the store in the call delay slot */
            *(HeapMgr **)(hi + 0x3924) = manager;
            _pppAllFreePObject(arg);
            *particle = 0;
            D_006EA8B0[slot->slotIndex] = 0;
            sub->drawSelector = 0;
        }
    }
}

void func_002B1E00(void) {
}
