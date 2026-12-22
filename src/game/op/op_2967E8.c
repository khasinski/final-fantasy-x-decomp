/* tu_316 0x2967e8-0x29a8a8: medium; ~op (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#define opus_osu_init _hdr_opus_osu_init
#define opu_code_name_print _hdr_opu_code_name_print
#define opus_clip_off_all_in_battle _hdr_opus_clip_off_all_in_battle
#define op_et_bind_default_water _hdr_op_et_bind_default_water
#include "common.h"
#include "ffx/mdc_model.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_vector.h" /* needed by t6.h */
#include "ffx/particle_tables.h"
#include "ffx/op_sif_ext.h"
#include "ffx/particle_work_ext.h"
#include "ffx/sif_rpc.h"
#undef opus_osu_init
#undef opu_code_name_print
#undef opus_clip_off_all_in_battle
#undef op_et_bind_default_water

u8 *MsGetTargetRandomList(int id, int *cnt, int mode);
u8 *MsGetTargetList(int id, int *cnt);

extern s8 g_OpuEtInitBusy;
extern u16 g_OpuEtDummyEntryPc[];
extern char g_OpuEtHeapBuf[];
extern char g_OpEtMonsterInitExistFmt[];
extern char g_OpEtMonsterInitEffectFmt[];
extern char g_OpEtMonsterInitEffectExistFmt[];
extern char g_OpusCheckChrStatusEnNoChrMsg[];
extern char g_OpEtBind2OnFmt[];
extern u8 g_OpEtBindEffOff;

OpusPool *opu_init(int poolKind, u16 *entryPc, struct Oef2Hdr *effect, OpusPool *obj, int capacity, int unused, int effectKey);
void *op_heap_init(void *buf, int size);
int op_et_monster_add(struct Oef2Hdr *h);
int opus_check_chr_status_en(OpCharacterRemap *remap);
void opus_change_chr_status_en(void);
void opus_change_osu_en_by_chr_status(OpusPool *o);
void op_et_eff_init_all(void);
void opus_change_eff_status_en(void);
void opus_free_eff_status(int key);
void func_002EA328(int);

extern char g_OpuCodeNameVpEnCenterMsg[];
extern char g_OpuCodeNameVpEnAllMsg[];
extern char g_OpuCodeNameVpEnBaseMsg[];
extern char g_OpuCodeNameVpEnAllExMsg[];
extern char g_OpuCodeNameEnMoveOnMsg[];
extern char g_OpuCodeNameEnMoveOffMsg[];
extern char g_OpuCodeNameEnMoveBaseMsg[];
extern char g_OpuCodeNameMoveNormalTargetMsg[];
extern char g_OpuCodeNameMoveNormalBaseMsg[];
extern char g_OpuCodeNameREnNormalMsg[];
extern char g_OpuCodeNameREnAllGwMsg[];
extern char g_OpuCodeNameREnBaseGwMsg[];
extern char g_OpuCodeNameVpYGroundMsg[];
extern char g_OpuCodeNameVpYFlyMsg[];
extern char g_OpuCodeNameVpMapCenterMsg[];
extern char g_OpuCodeNamePyBleGroundMsg[];
extern char g_OpuCodeNamePyBgeGroundMsg[];
extern char g_OpuCodeNameEffectMsg[];
extern char g_OpuCodeNameEnNoMoveJMsg[];
extern char g_OpuCodeNameEnNoJumpJMsg[];
extern char g_OpuCodeNameSloopDamagecMsg[];
extern char g_OpuCodeNameDamageMsg[];
extern char g_OpuCodeNameDeathMsg[];
extern char g_OpuCodeNamePrimOvlAreaMsg[];
extern char g_OpuCodeNamePrimOvlAreaOffMsg[];
extern char g_OpuCodeNamePartCharaScaleMsg[];
extern char g_OpuCodeNameMotionIdleMsg[];
extern char g_OpuCodeNameMotionIdleDeathMsg[];

void opu_code_name_print(void *thread, u16 *pc)
{
    int low;
    int mid;
    int hi;
    HwRegs2008250 *hw = &D_2008250;

    if (0 && &thread) { /* DEBT(ORDER): Taking the argument address keeps the original stack frame. */
    }
    if (g_OpDebugMode != 0 && hw->b0A != 0) {
        u16 v = *pc;
        mid = v & 0xE00;
        low = v & 0x1FF;
        hi = (s16)(v & 0xF000);
        switch (low) {
        case 0x5F:
            switch (hi) {
            case 0x1000:
                DebugPrintf(g_OpuCodeNameVpEnCenterMsg);
                return;
            case 0x2000:
                DebugPrintf(g_OpuCodeNameVpEnAllMsg);
                return;
            case 0x3000:
                DebugPrintf(g_OpuCodeNameVpEnBaseMsg);
                return;
            case 0x5000:
                DebugPrintf(g_OpuCodeNameVpEnAllExMsg);
                return;
            }
        case 0x48:
            switch (hi) {
            case 0x3000:
                DebugPrintf(g_OpuCodeNameEnMoveOnMsg);
                return;
            case 0x4000:
                DebugPrintf(g_OpuCodeNameEnMoveOffMsg);
                return;
            case 0x5000:
                DebugPrintf(g_OpuCodeNameEnMoveBaseMsg);
                return;
            case 0x6000:
                DebugPrintf(g_OpuCodeNameMoveNormalTargetMsg);
                return;
            case 0x7000:
                DebugPrintf(g_OpuCodeNameMoveNormalBaseMsg);
                return;
            }
        case 0x72:
            switch (hi) {
            case 0x3000:
                DebugPrintf(g_OpuCodeNameREnNormalMsg);
                return;
            case 0x4000:
                DebugPrintf(g_OpuCodeNameREnAllGwMsg);
                return;
            case 0x6000:
                DebugPrintf(g_OpuCodeNameREnBaseGwMsg);
                return;
            }
        case 0x8C:
            switch (hi) {
            case 0x0000:
                DebugPrintf(g_OpuCodeNameVpYGroundMsg);
                return;
            case 0x4000:
                DebugPrintf(g_OpuCodeNameVpYFlyMsg);
                return;
            case 0x6000:
                DebugPrintf(g_OpuCodeNameVpMapCenterMsg);
                return;
            }
        case 0x8E:
            switch (hi) {
            case 0x0000:
                DebugPrintf(g_OpuCodeNamePyBleGroundMsg);
                return;
            case 0x1000:
                DebugPrintf(g_OpuCodeNamePyBgeGroundMsg);
                return;
            }
        case 0xA1:
            switch (hi) {
            case 0x1000:
            case 0x2000:
                DebugPrintf(g_OpuCodeNameEffectMsg);
                return;
            case 0x3000:
                DebugPrintf(g_OpuCodeNameEnNoMoveJMsg);
                return;
            case 0x4000:
                DebugPrintf(g_OpuCodeNameEnNoJumpJMsg);
                return;
            }
        case 0x1E:
            if (mid == 0x200) {
                DebugPrintf(g_OpuCodeNameSloopDamagecMsg);
                return;
            }
        case 0x22:
        case 0x97:
            DebugPrintf(g_OpuCodeNameDamageMsg);
            return;
        case 0x35:
            DebugPrintf(g_OpuCodeNameDeathMsg);
            return;
        case 0x4F:
            switch (hi) {
            case 0x0000:
                DebugPrintf(g_OpuCodeNamePrimOvlAreaMsg);
                return;
            case 0x1000:
                DebugPrintf(g_OpuCodeNamePrimOvlAreaOffMsg);
                return;
            }
        case 0xDC:
            switch (hi) {
            case 0x1000:
                DebugPrintf(g_OpuCodeNamePartCharaScaleMsg);
                return;
            }
        case 0x41:
            switch (hi) {
            case 0x1000:
                DebugPrintf(g_OpuCodeNameMotionIdleMsg);
                return;
            case 0x2000:
                DebugPrintf(g_OpuCodeNameMotionIdleDeathMsg);
                return;
            }
        }
    }
}

#include "vu0.h"
extern int g_OpuLastEffectKey;
extern int g_OpuKind1EffectKey;
extern char g_OpuInitFmt[];
extern ScriptSub *g_OpuCurrentScriptSub;
s32 opus_osu_init(ScriptSub *sub);
void opus_osu_init_group(u16 a, u16 b);
void DebugPrintf(char *fmt, ...);

OpusPool *opu_init(int poolKind, u16 *entryPc, struct Oef2Hdr *effect, OpusPool *obj, int capacity, int unused, int effectKey)
{
    u16 kind = poolKind;
    u16 n = capacity;
    /* DEBT(FAKE): reproduce the handwritten four-list clear with explicit MMI stores, trapping increments and two nops per iteration. */
    OpusPoolHeader *header = (OpusPoolHeader *)obj;
    u_long128 *p;
    u8 *q0;
    register u8 *q1 __asm__("$8"); /* DEBT(REG): advance the second list in t0. */
    register u8 *q2 __asm__("$7"); /* DEBT(REG): advance the third list in a3. */
    u8 *q3;
    register uptr half __asm__("$9"); /* DEBT(REG): reuse the list stride register for the first cursor. */
    u32 sh;
    u32 cnt;
    int i;
    register u_long128 ones __asm__("$12"); /* DEBT(REG): keep the quadword fill value live across the loop. */
    int idx;
    ScriptSub *sub;

    D_0054D5E8[kind] = obj;
    if (effectKey >= 0) {
        g_OpuLastEffectKey = effectKey;
    }
    if (kind == 1) {
        g_OpuKind1EffectKey = effectKey;
    }
    p = header->clear;
    q0 = (u8 *)(header + 1);
    half = n * sizeof(s16);
    sh = n / (sizeof(u_long128) / sizeof(s16));
    for (i = sizeof(OpusPoolHeader) / sizeof(u_long128) - 1; i >= 0; i--) {
        *p++ = 0;
    }
    /* DEBT(ORDER): keeps the table pointer arithmetic after the clear loop (gcse would hoist it) */
    __asm__ volatile("" : "+r"(half), "+r"(sh));
    q1 = q0 + half;
    cnt = sh & 0xFFFF;
    q2 = q1 + half;
    obj->slots.lists[0] = (s16 *)q0;
    q3 = q2 + half;
    obj->slots.lists[1] = (s16 *)q1;
    p = (u_long128 *)(q3 + half);
    obj->slots.lists[2] = (s16 *)q2;
    obj->slots.subs = (ScriptSub *)p;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): keep quadword fill setup after slots stores */
    ones = -1;
    obj->slots.draw_list = (s16 *)q3;
    i = 0;
    if (cnt != 0) {
        long c;
        half = (uptr)q0;
        do {
            __asm__ volatile("sq       %2, 0(%3)\n"
                             "sq       %2, 0(%4)\n"
                             "sq       %2, 0(%5)\n"
                             "sq       %2, 0(%6)\n"
                             "addi     %0, %0, 0x10\n"
                             "addi     %1, %1, 0x10"
                             : "+r"(half), "+r"(q1)
                             : "r"(ones), "r"(half), "r"(q1), "r"(q2), "r"(q3)
                             : "memory");
            __asm__ volatile("addi     %0, %0, 0x10\n"
                             "addi     %1, %1, 0x10"
                             : "+r"(q2), "+r"(q3));
            i++;
            c = i < (int)cnt;
            __asm__ volatile("nop\n"
                             "sll      $0, $0, 0");
        } while (c);
    }
    {
        int one = 1;
        int m = -0x8000;
        u_long128 k;
        obj->slots.count = n;
        k = U128(3F8000003F800000, 3F8000003F800000);
        __asm__("" :  : "r"(m), "r"(k)); /* DEBT(ORDER): prepare both initial counters before storing the capacity. */
        obj->cur_used = one;
        obj->slots.owner = obj;
        obj->slots.kind = kind;
        obj->slots.max_used = one;
        obj->slots.serial = m;
        obj->slots.entryPc = entryPc;
        header->clear[offsetof(OpusPool, initialVector) / sizeof(u_long128)] = k;
        idx = opus_get_resource_index(obj, effect, 1);
    }
    obj->slots.lists[0][0] = 0;
    opus_osu_init_group(kind, n);
    sub = obj->slots.subs;
    opus_osu_init(sub);
    {
        u16 *w;
        u8 *base;
        u32 ff;
        OpEffectStatus *st;
        u32 b;
        g_OpuCurrentScriptSub = sub;
        w = obj->slots.entryPc;
        sub->serial = 0;
        sub->resourceIndex = idx;
        sub->tasks.pc[0] = w;
        i = opus_get_eff_status_index(effectKey, idx & 0xFF, 1);
        sub->effectIndex = i;
        base = (u8 *)owu_eff_status;
        st = (OpEffectStatus *)(i * sizeof(*st));
        st = (OpEffectStatus *)((uptr)st + (uptr)base);
        ff = 0xFF;
        b = st->targets[0];
        st->sub = sub;
        if (b == ff) {
            b = st->sources[0];
        }
        sub->characterId = b;
    }
    DebugPrintf(g_OpuInitFmt, effectKey);
    return obj;
}


/* DEBT(ORDER): separate symbols for g_OpusResidentStorage.execution[0] and [1]
 * keep the compiler from sharing their high address load. */
extern OpusResidentList g_OpusResidentExecList0;
extern OpusResidentList g_OpusResidentExecList1;
extern char g_OpuEtUnitFmt[];

u32 opu_et_unit(struct Oef2Hdr *effect, int table, int entry, int effectKey)
{
    OpusPool *obj = D_0054D5E8[0];
    int idx;
    ScriptSub *sub;
    s32 *offsets;
    OpEffectStatus *st;
    u8 b;
    int id;
    int i;
    s16 v;

    idx = opus_get_resource_index(obj, effect, 1);
    if (idx == 0xFF) {
        return 0xFFFFFFFFU;
    }
    sub = &obj->slots.subs[opus_prog_on(obj, 0)];
    opus_osu_init(sub);
    g_OpuCurrentScriptSub = sub;
    sub->resourceIndex = idx;
    offsets = op_oef2_a_get(obj->resources[idx].effect, 1, table);
    sub->tasks.pc[0] = oef2ObjectAt(offsets, entry);
    i = opus_get_eff_status_index(effectKey, idx, 1);
    sub->effectIndex = i;
    st = &owu_eff_status[i];
    st->sub = sub;
    if ((effectKey & 0x70000000) != 0) {
        sub->flags.drawOffMask = 0x7F;
    }
    if ((effectKey & 0xFF00) == 0x300) {
        sub->flags.drawOffMask = 0x7F;
    }
    b = st->targets[0];
    if (b == 0xFF) {
        b = st->sources[0];
    }
    sub->characterId = b;
    if (effectKey < 0) {
        id = opus_fullauto_no_get(obj);
    } else {
        id = (s16)((entry << 8) + 0x10);
        for (;;) {
            for (i = 0; (v = g_OpusResidentExecList0[i]) >= 0; i++) {
                ScriptSub *e = &obj->slots.subs[v];
                if (e->serial == id && e->resourceIndex == idx) {
                    goto bump; /* goto: search hit: continue the outer loop from the inner scan */
                }
            }
            for (i = 0; (v = g_OpusResidentExecList1[i]) >= 0; i++) {
                ScriptSub *e = &obj->slots.subs[v];
                if (e->serial == id && e->resourceIndex == idx) {
                    goto bump; /* goto: search hit: continue the outer loop from the inner scan */
                }
            }
            break;
        bump:
            id = (s16)(id + 0x10);
        }
    }
    sub->serial = id;
    DebugPrintf(g_OpuEtUnitFmt, effect, entry, effectKey);
    return (idx << 16) | sub->serial;
}

/* DEBT(FAKE): second extern alias prevents CSE from merging the two g_OpuEtDummyEntryPc arguments */
extern struct Oef2Hdr _g_OpuEtDummyEntryPc __asm__("g_OpuEtDummyEntryPc");

void opu_et_init(void)
{
    OpusPool *o;

    g_OpuEtInitBusy = 1;
    o = &g_OpusResidentStorage.header.pool;
    op_et_eff_init_all();
    o = opu_init(0, g_OpuEtDummyEntryPc, &_g_OpuEtDummyEntryPc, o, OPUS_RESIDENT_CAPACITY, 0, -1);
    o->heap = op_heap_init(g_OpuEtHeapBuf, 0x60000);
    o->packetBase = 0;
    o->slots.buffer2C = o->slots.workBuffer = g_SgPacketPtr;
    g_OpuEtInitBusy = 0;
    opus_prog_off(o, 0);
    o->cur_used = 0;
    o->slots.subs[0].tasks.tagged[0] = 0;
}

int opu_et_unit_ofs(u8 *a, int b, int c, int d)
{
    return opu_et_unit((struct Oef2Hdr *)(a + 0x10), b, c, d);
}

void opu_unit_free_by_oef2(OpusPool *obj, struct Oef2Hdr *a)
{
    OpusPool *o = obj;
    int eff = opus_get_resource_index(o, a, 0);
    OpEffectStatus *e;
    int i;
    s16 *p;
    int idx;

    if (eff != 0xFF) {
        e = owu_eff_status;
        for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++, e++) {
            if (e->resourceIndex == eff) {
                opus_free_eff_status(e->key);
            }
        }
        opus_free_resource(o, a);
        for (p = o->slots.lists[0]; (idx = *p) >= 0; p++) {
            if (opusSlotAt(o, idx)->resourceIndex == eff) {
                opus_prog_off(o, idx);
                p--;
                opus_draw_off(&o->slots, idx);
            }
        }
        for (p = o->slots.lists[1]; (idx = *p) >= 0; p++) {
            if (opusSlotAt(o, idx)->resourceIndex == eff) {
                opus_prog_off(o, idx);
                p--;
                opus_draw_off(&o->slots, idx);
            }
        }
        for (p = o->slots.lists[2]; (idx = *p) >= 0; p++) {
            if (opusSlotAt(o, idx)->resourceIndex == eff) {
                opus_prog_off(o, idx);
                p--;
                opus_draw_off(&o->slots, idx);
            }
        }
    }
}

void opu_et_oef2_free(struct Oef2Hdr *a) {
    opu_unit_free_by_oef2(D_0054D5E8[0], a);
}

void opu_unit_free_by_id(OpusPool *obj, int a)
{
    OpusPool *o = obj;
    int eff = opus_get_eff_status_index(a, 0, 0);
    s16 *p;
    int idx;

    if (eff >= 0) {
        opus_free_eff_status(a);
        for (p = o->slots.lists[0]; (idx = *p) >= 0; p++) {
            if (opusSlotAt(o, idx)->effectIndex == eff) {
                opus_prog_off(o, idx);
                p--;
                opus_draw_off(&o->slots, idx);
            }
        }
        for (p = o->slots.lists[1]; (idx = *p) >= 0; p++) {
            if (opusSlotAt(o, idx)->effectIndex == eff) {
                opus_prog_off(o, idx);
                p--;
                opus_draw_off(&o->slots, idx);
            }
        }
        for (p = o->slots.lists[2]; (idx = *p) >= 0; p++) {
            if (opusSlotAt(o, idx)->effectIndex == eff) {
                opus_prog_off(o, idx);
                p--;
                opus_draw_off(&o->slots, idx);
            }
        }
    }
}

void opu_et_unit_free_by_id(int a) {
    opu_unit_free_by_id(D_0054D5E8[0], a);
}

void opu_et_oef2_start(struct Oef2Hdr *a) {
    op_oef2_set2(a);
    opu_et_unit(a, 0, 0, -1);
}

void op_et_oef2_start(struct Oef2Hdr *a) {
    opu_et_oef2_start(a);
}

void op_et_oef2_free(struct Oef2Hdr *a) {
    opu_et_oef2_free(a);
}

void op_et_ffx_init(struct Oef2Hdr *a) {
    HwRegs2008250 *hw = &D_2008250;
    struct Oef2Hdr *v = a;

    if (g_OpDebugMode != 0 && (hw->h40 & OP_TEST_ENCOUNTER)) {
        v = hw->encounter.header;
    }
    g_OpusHandlePool.encounter = v;
    opu_et_oef2_start(v);
}

void op_et_encount_effect_free(struct Oef2Hdr *unusedEncounter) {
    struct Oef2Hdr *w = g_OpusHandlePool.encounter;

    if (w != 0) {
        opu_et_oef2_free(w);
        g_OpusHandlePool.encounter = 0;
    }
}

void op_et_battle_init(struct Oef2Hdr *h)
{
    HwRegs2008250 *pad = &D_2008250;

    op_et_battle_free();
    if (g_OpDebugMode != 0 && (pad->h40 & OP_TEST_BATTLE)) {
        h = pad->battle.header;
    }
    g_OpusHandlePool.cur = h;
    opu_et_oef2_start(h);
}

void op_et_battle_free(void) {
    struct Oef2Hdr *cur = g_OpusHandlePool.cur;

    if (cur != 0) {
        opu_et_oef2_free(cur);
        g_OpusHandlePool.cur = 0;
    }
}

void op_et_monster_init(Chr *chr, int key)
{
    u16 characterIndices[OP_CHARACTER_COUNT];
    int i = opus_get_chr_status_index(chr, 0, 0);
    OpCharacterStatus *e;
    int j;

    if (i >= 0) {
        e = &owu_chr_status[i];
        DebugPrintf(g_OpEtMonsterInitExistFmt, e->key, chr);
    } else {
        i = opus_get_chr_status_index(chr, key, 1);
        if (i >= 0) {
            for (j = 0; j < OP_CHARACTER_COUNT; j++) {
                characterIndices[j] = owu_chr_status[j].characterIndex;
            }
            j = 0;
            do {
                if (characterIndices[j] == OP_CHARACTER_UNMAPPED) {
                    goto found; /* goto: search hit: skip the not-found return */
                }
                j++;
            } while (j < OP_CHARACTER_COUNT);
            return;
found:
            e = &owu_chr_status[i];
            Ch_EffectSetEffectLevel(e->chr, 1);
            j = op_et_monster_add(e->effect);
            switch (j) {
            case 1:
                DebugPrintf(g_OpEtMonsterInitEffectFmt, e->key, chr, e->effect);
                break;
            case 0:
                DebugPrintf(g_OpEtMonsterInitEffectExistFmt, e->key, chr);
                break;
            case -1:
                break;
            }
        }
    }
}

extern char g_OpEtMonsterFreeNoHandleMsg[];
extern char g_OpEtMonsterFreeDebugModeMsg[];
extern char g_OpEtMonsterFreeFmt[];
extern char g_OpEtMonsterFreeEternalMsg[];
void op_et_bindeff2_off(Chr *key);
int op_et_chr_count_same_no(Chr *key);
extern OpCharacterStatus _mfree_owu_chr_status[] __asm__("owu_chr_status.NON_MATCHING");
extern HandlePool _mfree_g_OpusHandlePool __asm__("g_OpusHandlePool.NON_MATCHING");

void op_et_monster_free(Chr *key)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;
    int idx;
    OpusPool *o;
    int n;
    int mask;
    int j;

    if (i < 0) {
        if (g_OpDebugMode == 0) {
            DebugPrintf(g_OpEtMonsterFreeNoHandleMsg);
            func_002EA328(1);
        }
        DebugPrintf(g_OpEtMonsterFreeDebugModeMsg);
        return;
    }
    e = &_mfree_owu_chr_status[i];
    op_et_bindeff_off(e->chr);
    op_et_bindeff2_off(e->chr);
    op_et_astatus_effect_off(e->chr);
    op_mdc_mem_transfer_cue_free(key);
    DebugPrintf(g_OpEtMonsterFreeFmt, e->key, e->chr);
    if (op_et_chr_count_same_no(e->chr) < 3) {
        if (e->effect != 0) {
            idx = opus_get_monster_index(e->effect);
            if (idx < 0) {
                DebugPrintf(g_OpEtMonsterFreeEternalMsg);
            } else {
                o = &g_OpusResidentStorage.header.pool;
                n = opus_get_resource_index(o, e->effect, 0);
                mask = 0x10000;
                for (j = 0; j < n; j++) {
                    mask <<= 1;
                }
                op_oef2_sep_free_all(mask);
                opu_et_oef2_free(_mfree_g_OpusHandlePool.resources[idx]);
                _mfree_g_OpusHandlePool.resources[idx] = 0;
                _mfree_g_OpusHandlePool.textureMask.bits[idx] = 0;
                opus_mdc_free(e->effect, key, o->heap);
            }
        }
    }
    op_et_chr_reset(i);
}

void op_et_monster_free_all(void) {
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        if (owu_chr_status[i].chr != 0) {
            op_et_monster_free(owu_chr_status[i].chr);
        }
    }
}

int op_et_monster_add(struct Oef2Hdr *h)
{
    int i;

    if (h == 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (g_OpusHandlePool.resources[i] == h) {
            return 0;
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_OpusHandlePool.resources[i] == 0) {
            g_OpusHandlePool.resources[i] = h;
            opu_et_oef2_start(h);
            return 1;
        }
    }
    return; /* DEBT(TYPE): no value when the pool is full */
}

void op_et_weapon_init(struct Oef2Hdr *h, int f)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.weapon[i] == h) {
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.weapon[i] == 0) {
            g_OpusHandlePool.weapon[i] = h;
            g_OpusHandlePool.weaponSequence[i] = 0;
            g_OpusHandlePool.weaponLevel[i] = 0;
            g_OpusHandlePool.flags[i] = f;
            opu_et_oef2_start(h);
            return;
        }
    }
}

void op_et_weapon_free(struct Oef2Hdr *v)
{
    int i = opus_get_weapon_index(v);

    if (i >= 0) {
        DebugPrintf(g_OpEtWeaponFreeMsg);
        opu_et_oef2_free(g_OpusHandlePool.weapon[i]);
        g_OpusHandlePool.weapon[i] = 0;
        g_OpusHandlePool.weaponSequence[i] = 0;
        g_OpusHandlePool.weaponLevel[i] = 0;
        g_OpusHandlePool.flags[i] = 0xFF;
    }
}

void op_et_weapon_free_all(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.weapon[i] != 0) {
            op_et_weapon_free(g_OpusHandlePool.weapon[i]);
        }
    }
}

void op_et_weapon_effect_on(int actor, float *position, ScriptThread *thread) {
}

int op_et_weapon_afterimage(Chr *key, int unused1, int unused2, int unused3, int unused4, int unused5, int unused6)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;
    struct Oef2Hdr *h;
    int idx;
    int base;
    int id;

    if (i < 0) {
        return 0;
    }
    e = &owu_chr_status[i];
    h = opus_get_weapon_a_by_chrid(e->characterIndex);
    if (h != 0) {
        idx = opus_get_weapon_index(h);
    } else {
        h = e->effect;
        idx = 0;
    }
    base = i + 0x30000000;
    id = (g_OpusHandlePool.weaponSequence[idx] << 8) + base;
    g_OpusHandlePool.weaponSequence[idx]++;
    opu_et_unit(h, 0, 9, id);
    return id;
}

void op_et_weapon_afterimage_fade(int key) {
    op_et_eff_send_signal(key, 0x8000);
}

void op_et_battle_effect_init(void) {
    DebugPrintf(g_OpEtBattleEffectInitMsg);
    g_OpBattleEffect = 1;
    op_ovl_effect_free();
    if (D_0054D5E8[0] != 0) {
        D_0054D5E8[0]->genkoCounter = 0;
    }
}

void op_et_battle_effect_free(void)
{
    struct Oef2Hdr *h;

    op_et_weapon_free_all();
    h = g_OpusHandlePool.cur;
    if (h != 0) {
        op_et_battle_free();
        op_et_battle_init(h);
    }
    op_oef2_sep_free_all(0xFFFF);
    op_et_astatus_effect_off_all();
    opus_all_clut_dispose();
    opus_change_chrhd_battle_to_ffx();
    DebugPrintf(g_OpEtBattleEffectFreeMsg);
    g_OpBattleEffect = 0;
}

void func_00297DA8(void) {
}


void op_ovl_effect_init(void)
{
    DebugPrintf(g_OpOvlEffectInitMsg);
    op_oef2_tex_clut_ovl_clear(0xFFFF);
    op_oef2_sep_free_all(0xFFFF);
    op_mdc_mem_transfer_cue_free_all();
    opus_clip_off_all_in_battle();
    D_00703FF0.bA = 1;
    D_00703FF0.hC = 0;
    D_00703FF0.b23 = 0;
}

void op_ovl_effect_free(void)
{
    DebugPrintf(g_OpOvlEffectFreeMsg);
    op_oef2_tex_clut_ovl_clear(0xFFFF);
    opus_check_forced_draw();
    opus_ffxfocus_free();
    opus_map_rgba_free();
    op_wot_triger(0);
    op_mdc_mem_transfer_cue_free_all();
    opus_clip_on_all_in_battle();
    TkStopVibrate(7);
    if (D_00703FF0.b22 == 0) {
        op_oef2_sep_free_all(0xFFFF);
    }
    D_00703FF0.bA = 0;
    D_00703FF0.hC = 0;
    D_00703FF0.bE = 0;
    D_00703FF0.b23 = 0;
}

void op_ovl_effect_forced_free(void) {
    opus_end_all_sub(-1);
    op_ovl_effect_free();
}

void op_fp_effect_init(void) {
    DebugPrintf(g_OpFpEffectInitMsg);
    op_oef2_tex_clut_ovl_clear(0x40000000);
}

void op_fp_effect_free(void) {
    DebugPrintf(g_OpFpEffectFreeMsg);
    op_oef2_tex_clut_ovl_clear(0x40000000);
}

void op_event_effect_init(void) {
    DebugPrintf(g_OpEventEffectInitMsg);
    g_OpEventEffect = 1;
}

void op_event_effect_free(void)
{
    DebugPrintf((char *)g_OpEventEffectFreeMsg);
    op_et_bind_default_water();
    g_OpEventEffect = 0;
}

extern int g_OpEtEffLastKey;
extern char g_OpEtEffNoEffectModeMsg[];
extern char g_OpEtEffOef2Fmt[];
extern char g_OpEtEffEtDebugFmt[];
extern char g_OpEtEffEtFmt[];
extern char g_OpEtEffMonsterDebugFmt[];
extern char g_OpEtEffMonsterFmt[];
extern char g_OpEtEffMonsterNoEffectMsg[];
extern char g_OpEtEffWeaponDebugFmt[];
extern char g_OpEtEffWeaponFmt[];
int op_is_not_cur_oef2(struct Oef2Hdr *);
int opus_monster_index(struct Oef2Hdr *);
int opus_weapon_index(struct Oef2Hdr *);

int op_et_eff(struct Oef2Hdr *a0, int a1, int a2, int a3)
{
    register struct Oef2Hdr *a0_s __asm__("$19") = a0; /* DEBT(REG): preserve the original resource in s3 while selecting an override. */
    struct Oef2Hdr *h = a0_s;
    HwRegs2008250 *hw = &D_2008250;

    if (g_OpDebugMode != 0) {
        __asm__("" : "+r"(h)); /* DEBT(ORDER): keep the selected resource separate from the original argument. */
        if (h == 0) {
            goto type1; /* goto: shared resource-type tail */
        }
        if (op_is_not_cur_oef2(h) >= 0) {
            goto type0; /* goto: shared resource-type tail */
        }
        if (opus_monster_index(h) >= 0) {
            goto type1; /* goto: shared resource-type tail */
        }
        if (opus_weapon_index(h) >= 0) {
            goto type2; /* goto: shared resource-type tail */
        }
        if (hw->h40 & OP_TEST_BATTLE) {
            h = hw->battle.header;
            goto do_bit1; /* goto: shared resource-type tail */
        }
        if (hw->h40 & OP_TEST_MONSTER) {
            h = hw->monster.header;
            goto do_bit2; /* goto: shared resource-type tail */
        }
        if (hw->h40 & OP_TEST_WEAPON) {
            h = hw->weapon.header;
            goto do_bit4; /* goto: shared resource-type tail */
        }
        DebugPrintf(g_OpEtEffNoEffectModeMsg);
        return -1;
    }
    {
        register char *fmt __asm__("$4") = g_OpEtEffOef2Fmt; /* DEBT(REG): keep the format in a0 to schedule the resource argument before the low address half. */
        __asm__("" : "+r"(h)); /* DEBT(ORDER): keep the selected resource separate from the original argument. */
        DebugPrintf(fmt, h, a2, a3);
    }
    opu_et_unit(h, a1, a2, a3);
    g_OpEtEffLastKey = a3;
    return 1;

type0:
    if (hw->h40 & OP_TEST_BATTLE) {
        h = hw->battle.header;
    do_bit1:
        if (h == 0) {
            return -1;
        }
        g_OpEtEffLastKey = a3;
        if (hw->battleIndex != 0) {
            a2 = hw->battleIndex;
        }
        DebugPrintf(g_OpEtEffEtDebugFmt, h, a2, a3);
    } else {
        DebugPrintf(g_OpEtEffEtFmt, h, a2, a3);
    }
    opu_et_unit(h, a1, a2, a3);
    return 1;

type1:
    if (hw->h40 & OP_TEST_MONSTER) {
        h = hw->monster.header;
    do_bit2:
        if (h == 0) {
            return -1;
        }
        g_OpEtEffLastKey = a3;
        if ((u32)(a2 - 4) >= 4) {
            if (hw->monsterIndex != 0) {
                a2 = hw->monsterIndex;
            }
        }
        if (opus_get_monster_index(h) < 0) {
            op_et_monster_init((Chr *)h, -1);
        }
        DebugPrintf(g_OpEtEffMonsterDebugFmt, h, a2, a3);
    } else {
        if (a0_s == 0) {
            DebugPrintf(g_OpEtEffMonsterNoEffectMsg);
            return -1;
        }
        DebugPrintf(g_OpEtEffMonsterFmt, a0_s, a2, a3);
    }
    opu_et_unit(h, a1, a2, a3);
    return 1;

type2:
    if (hw->h40 & OP_TEST_WEAPON) {
        h = hw->weapon.header;
    do_bit4:
        if (h == 0) {
            return -1;
        }
        g_OpEtEffLastKey = a3;
        if (hw->weaponIndex != 0) {
            a2 = hw->weaponIndex;
        }
        DebugPrintf(g_OpEtEffWeaponDebugFmt, h, a2, a3);
    } else {
        DebugPrintf(g_OpEtEffWeaponFmt, h, a2, a3);
    }
    opu_et_unit(h, a1, a2, a3);
    return 1;
}

int op_et_eff_off_signal(int id)
{
    int i = opus_get_eff_status_index(id, 0, 0);

    if (i >= 0) {
        OpEffectStatus *e = &owu_eff_status[i];

        e->sub->flags.events |= 0x4000;
        DebugPrintf(g_OpEtEffOffSignalFmt, id);
    }
}

int op_et_eff_send_signal(int key, int b)
{
    u16 bits = b;
    int i = opus_get_eff_status_index(key, 0, 0);

    if (i >= 0) {
        OpEffectStatus *e = &owu_eff_status[i];

        e->sub->flags.events |= bits;
        DebugPrintf(g_OpEtEffSendSignalFmt, key, bits);
    }
}

int op_et_eff_send_andsignal(int key, int b)
{
    u16 bits = b;
    int i = opus_get_eff_status_index(key, 0, 0);

    if (i >= 0) {
        OpEffectStatus *e = &owu_eff_status[i];

        e->sub->flags.events &= bits;
        DebugPrintf(g_OpEtEffSendAndSignalFmt, key, bits);
    }
}

int op_et_eff_send_common_signal(int id, int b)
{
    int i = opus_get_eff_status_index(id, 0, 0);

    if (i >= 0) {
        OpEffectStatus *e = &owu_eff_status[i];

        e->flags |= b;
        DebugPrintf(g_OpEtEffSendCommonSignalFmt, id, b);
    }
}

int op_et_eff_send_common_andsignal(int id, int b)
{
    int i = opus_get_eff_status_index(id, 0, 0);

    if (i >= 0) {
        OpEffectStatus *e = &owu_eff_status[i];

        e->flags &= b;
        DebugPrintf(g_OpEtEffSendCommonAndSignalFmt, id, b);
    }
}

void func_00298430(void) {
}

int op_et_chr_draw_set(Chr *key, int set) {
    int i = opus_get_chr_status_index(key, 0, 0);
    s8 *p;
    int old;

    if (i < 0) {
        return 0;
    }
    p = owu_chr_drawoff[owu_chr_status[i].characterIndex] != 0 ? (s8 *)&owu_chr_drawoff[owu_chr_status[i].characterIndex] : (s8 *)&owu_chr_drawoff_back[owu_chr_status[i].characterIndex];
    old = ~*p & 1;
    if (set) {
        *(u8 *)p |= 1;
    } else {
        *(u8 *)p &= 0xFE;
    }
    return old;
}

int op_et_chr_draw_on(Chr *key) {
    return op_et_chr_draw_set(key, 0);
}

int op_et_chr_draw_off(Chr *key) {
    return op_et_chr_draw_set(key, 1);
}

/* DEBT(FAKE): The restore path keeps two copies of the same index to reproduce separate read and clear addresses. */
int op_et_draw_flags_switch(Chr *key, int off)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    register uptr r2 __asm__("$2"); /* DEBT(REG): form the character status address and backup byte in v0. */
    int characterIndex;
    u8 *p;
    u8 old;

    if (i < 0) {
        return 0;
    }
    r2 = (uptr)owu_chr_status;
    i *= sizeof(OpCharacterStatus);
    r2 = i + r2;
    characterIndex = ((OpCharacterStatus *)r2)->characterIndex;
    p = &owu_chr_drawoff[characterIndex];
    old = *p;
    if (off == 0) {
        sptr clearIndex = characterIndex;
        register u8 *back __asm__("$3") = owu_chr_drawoff_back; /* DEBT(REG): keep the backup table base in v1. */
        u8 *restore;
        __asm__("" : "+r"(clearIndex)); /* DEBT(ORDER): keep the two character indices distinct until address calculation. */
        restore = (u8 *)(characterIndex + (sptr)back);
        clearIndex += (sptr)back;
        r2 = *restore;
        *(u8 *)clearIndex = 0;
        *p = (u8)r2 | 0x80;
    } else {
        u8 *back = owu_chr_drawoff_back;
        u8 m = old & 0x7F;
        *p = 0;
        back[characterIndex] = m;
    }
    return old;
}

int op_et_draw_flags_save(Chr *key) {
    return op_et_draw_flags_switch(key, 0);
}

int op_et_draw_flags_restore(Chr *key) {
    return op_et_draw_flags_switch(key, 1);
}

void opus_check_forced_draw(void)
{
    s8 any = 0;
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        any |= owu_chr_drawoff[i];
    }
    if (any != 0) {
        DebugPrintf(g_OpusForcedDrawShutDownMsg);
        func_002EA328(1);
    }
}

int op_is_not_encount(struct Oef2Hdr *a) {
    return a == g_OpusHandlePool.encounter ? 0 : -1;
}

int op_is_not_cur_oef2(struct Oef2Hdr *a) {
    return a == g_OpusHandlePool.cur ? 0 : -1;
}

int opus_monster_index(struct Oef2Hdr *v) {
    int i;

    for (i = 0; i < 8; i++) {
        if (v == g_OpusHandlePool.resources[i]) {
            return i;
        }
    }
    return -1;
}

int opus_weapon_index(struct Oef2Hdr *v) {
    int i;

    for (i = 0; i < 4; i++) {
        if (v == g_OpusHandlePool.weapon[i]) {
            return i;
        }
    }
    return -1;
}

void op_et_chr_reset_all(void) {
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        op_et_chr_reset(i);
    }
}

void op_et_chr_reset(s32 i) {
    Chr **handle;
    Chr *chr;
    OpCharacterStatus *status;
    s32 slot;

    /* The original guard also accepts the one-past index. */
    if (i <= OP_CHARACTER_COUNT) {
        status = &owu_chr_status[i];
        chr = status->chr;
        __asm__ volatile("sq       $0, 0(%0)\n"
                         "sq       $0, 0x10(%0)"
                         :
                         : "r"(status)
                         : "memory");
        status->statusFlags = 0;
        status->mdcSlot[0] = 0xFF;
        status->previousFieldMode = 0;
        status->primaryRgba = 0x80808080;
        status->mdcSlot[1] = 0xFF;
        status->secondaryRgba = 0x80808080;
        status->characterIndex = OP_CHARACTER_UNMAPPED;
        if (chr != 0) {
            handle = owu_chr_hd;
            slot = 0;
            do {
                if (*handle == chr) {
                    owu_chr_drawoff_back[slot] = 0;
                    owu_chr_drawoff[slot] = 0;
                    *handle = 0;
                }
                slot += 1;
                handle++;
            } while (slot < OP_CHARACTER_COUNT);
        }
    }
}

int opus_get_chr_status_index(Chr *chr, int key, int add)
{
    int i;
    int j;
    struct Oef2Hdr *res;
    HwRegs2008250 *hw;

    if (chr == 0) {
        return -1;
    }
    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        if (owu_chr_status[i].chr == chr) {
            return i;
        }
    }
    if (add != 0) {
        if (g_OpDebugMode != 0) {
            hw = &D_2008250;
            if (hw->h40 & OP_TEST_MONSTER) {
                res = hw->monster.header;
            } else {
                res = Ch_EffectGetResidentPtr(chr);
            }
        } else {
            res = Ch_EffectGetResidentPtr(chr);
        }
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            if (owu_chr_status[i].chr == 0) {
                for (j = 0; j < OP_CHARACTER_COUNT; j++) {
                    if (owu_chr_hd[j] == chr) {
                        goto found; /* goto: search hit: leave the nested scans */
                    }
                }
                if (res != 0) {
                    for (j = OP_BATTLE_HANDLES; j < OP_CHARACTER_COUNT; j++) {
                        if (owu_chr_hd[j] == 0) {
                            goto found; /* goto: search hit: leave the nested scans */
                        }
                    }
                    return -1;
                } else {
                    for (j = OP_CHARACTER_COUNT - 1; j >= OP_BATTLE_HANDLES; j--) {
                        if (owu_chr_hd[j] == 0) {
                            goto found; /* goto: search hit: leave the nested scans */
                        }
                    }
                    return -1;
                }
            }
        }
    }
    return -1;
found:
    {
        OpCharacterStatus *e = &owu_chr_status[i];
        owu_chr_hd[j] = chr;
        /* DEBT(CAST): the pointer-typed store keeps the original store order. The field is 32 bits wide, so a host stores it as is. */
#if defined(_R5900) || defined(__R5900__)
        *(Chr **)&e->key = (Chr *)key;
#else
        e->key = key;
#endif
        e->flags = 0;
        e->characterIndex = j;
        owu_chr_drawoff_back[j] = 0;
        owu_chr_drawoff[j] = 0;
        e->chr = chr;
        e->effect = res;
    }
    return i;
}

int op_et_chr_slot(u32 id) {
    OpCharacterStatus *e;
    int i;

    if ((id & 0xF0000000) == 0) {
        id &= 0xFF;
        e = owu_chr_status;
        for (i = 0; i < OP_CHARACTER_COUNT; i++, e++) {
            if (e->characterIndex == id) {
                return i;
            }
        }
        e = owu_chr_status;
        for (i = 0; i < OP_CHARACTER_COUNT; i++, e++) {
            if (e->chr != 0) {
                return i;
            }
        }
        return -1;
    }
    return id & 0xFF;
}

int opus_get_chr_status_index_by_chrno(int key) {
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].key == key) {
            return i;
        }
    }
    return -1;
}

int op_et_chr_count_same_no(Chr *key)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;
    int n;
    int j;

    if (i < 0) {
        return 0;
    }
    e = &owu_chr_status[i];
    n = 0;
    for (j = 0; j < OP_CHARACTER_COUNT; j++) {
        if (owu_chr_status[j].key == e->key) {
            n++;
        }
    }
    return n;
}

int opus_check_chr_status_en(OpCharacterRemap *remap)
{
    u16 *map = remap->newIndex;
    int changed = 0;
    int i;
    OpCharacterStatus *e;
    int j;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        map[i] = OP_CHARACTER_UNMAPPED;
    }
    e = owu_chr_status;
    for (i = 0; i < OP_CHARACTER_COUNT; i++, e++) {
        if (e->chr != 0) {
            j = 0;
            do {
                if (e->chr == owu_chr_hd[j]) {
                    goto found; /* goto: search hit: skip the not-found error report */
                }
                j++;
            } while (j < OP_CHARACTER_COUNT);
            DebugPrintf(g_OpusCheckChrStatusEnNoChrMsg);
            func_002EA328(1);
found:
            if (e->characterIndex != j) {
                changed++;
            }
            map[e->characterIndex] = j;
        }
    }
    return changed;
}

void opus_change_chr_status_en(void)
{
    OpCharacterRemap map;
    u8 back[OP_CHARACTER_COUNT];
    u8 drawoff[OP_CHARACTER_COUNT];
    int i;

    if (opus_check_chr_status_en(&map) != 0) {
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            back[i] = owu_chr_drawoff_back[i];
            drawoff[i] = owu_chr_drawoff[i];
        }
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            if (owu_chr_status[i].chr != 0) {
                owu_chr_drawoff_back[i] = back[owu_chr_status[i].characterIndex];
                owu_chr_drawoff[i] = drawoff[owu_chr_status[i].characterIndex];
                owu_chr_status[i].characterIndex = map.newIndex[owu_chr_status[i].characterIndex];
            }
        }
    }
}

void opus_change_chrhd_ffx_to_battle(void)
{
    int i;
    int j;

    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        owu_chr_hd[i] = (Chr *)MsGetChrHandle(i);
    }
    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        Chr *chr = owu_chr_hd[i];

        if (chr != 0) {
            j = 0;
            do {
                if (chr == owu_chr_hd[j + OP_BATTLE_HANDLES]) {
                    owu_chr_hd[j + OP_BATTLE_HANDLES] = 0;
                    break;
                }
                j++;
            } while (j < OP_EXTRA_HANDLES);
        }
    }
    opus_change_osu_en_by_chr_status(D_0054D5E8[0]);
    opus_change_eff_status_en();
    opus_change_chr_status_en();
}

void opus_change_chrhd_battle_to_ffx(void)
{
    int i;
    int j;

    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        Chr *chr = owu_chr_hd[i];

        if (chr != 0) {
            owu_chr_hd[i] = 0;
            j = 0;
            do {
                if (owu_chr_hd[j + OP_BATTLE_HANDLES] == 0) {
                    owu_chr_hd[j + OP_BATTLE_HANDLES] = chr;
                    break;
                }
                j++;
            } while (j < OP_EXTRA_HANDLES);
        }
    }
    opus_change_osu_en_by_chr_status(D_0054D5E8[0]);
    opus_change_eff_status_en();
    opus_change_chr_status_en();
}

void op_et_chrhd_bind_en(void) {
    opus_change_chrhd_ffx_to_battle();
}

Chr *op_get_chrhd_by_chrno(int key) {
    int i = opus_get_chr_status_index_by_chrno(key);

    if (i < 0) {
        return 0;
    }
    return owu_chr_status[i].chr;
}

int op_get_chrhd_all_list(Chr **out) {
    int n = 0;
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].chr != 0) {
            *out++ = owu_chr_status[i].chr;
            n++;
        }
    }
    return n;
}

void op_chr_status_reset_exception(Chr *key) {
    opus_get_chr_status_index(key, 0, 0);
    op_et_astatus_effect_off(key);
}

void op_chr_status_reset_exception_wrap(Chr *key) {
    ScriptThread *active = D_0054D5E0;

    if (active != 0 && (sptr)active->pool.slots.subs > 0x1AFFFFF) {
        D_0054D5E0 = 0;
    }
    op_chr_status_reset_exception(key);
    D_0054D5E0 = active;
}

extern char g_OpEtBindDebugModeFalseMsg[];
extern char g_OpEtBindCantBindFmt[];
extern char g_OpEtBindOnFmt[];

void op_et_bindeff(Chr *key)
{
    extern u8 _bind_g_OpEtBindEffOff __asm__("g_OpEtBindEffOff.NON_MATCHING");
    HwRegs2008250 *hw = &D_2008250;
    int i;
    OpCharacterStatus *e;
    struct Oef2Hdr *h;
    u16 h40;
    s16 saved_h40;
    int id;

    if (_bind_g_OpEtBindEffOff != 0) {
        return;
    }
    if (key != 0) {
        i = opus_get_chr_status_index(key, 0, 0);
        if (i < 0) {
            return;
        }
        e = &owu_chr_status[i];
        if (e->flags & 1) {
            return;
        }
        h = e->effect;
        if (h == 0) {
            return;
        }
    }
    if (g_OpRuntimeState.mirror != 0) {
        h40 = hw->h40;
        saved_h40 = hw->h40;
        if (key == 0) {
            key = (Chr *)opd_target_handle_by_index(0);
            i = opus_get_chr_status_index(key, 0, 0);
            h = e->effect;
            if (op_et_monster_add(h) < 0) {
                DebugPrintf(g_OpEtBindDebugModeFalseMsg);
                return;
            }
            h40 = hw->h40;
        }
        if ((h40 & OP_TEST_MONSTER) && (uptr)h <= 0x1FFFFFF) {
            h = hw->monster.header;
            goto ok; /* goto: skip the resource validation for monster headers */
        }
        if (h40 != 0) {
            if (h == 0) {
                return;
            }
            hw->h40 = 0;
        }
    }
    if (opus_get_monster_index(h) < 0) {
        DebugPrintf(g_OpEtBindCantBindFmt, e->key, key, h);
        if (g_OpRuntimeState.mirror != 0) {
            hw->h40 = saved_h40;
        }
        return;
    }
ok:
    DebugPrintf(g_OpEtBindOnFmt, e->key, key, h);
    id = i + 0x40000000;
    op_et_eff(h, 0, 4, id + 0x400);
    op_et_eff(h, 0, 5, id + 0x500);
    op_et_eff(h, 0, 6, id + 0x600);
    op_et_eff(h, 0, 7, id + 0x700);
    e->flags = (e->flags | 1) & 0xFFFD;
    if (g_OpRuntimeState.mirror != 0) {
        hw->h40 = saved_h40;
    }
}

void op_et_bindeff_off(Chr *key)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;
    int id;

    if (i >= 0) {
        e = &owu_chr_status[i];
        e->flags &= 0xFFFC;
        DebugPrintf(g_OpEtBindOffFmt, e->key, key);
        id = i + 0x40000000;
        opu_et_unit_free_by_id(id + 0x400);
        opu_et_unit_free_by_id(id + 0x500);
        opu_et_unit_free_by_id(id + 0x600);
        opu_et_unit_free_by_id(id + 0x700);
    }
}

void op_et_bindeff_off_signal(Chr *chr)
{
    int i = opus_get_chr_status_index(chr, 0, 0);
    int id;

    if (i >= 0) {
        owu_chr_status[i].flags &= 0xFFFC;
        DebugPrintf(g_OpEtBindOffSignalFmt, chr);
        id = i + 0x40000000;
        op_et_eff_off_signal(id + 0x400);
        op_et_eff_off_signal(id + 0x500);
        op_et_eff_off_signal(id + 0x600);
        op_et_eff_off_signal(id + 0x700);
    }
}

void op_et_bindeff_send_signal(Chr *key, u16 v)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    int id;

    if (i >= 0) {
        DebugPrintf(g_OpEtBindSendSignalFmt, key, v);
        id = i + 0x40000000;
        op_et_eff_send_signal(id + 0x400, v);
        op_et_eff_send_signal(id + 0x500, v);
        op_et_eff_send_signal(id + 0x600, v);
        op_et_eff_send_signal(id + 0x700, v);
    }
}

void op_et_bindeff_send_common_signal(void *key, int v)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    int id;

    if (i >= 0) {
        DebugPrintf(g_OpEtBindSendCommonSignalFmt, key, v);
        id = i + 0x40000000;
        op_et_eff_send_common_signal(id + 0x400, v);
        op_et_eff_send_common_signal(id + 0x500, v);
        op_et_eff_send_common_signal(id + 0x600, v);
        op_et_eff_send_common_signal(id + 0x700, v);
    }
}

int op_et_bindeff_draw_set(Chr *key, int set) {
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;
    s8 *p;
    int old;

    if (i < 0) {
        return 0;
    }
    e = &owu_chr_status[i];
    if (!(e->flags & 0x1)) {
        return 0;
    }
    p = owu_chr_drawoff[e->characterIndex] != 0 ? (s8 *)&owu_chr_drawoff[e->characterIndex] : (s8 *)&owu_chr_drawoff_back[e->characterIndex];
    old = ~*p & 4;
    if (set) {
        *(u8 *)p |= 4;
    } else {
        *(u8 *)p &= 0xFB;
    }
    return old;
}

int op_et_bindeff_draw_on(Chr *key) {
    return op_et_bindeff_draw_set(key, 0);
}

int op_et_bindeff_draw_off(Chr *key) {
    return op_et_bindeff_draw_set(key, 1);
}

void op_et_bindeff_on_all(void) {
    int i;

    if (D_00703FF0.b[5] != 0) {
        D_00703FF0.b[5] = 0;
        for (i = 0; i < 0xCF; i++) {
            if (owu_chr_status[i].chr != 0) {
                op_et_bindeff(owu_chr_status[i].chr);
            }
        }
    }
}

void op_et_bindeff_off_all(void) {
    int i;

    D_00703FF0.b[5] = 1;
    for (i = 0; i < 0xCF; i++) {
        if (owu_chr_status[i].chr != 0) {
            op_et_bindeff_off(owu_chr_status[i].chr);
        }
    }
}


void op_et_bindeff2(Chr *key)
{
    struct Oef2Hdr *h;
    int idx;
    int i;
    int id;
    OpCharacterStatus *e;

    if (g_OpEtBindEffOff == 0) {
        h = g_OpEtEncountOef2Hdr;
        idx = opus_get_resource_index(D_0054D5E8[0], h, 1);
        if (idx != 0xFF) {
            i = opus_get_chr_status_index(key, 0, 0);
            if (i >= 0) {
                id = i + 0x50001800;
                if (opus_get_eff_status_index(id, 0, 0) <= 0) {
                    if (opus_get_eff_status_index(id, idx, 1) > 0) {
                        e = &owu_chr_status[i];
                        DebugPrintf(g_OpEtBind2OnFmt, e->key, key);
                        opu_et_unit(h, 0, 0x18, id);
                        e->flags |= 0x10;
                        op_et_bindeff2_walk_on(key);
                        op_et_bindeff2_breath_off(key);
                        ((int (*)(Chr *))op_et_bindeff2_water_off)(key);
                    }
                }
            }
        }
    }
}

void op_et_bindeff2_off(Chr *key)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;

    if (i >= 0) {
        e = &owu_chr_status[i];
        e->flags &= 0xF8CF;
        DebugPrintf(g_OpEtBindOffFmt, e->key, key);
        opu_et_unit_free_by_id(i + 0x50001800);
    }
}

int op_et_bindeff2_draw_set(Chr *key, int set) {
    int i = opus_get_chr_status_index(key, 0, 0);
    OpCharacterStatus *e;
    s8 *p;
    int old;

    if (i < 0) {
        return 0;
    }
    e = &owu_chr_status[i];
    if (!(e->flags & 0x10)) {
        return 0;
    }
    p = owu_chr_drawoff[e->characterIndex] != 0 ? (s8 *)&owu_chr_drawoff[e->characterIndex] : (s8 *)&owu_chr_drawoff_back[e->characterIndex];
    old = ~*p & 8;
    if (set) {
        *(u8 *)p |= 8;
    } else {
        *(u8 *)p &= 0xF7;
    }
    return old;
}

int op_et_bindeff2_draw_on(Chr *key) {
    return op_et_bindeff2_draw_set(key, 0);
}

int op_et_bindeff2_draw_off(Chr *key) {
    return op_et_bindeff2_draw_set(key, 1);
}

void op_et_bindeff2_walk(Chr *key, float *src, int unused1, int unused2)
{
    int i;
    int e;
    ScriptSub *b;

    if (g_OpEventEffect != 0) {
        i = opus_get_chr_status_index(key, 0, 0);
        if (i >= 0) {
            e = opus_get_eff_status_index(i + 0x50001800, 0, 0);
            if (e > 0) {
                OpEffectStatus *se = &owu_eff_status[e];

                b = opus_osu_set(D_0054D5E8[0], se->sub, op_oef2_obj_a_get(g_OpEtEncountOef2Hdr, 0, 0x20), 1);
                if (b != 0) {
                    op_xyz_scale(b->params[1].xyz, src, 16.0f);
                }
            }
        }
    }
}

void op_et_bindeff2_walk_off(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    if (i >= 0) {
        owu_chr_status[i].flags |= 0x100;
    }
}

void op_et_bindeff2_walk_on(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    if (i >= 0) {
        owu_chr_status[i].flags &= 0xFEFF;
    }
}

void op_et_bindeff2_breath_off(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    if (i >= 0) {
        owu_chr_status[i].flags |= 0x200;
    }
}

void op_et_bindeff2_breath_on(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    if (i >= 0) {
        owu_chr_status[i].flags &= 0xFDFF;
    }
}

void op_et_bindeff2_water_off(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    if (i >= 0) {
        owu_chr_status[i].flags |= 0x3400;
    }
}

void op_et_bindeff2_water_on(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    if (i >= 0) {
        owu_chr_status[i].flags &= 0xCBFF;
    }
}

s32 op_et_bind_default_water(void) {
    D_00703FF0.h20 = (D_00703FF0.h20 & 0xC3FF) | 0x800;
}

void func_00299AF8(void) {
    D_00703FF0.h20 = (D_00703FF0.h20 & 0xC3FF) | 0x800;
}

void EtBindDefault_setBits10to13(void) {
    D_00703FF0.h20 |= 0x3C00;
}

void op_et_chr_field_mode_update(void) {
    D_00703FF0.h20 &= 0xF7FF;
    op_et_chr_field_mode_save();
}

void EtBindDefault_setBit11(void) {
    D_00703FF0.h20 |= 0x800;
}

void EtBindDefault_clearBit12(void) {
    D_00703FF0.h20 &= 0xEFFF;
}

void EtBindDefault_setBit12(void) {
    D_00703FF0.h20 |= 0x1000;
}

void EtBindDefault_clearBit13(void) {
    D_00703FF0.h20 &= 0xDFFF;
}

void EtBindDefault_setBit13(void) {
    D_00703FF0.h20 |= 0x2000;
}

int op_et_bindeff2_ripple_check(Chr *key)
{
    int v = yiGetLoadedMapIndex();
    int i;
    OpCharacterStatus *e;

    i = 0;
    do {
        if (g_OpMapIndexCheckList[i] == v) {
            break;
        }
        i++;
    } while (i < 0x12);
    i = opus_get_chr_status_index(key, 0, 0);
    if (i < 0) {
        return 0;
    }
    e = &owu_chr_status[i];
    if (e->flags & 0x10) {
        e->flags |= 0x400;
    }
    return 0;
}

void op_et_bindeff2_ripple_check_all(void)
{
    int found = 0;
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].chr != 0) {
            found |= op_et_bindeff2_ripple_check(owu_chr_status[i].chr);
        }
    }
    if (found) {
        DebugPrintf(g_OpRippleOnMsg);
    } else {
        DebugPrintf(g_OpRippleOffMsg);
    }
}

void op_et_chr_field_mode_save(void) {
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        Chr *chr = owu_chr_status[i].chr;

        if (chr != 0) {
            owu_chr_status[i].previousFieldMode = Ch_GetFieldMode(chr);
        }
    }
}

void opus_change_osu_en_by_chr_status(OpusPool *arg)
{
    OpusPool *o = arg;
    OpCharacterRemap map;
    s16 *p;
    int idx;
    ScriptSub *sub;
    u32 v;

    if (opus_check_chr_status_en(&map) != 0) {
        for (p = o->slots.lists[0]; (idx = *p) >= 0; p++) {
            sub = &o->slots.subs[idx];
            v = map.newIndex[sub->characterId];
            if (v >= OP_SCRIPT_NO_CHARACTER) {
                v = OP_SCRIPT_NO_CHARACTER;
            }
            sub->characterId = v;
        }
        for (p = o->slots.lists[1]; (idx = *p) >= 0; p++) {
            sub = &o->slots.subs[idx];
            v = map.newIndex[sub->characterId];
            if (v >= OP_SCRIPT_NO_CHARACTER) {
                v = OP_SCRIPT_NO_CHARACTER;
            }
            sub->characterId = v;
        }
        for (p = o->slots.lists[2]; (idx = *p) >= 0; p++) {
            sub = &o->slots.subs[idx];
            v = map.newIndex[sub->characterId];
            if (v >= OP_SCRIPT_NO_CHARACTER) {
                v = OP_SCRIPT_NO_CHARACTER;
            }
            sub->characterId = v;
        }
    }
}

void func_00299E60(void) {
}

u8 opus_get_resource_index(OpusPool *o, struct Oef2Hdr *key, int add)
{
    int i;

    if (key == 0) {
        return 0xFF;
    }
    for (i = 0; i < 16; i++) {
        if (o->resources[i].effect == key) {
            return i;
        }
    }
    if (!add) {
        return 0xFF;
    }
    for (i = 0; i < 16; i++) {
        if (o->resources[i].effect == 0) {
            o->resources[i].effect = key;
            return i;
        }
    }
    return 0xFF;
}

void opus_free_resource(OpusPool *pool, struct Oef2Hdr *key) {
    OpusResource *p = pool->resources;
    int i;

    for (i = 15; i >= 0; i--) {
        if (p->effect == key) {
            p->effect = 0;
        }
        p++;
    }
}

static inline void opusSetCharacterParticipants(OpEffectStatus *e, int key)
{
    int ci = op_et_chr_slot(key);
    register OpCharacterStatus *c __asm__("$5"); /* DEBT(REG): keep the selected status in a1 for both character-index reads. */
    e->targetCount = 1;
    c = &owu_chr_status[ci];
    __asm__ volatile("" : "+r"(c)); /* DEBT(ORDER): finish the slot count store before reading the character index. */
    e->targets[0] = c->characterIndex;
    e->sourceCount = 1;
    e->sources[0] = c->characterIndex;
}

int opus_get_eff_status_index(int key, int resourceIndex, int add)
{
    u8 resource = resourceIndex;
    int i;
    int j;
    int cnt;
    u8 *list;

    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == key) {
            return i;
        }
    }
    if (add == 0) {
        return -1;
    }
    if (key == -1) {
        return 0;
    }
    for (i = 1; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == -1) {
            OpEffectStatus *e = &owu_eff_status[i];
            owu_eff_status[i].resourceIndex = resource;
            owu_eff_status[i].key = key;
            owu_eff_status[i].terminationSent = 0;
            owu_eff_status[i].flags = 0;
            if (MsBattleGetStatus() != 0) {
                if (key >= 0) {
                    if ((key & 0xF0000000) == 0) {
                        int m = MsEffectGetLastMagicNum2(key);
                        if ((u32)(m - 0x88) < 8) {
                            list = MsGetTargetRandomList(key, &cnt, 0);
                        } else {
                            list = MsGetTargetList(key, &cnt);
                        }
                        owu_eff_status[i].targetCount = cnt;
                        for (j = 0; j < e->targetCount; j++) {
                            e->targets[j] = list[j];
                        }
                        e->sources[0] = MsGetEff2Chr(key);
                        e->sourceCount = 1;
                    } else {
                        opusSetCharacterParticipants(e, key);
                    }
                } else {
                    e->targetCount = 1;
                    e->targets[0] = 0;
                    e->sourceCount = 1;
                    e->sources[0] = 0;
                }
                return i;
            } else {
                opusSetCharacterParticipants(e, key);
                return i;
            }
        }
    }
    return -1;
}

int op_et_eff_index(int key) {
    int i;

    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == key) {
            return i;
        }
    }
    return -1;
}

void opus_free_eff_status(int key) {
    int i;

    if (key == -1) {
        return;
    }
    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        if (owu_eff_status[i].key == key) {
            owu_eff_status[i].key = -1;
            owu_eff_status[i].sub = 0;
            owu_eff_status[i].targetCount = 1;
            owu_eff_status[i].sourceCount = 1;
            owu_eff_status[i].flags = 0;
            owu_eff_status[i].targets[0] = 0;
            owu_eff_status[i].sources[0] = 0;
            owu_eff_status[i].resourceIndex = 0xFF;
            owu_eff_status[i].terminationSent = 0;
        }
    }
}

void op_et_eff_init_all(void) {
    int i;

    for (i = 0; i < OP_EFFECT_STATUS_COUNT; i++) {
        owu_eff_status[i].key = -1;
        owu_eff_status[i].targetCount = 1;
        owu_eff_status[i].flags = 0;
        owu_eff_status[i].targets[0] = 0;
        owu_eff_status[i].sourceCount = 1;
        owu_eff_status[i].sources[0] = 0;
        owu_eff_status[i].resourceIndex = 0xFF;
        owu_eff_status[i].terminationSent = 0;
    }
}

void opus_change_eff_status_en(void)
{
    OpCharacterRemap map;
    OpEffectStatus *e;
    int i;
    int j;

    if (opus_check_chr_status_en(&map) != 0) {
        e = owu_eff_status;
        for (i = 0; i < OP_EFFECT_STATUS_COUNT; e++, i++) {
            if (e->key != 0xFFFFFFFF) {
                for (j = 0; j < e->targetCount; j++) {
                    e->targets[j] = map.newIndex[e->targets[j]];
                }
                for (j = 0; j < e->sourceCount; j++) {
                    e->sources[j] = map.newIndex[e->sources[j]];
                }
            }
        }
    }
}

void opus_chr_handles_reset(void)
{
    int i;

    /* The original disposal loop scans 16 slots beyond the handle table. */
    for (i = OP_BATTLE_HANDLES; i < 0x100; i++) {
        if (owu_chr_hd[i] != 0) {
            Ch_Dispose(owu_chr_hd[i]);
        }
    }
    for (i = 0; i < OP_BATTLE_HANDLES; i++) {
        owu_chr_hd[i] = 0;
    }
    if (MsBattleGetStatus() != 0) {
        for (i = 0; i < OP_BATTLE_HANDLES; i++) {
            owu_chr_hd[i] = (Chr *)MsGetChrHandle(i);
        }
    }
}

void opus_chr_handles_clear(void) {
    int i;

    for (i = OP_CHARACTER_COUNT - 1; i >= 0; i--) {
        owu_chr_hd[i] = 0;
    }
}

u16 *opu_end_all(ScriptThread *h, u16 *pc)
{
    ScriptSub *u;
    u_long128 z = 0;

    h->listCursor = 0;
    u = h->sub;
    h->slotIndex = 0;
    u->tasks.packed = z;
    h->yieldTicks = 1;
    opus_end_all_sub(u->effectIndex);
    return 0;
}

extern char _oeas_g_OpuEndAllErrMsg[] __asm__("g_OpuEndAllErrMsg");
extern char _oeas_g_OpuEndAllOvlTerminateFmt[] __asm__("g_OpuEndAllOvlTerminateFmt");

int opus_end_all_sub(int a)
{
    /* DEBT(REG): the fill loop runs on the registers of the original; `i = 0` sits behind an empty asm statement
     * because the original tests `i < n` before the first pass (DEBT(FAKE)) */
    register u8 *o __asm__("$5") = ((u8 **)D_0054D5E8)[1];
    OpEffectStatus *e;
    uptr key;

    if (o != 0) {
        long i;
        register u_long128 ones __asm__("$11");
        u32 n;
        n = *(u16 *)(o + offsetof(IdList, count));
        i = 0;
        ones = -1;
        __asm__("" :  : "r"(ones));
        n >>= 3;
        if (i < n) {
            u8 *p3 = *(u8 **)(o + offsetof(IdList, draw_list));
            u8 *p0 = *(u8 **)(o + offsetof(IdList, lists[0]));
            u8 *p1 = *(u8 **)(o + offsetof(IdList, lists[1]));
            long c;
            o = *(u8 **)(o + offsetof(IdList, lists[2]));
            do {
                __asm__ volatile("sq       %2, 0(%3)\n"
                                 "sq       %2, 0(%4)\n"
                                 "sq       %2, 0(%5)\n"
                                 "sq       %2, 0(%6)\n"
                                 "addi     %0, %0, 0x10\n"
                                 "addi     %1, %1, 0x10"
                                 : "+r"(p0), "+r"(p1)
                                 : "r"(ones), "r"(p0), "r"(p1), "r"(o), "r"(p3)
                                 : "memory");
                __asm__ volatile("addi     %0, %0, 0x10\n"
                                 "addi     %1, %1, 0x10"
                                 : "+r"(o), "+r"(p3));
                i++;
                c = i < n;
                __asm__ volatile("nop\n"
                                 "sll      $0, $0, 0");
            } while (c);
        }
    }
    if (a >= 0) {
        e = &owu_eff_status[a];
        key = (uptr)e->sub;
    } else {
        long j;
        e = owu_eff_status;
        for (j = 0; j < OP_EFFECT_STATUS_COUNT; j++, e++) {
            if (e->key != 0) {
                key = (uptr)e->sub;
                if (key >= 0x1B00000) {
                    goto found; /* goto: search hit: skip the not-found error report */
                }
            }
        }
        DebugPrintf(_oeas_g_OpuEndAllErrMsg);
        return;
    }
found:
    if (key >= 0x1B00000 && key <= 0x1F00000) {
        int h = e->key;
        opus_free_eff_status(h);
        {
            /* DEBT(ORDER)/DEBT(FAKE): the original loads the arguments as `lui a0; move a2; move a1; jal; addiu a0,%lo`
             * (the %lo add in the delay slot).  The empty asm statement emits no instruction: it ties the third
             * argument to a 64-bit copy of `e` and names the format string as a memory operand, which only changes
             * the scheduler's ranking of the argument moves against the %lo add. */
            long e2 = (sptr)e;
            __asm__("" : "+r"(e2) : "m"(_oeas_g_OpuEndAllOvlTerminateFmt[0]));
            DebugPrintf(_oeas_g_OpuEndAllOvlTerminateFmt, h, e2);
        }
        MsEffectTerminate(h);
    }
}


extern char g_OpEtAstatusChangeFmt[];
extern OpEffectStatus _astatus_owu_eff_status[] __asm__("owu_eff_status.NON_MATCHING");

#define MMI_SQ_SW_ZERO(p) __asm__ volatile("sq $0, 0(%0); sw $0, 0x10(%0)" : : "r"(p) : "memory")

void op_et_astatus_effect_change(Chr *key, int v)
{
    int i = opus_get_chr_status_index(key, 0, 0);
    int id;
    int e;
    register ScriptSub *sub __asm__("$16");
    u16 bits;
    s16 *p;

    if (i >= 0) {
        OpCharacterStatus *ce = &owu_chr_status[i];

        id = i + 0x60004000;
        DebugPrintf(g_OpEtAstatusChangeFmt, ce->key, key, v);
        e = opus_get_eff_status_index(id, 0, 0);
        if (e <= 0) {
            opu_et_unit(g_OpusHandlePool.cur, 0, 0x40, id);
            sub = g_OpuCurrentScriptSub;
        } else {
            OpEffectStatus *se = &_astatus_owu_eff_status[e];

            sub = se->sub;
        }
        bits = (v & 1) << 1;
        if (v & 4) {
            bits |= 1;
        }
        if (v & 0x20) {
            bits |= 4;
        }
        if (v & 2) {
            bits |= 8;
        }
        p = op_oef2_obj_a_get(g_OpusHandlePool.cur, 0, 0x40);
        if (!(bits & 8)) {
            if (!(sub->flags.events & 0xF)) {
                MMI_SQ_SW_ZERO(sub);
                sub->tasks.pc[0] = (u16 *)((char *)p + *p);
            }
        } else {
            if (!(sub->flags.events & 8)) {
                p++;
                MMI_SQ_SW_ZERO(sub);
                sub->tasks.pc[0] = (u16 *)((char *)p + *p);
            }
        }
        sub->flags.events = bits;
    }
}

void op_et_astatus_effect_off(Chr *key)
{
    OpCharacterStatus *temp_17;
    s32 temp_16;
    s32 temp_2;
    u8 temp_3;

    temp_2 = opus_get_chr_status_index(key, 0, 0);
    if (temp_2 >= 0)
    {
        temp_17 = &owu_chr_status[temp_2];
        DebugPrintf(&g_OpEtAstatusChangeOffFmt, temp_17->key, key);
        opu_et_unit_free_by_id(temp_2 + 0x60004000);
        temp_16 = MsBattleChrStart() != 0;
        /* DEBT(ORDER): independent packed color writes retain original scheduling. */
        temp_17->primaryRgba = 0x80808080;
        temp_17->secondaryRgba = 0x80808080;
        opus_chara_rgba_set(key, 0x80808080, temp_16);
        opus_chara_status_rgb_set(key, temp_16);
        temp_3 = temp_17->statusFlags;
        if (temp_3 & 1)
        {
            temp_17->statusFlags = temp_3 & 0xFE;
            Ch_ClutDispose(temp_17->chr);
        }
        temp_17->statusFlags = 0;
    }
}

void op_et_astatus_effect_off_all(void) {
    int i;

    for (i = 0; i < OP_CHARACTER_COUNT; i++) {
        if (owu_chr_status[i].chr != 0) {
            op_et_astatus_effect_off(owu_chr_status[i].chr);
        }
    }
}

int op_get_chr_status_stone(Chr *key) {
    int i = opus_get_chr_status_index(key, 0, 0);

    return owu_chr_status[i].statusFlags & OP_STATUS_STONE;
}

void func_0029A848(void *unused) {
    D_00703FF0.bE |= 1;
}

void func_0029A860(void) {
    D_00703FF0.bE &= 0xFE;
}

void func_0029A878(void) {
    D_00703FF0.bE |= 2;
}

void func_0029A890(void) {
    D_00703FF0.bE &= 0xFD;
}
