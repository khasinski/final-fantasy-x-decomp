/* tu_315 0x294cd8-0x2967e8: medium; ~opus (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"

void op_free(void *heap, void *p);

#include "vu0.h"

extern float g_OpCameraMatrix[];
extern float g_OpScreenMatrix[];
s32 Sg_GetCurExecFrames(void);

/* 4x4 matrix copy; the original is an asm block with scratch registers $2..$5 */
#define O4_M_COPY(d_, doff, s_, soff) \
    { \
        MMI_ASM_LQ(2, soff + 0x00, s_); \
        MMI_ASM_LQ(3, soff + 0x10, s_); \
        MMI_ASM_LQ(4, soff + 0x20, s_); \
        MMI_ASM_LQ(5, soff + 0x30, s_); \
        MMI_ASM_SQ(2, doff + 0x00, d_); \
        MMI_ASM_SQ(3, doff + 0x10, d_); \
        MMI_ASM_SQ(4, doff + 0x20, d_); \
        MMI_ASM_SQ(5, doff + 0x30, d_); \
    }

/* DEBT(FAKE): the original tests the sign of the cached `flag` byte with a fresh shift at every use and does not hoist
 * any loop-invariant value; here the loops are written with gotos (no loop notes: no hoisting, no label alignment) and
 * `flag` passes through an empty asm statement at the head of the slot loop so that the shift is not shared between the
 * tests. The copy macro is a plain block for the same reason (a `do { } while (0)` leaves a loop note that aligns the
 * next label). */
void opu_main_host(int id_, int chr_)
{
    u16 id = id_;
    u8 chr = chr_;
    register uptr r2_2_1 __asm__("$2");
    ScriptThread *th = op_spr_alloc(0x400);
    OpusPool *res;
    /* DEBT(REG): Keep the pool copy base across handlers. */
    register u8 *pool __asm__("$21");
    ScriptSub *sub;
    /* DEBT(REG): Preserve the instruction cursor across calls. */
    register u16 *pc __asm__("$19");
    s16 *seq;
    s32 flag;
    s32 idx;
    /* DEBT(REG): Keep the task counter base across commands. */
    register u8 *cnt __asm__("$16");
    s32 n;
    s32 n0;
    s32 c;

    {
        /* DEBT(REG): Reserve the source pointer for the matrix copy. */
        register u8 *s __asm__("$8");
        u8 *d;
        OpusPool **slot;
        D_0054D5E0 = th;
        r2_2_1 = (uptr)D_0054D5E8;
        slot = &((OpusPool **)r2_2_1)[id];
        s = (u8 *)g_OpCameraMatrix;
        /* DEBT(ORDER): Keep the pointer independent of its base at this use. */
        __asm__("");
        res = *slot;
        d = (u8 *)th->localMatrix;
        O4_M_COPY(d, 0, s, 0);
    }
    {
        u8 *s = (u8 *)g_OpScreenMatrix;
        u8 *d = (u8 *)th->m2C0;
        O4_M_COPY(d, 0, s, 0);
    }
    pool = (u8 *)&th->pool;
    O4_M_COPY(pool, 0x00, res, 0x00);
    O4_M_COPY(pool, 0x40, res, 0x40);
    O4_M_COPY(pool, 0x80, res, 0x80);
    O4_M_COPY(pool, 0xC0, res, 0xC0);
    {
        /* DEBT(REG): Keep the clear address separate from the thread pointer. */
        register u8 *z __asm__("$6") = &th->yieldTicks;
        MMI_SQ_ZERO(0, z);
    }
    th->listIndex = chr;
    {
        th->activeList = th->pool.slots.lists[chr];
    }
    if (MsBattleChrStart()) {
        th->inBattle = 1;
    }
    if (Sg_GetCurExecFrames() == 0 || (g_OpRuntimeState.pauseMasks[0] & g_OpRuntimeState.pauseMasks[1])) {
        th->updatesPaused = 1;
        th->skipFirstPass = -1;
    } else {
        th->updatesPaused = 0;
    }
    seq = th->activeList;
    flag = th->secondPass;
loop:
    idx = seq[th->listCursor];
    if (idx == -1) {
        if ((s8)flag != 0) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        th->secondPass = idx;
        flag = -1;
        th->listCursor = 0;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    sub = &th->pool.slots.subs[idx];
    th->slotIndex = idx;
    th->taskIndex = 0;
    th->sub = sub;
inner:
    if (th->skipFirstPass != 0 && (s8)flag == 0) {
        goto vu; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    n = (u16)th->taskIndex;
    /* DEBT(ORDER): keeps the task index in its own register (no merged sign-extending reload) */
    __asm__("" : "+r"(flag) : "r"(n));
    pc = sub->tasks.pc[(s16)n];
    if (pc != 0) {
        n0 = n;
        /* DEBT(FAKE): the task index copy stays a plain copy (not a shared shifted value) */
        __asm__("" : "+r"(n0));
        if ((s8)flag == 0) {
            if ((sptr)pc <= 0) {
                goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (th->updatesPaused != 0) {
                goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            goto run; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if ((sptr)pc >= 0) {
            goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        pc = (u16 *)((uptr)pc & ~OPUS_PC_SECOND_PASS);
        goto run; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
skip:
    n++;
    th->taskIndex = n;
    if ((s16)n < OPUS_TASK_COUNT) {
        goto inner; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if ((s8)flag != 0) {
        goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
vu:
    {
        /* DEBT(REG): Keep the vector base live across VU loads and stores. */
        register u8 *a3 __asm__("$7");
        /* DEBT(REG): Keep the flag address live across the vector update. */
        register u8 *pb __asm__("$5");
        u32 b;
        /* DEBT(REG): Pass the update selector through a0 before dispatch. */
        register u32 c __asm__("$4");
        u32 t;
        u32 i;

        a3 = (u8 *)sub->params[0].xyz;
        pb = &sub->flags.mode;
        /* DEBT(ORDER): Materialize the vector and flag addresses before the VU block. */
        __asm__ volatile("" : "+r"(pb));
        b = *pb;
        r2_2_1 = 0x3D800000;
        __asm__ volatile("lqc2     $vf20, 0x0(%0)\n"
                         "lqc2     $vf21, 0x10(%0)"
                         :
                         : "r"(a3)
                         : "memory");
        b &= OPUS_SKIP_INTEGRATION;
        __asm__ volatile("qmtc2.ni %0, $vf26" : : "r"(r2_2_1));
        if (b == 0) {
            t = (u16)th->updatesPaused;
            __asm__ volatile("lqc2 $vf22, 0x20(%0)" : : "r"(a3) : "memory");
            if (t == 0) {
                __asm__ volatile("lqc2     $vf23, 0x30(%0)\n"
                                 "lqc2     $vf24, 0x40(%0)\n"
                                 "lqc2     $vf25, 0x50(%0)\n"
                                 "vadd.xyzw $vf22, $vf22, $vf24\n"
                                 "vadd.xyzw $vf23, $vf23, $vf25\n"
                                 "sqc2     $vf22, 0x20(%0)\n"
                                 "sqc2     $vf23, 0x30(%0)\n"
                                 "vadd.xyzw $vf20, $vf22, $vf20\n"
                                 "vadd.xyzw $vf21, $vf23, $vf21\n"
                                 "sqc2     $vf20, 0x0(%0)\n"
                                 "sqc2     $vf21, 0x10(%0)"
                                 :
                                 : "r"(a3)
                                 : "memory");
            }
        }
        /* DEBT(ORDER): keeps the compiler from pulling the next load into the delay slots of the branches above */
        __asm__("");
        c = sub->flags.mode;
        c &= OPUS_SKIP_POSITION_UPDATE;
        if (c == 0) {
            __asm__ volatile("vmulx.xyzw $vf21, $vf21, $vf26x\n"
                             "sqc2     $vf21, 0x60(%0)"
                             :
                             : "r"(a3)
                             : "memory");
            c = sub->updateSelector;
            /* DEBT(ORDER): Separate command decoding from the table lookup. */
            __asm__("" : "+r"(c));
            i = c;
            if (c != 0) {
                OpusUpdateHandler *tab = jtbl_00373518;
                OpusUpdateHandler *entry;
                /* DEBT(ORDER): materializes the table address here */
                __asm__("");
                i *= sizeof(*tab);
                /* DEBT(CAST): direct indexing reverses the address operands and changes the call register. */
                entry = (OpusUpdateHandler *)(i + (uptr)tab);
                /* DEBT(ORDER): Scale the index after forming the table address. */
                __asm__("");
                {
                    ScriptThread *a0 = th;
                    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): prepare the thread argument after the callback address. */
                    (*entry)(a0, pc);
                }
                flag = th->secondPass;
            }
        }
    }
next:
    th->listCursor = (u16)th->listCursor + 1;
    seq = th->activeList;
    goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
run:
    cnt = sub->waitTicks;
    {
        u8 *p = cnt + (s16)n0;
        c = *p;
        if (c != 0) {
            s32 m = c - 1;
            *p = m;
            flag = th->secondPass;
            n = (u16)th->taskIndex;
            goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
op_loop:
    {
        s16 op = *pc;
        th->flags = op;
        if (op & 0x100) {
            pc = res->callbacks->commands[op & 0xFF](th, pc);
        } else {
            pc = g_OpusCommandHandlerTable[op & 0xFF](th, pc);
        }
        if (th->yieldTicks == 0) {
            goto op_loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    {
        s32 i = th->taskIndex;
        s32 v;
        c = th->yieldTicks;
        r2_2_1 = (uptr)(cnt + i);
        /* DEBT(ORDER): Keep the pointer independent of its base at this use. */
        __asm__ volatile("" : "+r"(r2_2_1));
        v = *(u8 *)r2_2_1;
        c--;
        v += c;
        *(u8 *)r2_2_1 = v;
    }
    th->yieldTicks = 0;
    if (pc != 0 && (s8)th->secondPass != 0) {
        pc = (u16 *)((uptr)pc | OPUS_PC_SECOND_PASS);
    }
    n = (u16)th->taskIndex;
    /* DEBT(ORDER): keeps the reloaded task index in its own register (no merged sign-extending reload) */
    __asm__("" :  : "r"(n));
    sub->tasks.pc[(s16)n] = pc;
    flag = th->secondPass;
    goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
done:
    O4_M_COPY(res, 0x00, pool, 0x00);
    O4_M_COPY(res, 0x40, pool, 0x40);
    O4_M_COPY(res, 0x80, pool, 0x80);
    O4_M_COPY(res, 0xC0, pool, 0xC0);
    D_0054D5E0 = 0;
    op_spr_free(0x400);
}


u16 *opu_end(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *e;

    if (th->taskIndex == 0) {
        u_long128 *tasks = &sub->tasks.packed;
        *tasks = 0;
        e = &owu_eff_status[sub->effectIndex];
        if (e->sub == sub && (e->key & 0xF0000000) == 0x40000000) {
            th->yieldTicks = 0x78;
            return pc;
        }
        opus_prog_off(&th->pool, th->slotIndex);
        opus_draw_off(&th->pool.slots, th->slotIndex);
        if (g_OpDebugMode) {
            func_2069EB8(th->slotIndex);
        }
        th->listCursor--;
    }
    th->yieldTicks = 1;
    return 0;
}

u16 *opu_et_end(ScriptThread *th, u16 *pc)
{
    OpEffectStatus *e = &owu_eff_status[th->sub->effectIndex];
    int key = e->key;
    int type;

    if (key >= 0 && e->terminationSent == 0) {
        type = key & 0xF0000000;
        if (type == 0) {
            e->terminationSent = 1;
            DebugPrintf(g_OpuEtEndEffectTerminateFmt, key);
            MsEffectTerminate(key);
        } else {
            if (type == 0x40000000) {
                DebugPrintf(g_OpuEtEndBindTerminateFmt, key);
            }
            if (type == 0x50000000) {
                DebugPrintf(g_OpuEtEndBind2TerminateFmt, key);
            }
            if (type == 0x30000000) {
                DebugPrintf(g_OpuEtEndWeaponTerminateFmt, key);
            }
        }
    }
    if (((s16)th->flags & 0xF000) != 0) {
        return pc + 2;
    }
    opus_free_eff_status(key);
    return opu_end(th, pc);
}

u16 *opu_end_no(ScriptThread *th, u16 *pc)
{
    OpusPool *o = &th->pool;

    if (opus_no_get(o, th->sub, (s16)pc[1]) == o->slots.subs) {
        return opu_end(th, pc);
    }
    th->yieldTicks = 1;
    return pc;
}

u16 *opu_wait(ScriptThread *th, u16 *pc) {
    th->yieldTicks = th->flags >> 9;
    return pc + 1;
}

u16 *opu_wait_cond(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        th->yieldTicks = op_irandom_p((s16)pc[1]);
        pc += 2;
        break;
    case 0x1000:
        th->yieldTicks = (s16)pc[1] * opus_en_index(sub);
        pc += 2;
        break;
    case 0x2000:
        th->yieldTicks = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
        pc += 2;
        break;
    case 0x3000:
        if (opus_get_chr_status_index_by_chrno((s16)pc[1]) < 0) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x8000:
        if (opus_no_get(&th->pool, sub, (s16)pc[1]) == th->pool.slots.subs) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 0x9000:
        if (g_OpEventEffect) {
            pc += 1;
        } else {
            th->yieldTicks = 1;
        }
        break;
    }
    return pc;
}


u16 *opu_float_move(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt;
    u16 flags = th->flags;
    register u32 raw __asm__("$6"); /* DEBT(REG): Keep both packed offsets in a2 until dispatch. */
    register sptr op1 __asm__("$3"); /* DEBT(REG): Extract the signed offset in v1 before reusing it for the destination. */
    s16 op2;
    register u32 hi __asm__("$4"); /* DEBT(REG): Use a0 for the upper byte before resolving the target. */
    float *source;
    float temp;
    float v;

    if (flags & 0x400) {
        tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 1;
        flags = th->flags;
    } else {
        tgt = sub;
    }
    op1 = pc[1];
    raw = (u32)op1 << 16;
    op1 = (s32)raw >> 16;
    op2 = pc[2];
    switch (flags & 0xF000) {
    case 0x0000: {
        temp = (float)op2;
        source = OPUS_FLOAT_AT(tgt, op1);
        pc += 3;
        *source = temp;
        break;
    }
    case 0x1000: {
        hi = raw >> 24;
        source = OPUS_FLOAT_AT(tgt, hi);
        op1 = (sptr)OPUS_FLOAT_AT(tgt, op1 & 0xFF);
        v = *source;
        pc += 2;
        goto storeValue; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 0x2000: {
        float *p1;
        float tmp0;
        hi = raw >> 24;
        source = OPUS_FLOAT_AT(tgt, hi);
        p1 = OPUS_FLOAT_AT(tgt, op1 & 0xFF);
        tmp0 = *source;
        pc += 2;
        temp = *p1;
        *p1 = tmp0;
        *source = temp;
        break;
    }
    case 0x3000: {
        hi = raw >> 24;
        source = OPUS_FLOAT_AT(tgt, hi);
        op1 &= 0xFF;
        op1 = (sptr)OPUS_FLOAT_AT(sub, op1);
        v = *source;
        __asm__(""); /* DEBT(ORDER): Load the target value before advancing the cursor. */
        pc += 2;
        goto storeValue; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 0x4000: {
        float *src;
        op1 &= 0xFF;
        hi = raw >> 24;
        src = OPUS_FLOAT_AT(sub, op1);
        pc += 2;
        __asm__("" :  : "r"(op1)); /* DEBT(ORDER): Mask the local offset before using the target offset. */
        v = *src;
        op1 = (sptr)OPUS_FLOAT_AT(tgt, hi);
        goto storeValue; /* DEBT(GOTO): structured if/loop likely original */
    }
    case 0x5000: {
        float *src;
        op1 &= 0xFF;
        pc += 2;
        src = OPUS_FLOAT_AT(sub, op1);
        v = *src;
        op1 = (sptr)OPUS_FLOAT_AT(tgt, op1);
        v = -v;
    }
    storeValue:
        *(float *)op1 = v;
        break;
    }
    if (flags & 0x200) {
        jtbl_00373518[tgt->updateSelector](th, pc);
    }
    return pc;
}

u16 *opu_gw(ScriptThread *th, u16 *pc)
{
    u16 flags = th->flags;
    int dst_off;
    ScriptSub *src;
    ScriptSub *dst;
    float a;
    float b;
    float *dp;

    if (flags & 0x400) {
        src = opus_no_get(&th->pool, th->sub, (s16)pc[1]);
        flags = th->flags;
        if ((flags & 0xFF) == 0xA9) {
            dst = src;
        } else {
            dst = th->sub;
        }
        pc += 1;
    } else {
        dst = th->sub;
        src = dst;
    }
    if (flags & 0x800) {
        u8 *bp = (u8 *)pc;
        u8 o1 = bp[3];
        u8 o2 = bp[4];
        float *p0;
        float *p1;
        dst_off = bp[2];
        __asm__("" : : "r"(dst_off));
        p0 = OPUS_FLOAT_AT(dst, o1);
        p1 = OPUS_FLOAT_AT(src, o2);
        __asm__("" : "+r"(p1) : "r"(p0));
        a = *p0;
        b = *p1;
    } else {
        u8 *bp = (u8 *)pc;
        register sptr imm __asm__("$2") = (s16)pc[1];
        int o5 = bp[5];
        b = (float)imm;
        dst_off = bp[4];
        imm = (sptr)OPUS_FLOAT_AT(src, o5);
        __asm__("" : "+r"(imm));
        a = *(float *)imm;
    }
    dp = OPUS_FLOAT_AT(dst, dst_off);
    switch (flags & 0xF000) {
    case 0x0000:
        *dp = a + b;
        break;
    case 0x1000:
        *dp = a - b;
        break;
    case 0x2000:
        *dp = a * b;
        break;
    case 0x3000:
        if (b == 0.0f) {
            *dp = 0.0f;
        } else {
            *dp = a / b;
        }
        break;
    }
    pc += 3;
    if (flags & 0x200) {
        jtbl_00373518[dst->updateSelector](th, pc);
    }
    return pc;
}

u16 *opu_float_cmp(ScriptThread *th, u16 *instruction)
{
    u8 *pc = (u8 *)instruction;
    u8 *p = pc;
    u16 flags = th->flags;
    u8 *orig_pc = p;
    ScriptSub *sub;
    s32 step;
    float a;
    float b;

    if (flags & 0x400) {
        s32 no;
        void *_a0;
        __asm__("" : "+r"(p), "+r"(th));
        no = *(s16 *)(p + 4);
        _a0 = &th->pool;
        sub = opus_no_get(_a0, th->sub, no);
        p += 2;
        flags = th->flags;
    } else {
        sub = th->sub;
    }
    if (flags & 0x800) {
        step = 6;
        a = *OPUS_FLOAT_AT(sub, p[4]);
        b = *OPUS_FLOAT_AT(sub, p[5]);
    } else {
        step = 8;
        b = (float)*(s16 *)(p + 6);
        a = *OPUS_FLOAT_AT(sub, *(u16 *)(p + 4));
    }
    switch (flags & 0xF000) {
    case 0x0000: {
        register u8 *ret __asm__("$2");
        __asm__(".set mips3");
        if (a != b) {
            break;
        }
        ret = p + step;
        __asm__(".set mips4");
        return (u16 *)ret;
    }
    case 0x1000:
        if (a == b) {
            break;
        }
        __asm__("");
        return (u16 *)(p + step);
    case 0x2000:
        __asm__(".set mips3");
        if (a <= b) {
            break;
        }
        __asm__(".set mips4");
        return (u16 *)(p + step);
    case 0x3000:
        if (a < b) {
            break;
        }
        return (u16 *)(p + step);
    case 0x4000:
        __asm__(".set mips3");
        if (a >= b) {
            break;
        }
        __asm__(".set mips4");
        return (u16 *)(p + step);
    case 0x5000:
        __asm__(".set mips3");
        if (!(a > b)) {
            return (u16 *)(p + step);
        }
        __asm__(".set mips4");
        break;
    }
    {
        register u32 f400 __asm__("$3") = flags & 0x400;
        if (flags & 0x200) {
            th->yieldTicks = 1;
            if (f400) {
                return (u16 *)(p - 2);
            }
            return (u16 *)p;
        }
    }
    return (u16 *)(orig_pc + *(s16 *)(orig_pc + 2));
}

int MsGetDamageInfo(int a, int b, int *x, int *y, int *z);

u16 *opu_gw_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s32 op = (s16)th->flags & 0xF000;
    OpEffectStatus *es = &owu_eff_status[sub->effectIndex];
    s32 off = ((u8 *)pc)[2];
    float *dp = OPUS_FLOAT_AT(sub, off);
    s32 val;

    switch (op) {
    case 0x0000: {
        off = es->targetCount;
        pc += 2;
        *dp = (float)off;
        break;
    }
    case 0x1000: {
        register float s __asm__("$f12") = 0.00390625f; /* DEBT(REG): Scale the random range in the argument register f12. */
        float v = (float)(s16)pc[2];
        pc += 3;
        *dp += op_random(v * s);
        break;
    }
    case 0x2000:
        val = MsGetDamageInfo(es->key, sub->characterId, 0, 0, 0);
        pc += 2;
        goto set_int; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x3000: {
        u8 *tbl = (u8 *)pc + (s16)pc[2];
        s16 n = *(s16 *)tbl;
        s16 r = op_irandom_p(n);
        if (r >= n) {
            r = n - 1;
        }
        pc += 3;
        tbl += (r + 1) * 2;
        val = *(s16 *)tbl;
    set_int:
        *dp = (float)val;
        break;
    }
    case 0x4000: {
        register s32 lo_i __asm__("$3") = (s16)pc[2]; /* DEBT(REG): Load the lower bound in v1 before conversion. */
        float cur = *dp;
        float lo = (float)lo_i;
        s32 hi_i;
        register float hi __asm__("$f0"); /* DEBT(REG): Compare the upper bound in f0. */
        __asm__(""); /* DEBT(ORDER): Read the current value and lower bound before the upper bound. */
        hi_i = (s16)pc[3];
        hi = (float)hi_i;
        __asm__(".set mips3"); /* DEBT(ORDER): Keep the original MIPS III floating point comparisons. */
        if (cur < lo) {
            cur = lo;
        }
        if (cur > hi) {
            cur = hi;
        }
        __asm__(".set mips4"); /* DEBT(ORDER): Restore the translation unit ISA after the clamp. */
        *dp = cur;
        pc += 4;
        break;
    }
    }
    return pc;
}

void opus_osu_init_group(u16 i, u16 n) {
    u_long128 *p = (u_long128 *)D_0054D5E8[i]->slots.subs;
    int cnt = n;

    for (; cnt != 0; cnt--) {
        *p = 0;
        p += 16;
    }
}

/* DEBT(ORDER): direct sq stores avoid materializing a zero quadword in v0. */
void opus_osu_init(ScriptSub *b) {
    __asm__ volatile("sq       $0, 0(%0)\n"
                     "sq       $0, 0x10(%0)\n"
                     "sq       $0, 0x20(%0)\n"
                     "sq       $0, 0x30(%0)\n"
                     "sq       $0, 0x40(%0)\n"
                     "sq       $0, 0x50(%0)\n"
                     "sq       $0, 0x60(%0)\n"
                     "sq       $0, 0x70(%0)\n"
                     "sq       $0, 0x80(%0)\n"
                     "sq       $0, 0x90(%0)\n"
                     "sq       $0, 0xA0(%0)\n"
                     "sq       $0, 0xB0(%0)\n"
                     "sq       $0, 0xC0(%0)\n"
                     "sq       $0, 0xD0(%0)\n"
                     "sq       $0, 0xE0(%0)\n"
                     "sq       $0, 0xF0(%0)"
                     :
                     : "r"(b)
                     : "memory");
    b->data.draw.color.word = 0x80808080;
}

/* DEBT(CAST): copy each vector and its fourth component with a single quadword load and store. */
void opus_osu_copy(OpusPool *p, ScriptSub *b, ScriptSub *parent)
{
    OPUS_PARAM_QUAD(b->params[0]) = OPUS_PARAM_QUAD(parent->params[0]);
    b->parentIndex = (u32)((u8 *)parent - (u8 *)p->slots.subs) / sizeof(*parent);
    OPUS_PARAM_QUAD(b->params[1]) = OPUS_PARAM_QUAD(parent->params[1]);
    *(u_long128 *)b->pos = *(u_long128 *)parent->pos;
    b->resourceIndex = parent->resourceIndex;
    b->effectIndex = parent->effectIndex;
    b->characterId = parent->characterId;
    b->updateSelector = parent->updateSelector;
    b->flags.drawOffMask = parent->flags.drawOffMask;
}

void opus_copy_1k_save(u_long128 *a, u_long128 *b)
{
    int n = 63;

    do {
        *b++ = *a++;
    } while (--n >= 0);
}

void opus_copy_1k_restore(u_long128 *a, u_long128 *b)
{
    int n = 63;

    do {
        *a++ = *b++;
    } while (--n >= 0);
}

int opus_prog_on(OpusPool *pool, int key)
{
    OpusPool *o = pool;
    u16 max = o->slots.count - 1;
    s16 *list = o->slots.lists[key];
    s16 i;
    s16 j;

    for (i = 0; i < max; i++) {
        if (list[i] < 0) {
            goto found_slot; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return -1;
found_slot:
    for (j = 0; j < max; j++) {
        if (opusSlotAt(o, j)->tasks.tagged[0] == 0) {
            goto found_blk; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return -1;
found_blk:
    list[i] = j;
    o->cur_used++;
    if (o->slots.max_used < o->cur_used) {
        o->slots.max_used = o->cur_used;
    }
    return j;
}

int opus_prog_on_id(OpusPool *pool, s16 id, int key)
{
    OpusPool *o = pool;
    u16 max = o->slots.count - 1;
    s16 *list = o->slots.lists[key];
    s16 *p;
    s16 i;
    s16 j;

    for (i = 0; i < max; i++) {
        /* DEBT(FAKE): this value is never read (p is set again at found_slot). It gives the element address a
           second use inside the loop; with it the compiler walks one pointer and copies it at the top of the
           loop, as the original does. Without it the loop gets two walking pointers. */
        p = &list[i];
        if (list[i] < 0) {
            goto found_slot; /* DEBT(GOTO): the structured forms tried put the tail inside the loop */
        }
    }
    return -1;
found_slot:
    p = &list[i];
    *p = id;
    o->cur_used++;
    if (o->slots.max_used < o->cur_used) {
        o->slots.max_used = o->cur_used;
    }
    /* DEBT(FAKE): j is never assigned. On this path the original returns whatever $t2 happens to hold, so the
       result has no defined value. Returning an unassigned local reproduces that code, but in C it is undefined
       behaviour: it matches the bytes, it does not define a result, and a native build must not rely on it. */
    return j;
}

/* Load the work pointer before testing which release path owns it. */
static inline void *slotWorkPointer(ScriptSub *sub)
{
    void **ptr = &sub->work.ptr;
    return *ptr;
}

void opus_prog_off(OpusPool *pool, s16 id)
{
    OpusPool *o;
    s16 *p;
    int v;

    if (D_0054D5E0 != 0) {
        o = &D_0054D5E0->pool;
    } else {
        o = pool;
    }
    p = o->slots.lists[1];
    while ((v = *p) >= 0) {
        if (v == id) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        p++;
    }
    p = o->slots.lists[0];
    while ((v = *p) >= 0) {
        if (v == id) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        p++;
    }
    p = o->slots.lists[2];
    while ((v = *p) >= 0) {
        if (v == id) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        p++;
    }
    return;
found:
    {
        ScriptSub *sub;
        while ((v = p[1]) >= 0) {
            *p = v;
            p++;
        }
        *p = -1;
        sub = &o->slots.subs[id];
        {
            u_long128 *tasks = &sub->tasks.packed;
            *tasks = 0;
        }
        if (slotWorkPointer(sub) != 0) {
            if (sub->drawSelector != 3) {
                op_free(o->heap, sub->work.ptr);
                sub->work.ptr = 0;
            } else {
                o->callbacks->pool.releaseSub(sub);
            }
            sub->work.ptr = 0;
        }
    }
    o->cur_used--;
}

void opus_draw_on(IdList *o, s16 id)
{
    u16 n = o->count - 1;
    s16 *list = o->draw_list;
    int i;

    for (i = 0; i < n; i++) {
        if (list[i] < 0) {
            goto done; /* DEBT(GOTO): break gives a different loop layout */
        }
        if (list[i] == id) {
            return;
        }
    }
done:
    list[i] = id;
}

void opus_draw_off(IdList *o, s16 id) {
    s16 *p = o->draw_list;
    int value;
    while ((value = *p) >= 0) {
        if (value == id) {
            /* DEBT(GOTO): preserve the original search/removal block layout. */
            goto found;
        }
        p++;
    }
    return;
found:
    while ((value = p[1]) >= 0) {
        *p = value;
        p++;
    }
    *p = -1;
}

ScriptSub *opus_no_get(OpusPool *o, ScriptSub *sub, s16 id)
{
    register s32 r2_3_1 __asm__("$3");
    ScriptSub *cur;
    s16 *p;
    int idx;

    if (id >= 0) {
    search:
        p = o->slots.lists[1];
        while ((idx = *p) >= 0) {
            cur = &o->slots.subs[idx];
            p++;
            r2_3_1 = cur->serial;
            if (r2_3_1 == id && cur->resourceIndex == sub->resourceIndex) {
                return cur;
            }
        }
        p = o->slots.lists[0];
        while ((idx = *p) >= 0) {
            cur = &o->slots.subs[idx];
            p++;
            r2_3_1 = cur->serial;
            if (r2_3_1 == id && cur->resourceIndex == sub->resourceIndex) {
                return cur;
            }
        }
        p = o->slots.lists[2];
        while ((idx = *p) >= 0) {
            cur = &o->slots.subs[idx];
            p++;
            r2_3_1 = cur->serial;
            if (r2_3_1 == id && cur->resourceIndex == sub->resourceIndex) {
                return cur;
            }
        }
        return o->slots.subs;
    }
    if (id == -0x100) {
        return sub;
    }
    if (id == -1) {
        cur = &o->slots.subs[sub->parentIndex];
        goto check_live; /* DEBT(GOTO): shares live-check tail with parent-walk loop */
    }
    if (id < -0x3000) {
        if (id >= -0x4FFF) {
            id += (s16)(sub->serial + 0x4000);
            goto search; /* DEBT(GOTO): jumps back to positive-id search */
        }
    }
    if ((id & 0xFF00) == 0xFE00) {
        OpEffectStatus *tbl = owu_eff_status;
        cur = tbl[sub->effectIndex].sub;
        id = (cur->serial & 0x7FF0) | (id & 0xF);
        goto search; /* DEBT(GOTO): jumps back to positive-id search */
    }
    cur = sub;
    while (id < 0) {
        cur = &o->slots.subs[cur->parentIndex];
        id++;
    }
check_live:
    if (cur->tasks.tagged[0] != 0) {
        return cur;
    }
    return o->slots.subs;
}

ScriptSub *opus_get_osu_by_draw(OpusPool *o, ScriptSub *sub, u8 type, int any)
{
    s16 *p;
    ScriptSub *cur;
    s16 idx;
    u8 id;

    if (o == 0) {
        o = D_0054D5E8[0];
        any = 1;
        sub = o->slots.subs;
        goto start; /* DEBT(GOTO): return block sits between the default-arg block and the loop */
    } else {
        goto start; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
found:
    return cur;
start:
    p = o->slots.draw_list;
    id = sub->resourceIndex;
    for (; (idx = *p) >= 0; p++) {
        cur = &o->slots.subs[idx];
        if (cur->drawSelector == type) {
            if (any != 0 || cur->resourceIndex == id) {
                goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
    }
    return 0;
}

/* NAME guess: find slot index of thread's id in its list */
int opus_en_index(ScriptSub *sub) {
    OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
    int n = sub->serial & 7;
    int i;

    if (n < e->targetCount) {
        return n;
    }
    for (i = 0; i < e->targetCount; i++) {
        if (e->targets[i] == sub->characterId) {
            return (u8)i;
        }
    }
    return 0;
}

int opus_get_monster_index(struct Oef2Hdr *v) {
    int i;

    if (v == 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (g_OpusHandlePool.resources[i] == v) {
            return i;
        }
    }
    return -1;
}

int opus_get_monster_gstex(int k) {
    int b = g_OpusHandlePool.textureMask.bits[k];
    int flag;
    int i;

    if (b == 0) {
        return 0;
    }
    flag = b & 1;
    for (i = 0; ; ) {
        if (flag) {
            break;
        }
        i++;
        if (i >= 2) {
            break;
        }
    }
    return ((i << 6) + 0x3F40) & 0xFFC0;
}

int opus_get_monster_gsclut(int k) {
    int b = g_OpusHandlePool.textureMask.bits[k];
    int flag;
    int i;

    if (b == 0) {
        return 0;
    }
    flag = b & 1;
    for (i = 0; ; ) {
        if (flag) {
            break;
        }
        i++;
        if (i >= 2) {
            break;
        }
    }
    return ((i << 3) + 0x3FC0) & 0xFFF8;
}

int opus_get_weapon_index(struct Oef2Hdr *v) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.weapon[i] == v) {
            return i;
        }
    }
    return -1;
}

int opus_get_weapon_index_by_chrid(int v) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.flags[i] == v) {
            return i;
        }
    }
    return -1;
}

struct Oef2Hdr *opus_get_weapon_a_by_chrid(int flag) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_OpusHandlePool.flags[i] == flag) {
            return g_OpusHandlePool.weapon[i];
        }
    }
    return 0;
}

int opus_fullauto_no_get(OpusPool *pool) {
    int n = pool->slots.serial;

    pool->slots.serial = n + 1;
    return n;
}

/* DEBT(TYPE): Ch_GetThickness returns float, but this TU compiled without its prototype (implicit int return converted to float) */
extern int _Ch_GetThickness(Chr *) __asm__("Ch_GetThickness");

float opus_cscale_get(int id, int live)
{
    Chr *chr = owu_chr_hd[id];
    float a;
    float b;
    float m;
    u8 unused[0x10];

    if (live) {
        a = MsGetChrHeight(id);
        b = MsGetChrWidth(id);
    } else {
        a = T6_INTCALL(Ch_GetFixHeight, chr);
        b = _Ch_GetThickness(chr);
    }
    __asm__(".set mips3");
    m = a < b ? b : a;
    __asm__(".set mips4");
    return m / 18.0f;
}

float opus_cheight_get(int id, int live)
{
    u8 unused[0x10]; /* DEBT(PADDING): the original frame has an unused 16-byte local */

    if (live) {
        return MsGetChrHeight(id);
    }
    return T6_INTCALL(Ch_GetFixHeight, owu_chr_hd[id]);
}

float opus_cwidth_get(int id, int in_battle)
{
    if (in_battle) {
        return MsGetChrWidth(id);
    } else {
        return _Ch_GetThickness(owu_chr_hd[id]);
    }
}

float opus_cwidth_scale_get(int id, int in_battle)
{
    float w;

    if (in_battle) {
        w = MsGetChrWidth(id);
    } else {
        w = _Ch_GetThickness(owu_chr_hd[id]);
    }
    return w / 6.0f;
}

int opus_chara_center_check(int a, int b) {
    if (b != 0 && (MsGetChrFly(a) || MsBattleWater())) {
        return 1;
    }
    return 0;
}

void opus_clip_off_all_in_battle(void) {
    int i;

    if (MsBattleChrStart()) {
        for (i = 0; i < 0x20; i++) {
            if (owu_chr_hd[i] != 0) {
                Ch_EnClip(owu_chr_hd[i], 0);
            }
        }
    }
}

void opus_clip_on_all_in_battle(void) {
    int i;

    if (MsBattleChrStart()) {
        for (i = 0; i < 0x20; i++) {
            if (owu_chr_hd[i] != 0) {
                Ch_EnClip(owu_chr_hd[i], 1);
            }
        }
    }
}
