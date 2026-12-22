/* tu_319 0x2a0820-0x2a2220: medium; ~opu (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/op_trail.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_packed_resource.h"

ScriptSub *opus_osu_set(OpusPool *p, ScriptSub *arg, u16 *pc, int key)
{
    int i = opus_prog_on(p, key);
    ScriptSub *b;

    if (i < 0) {
        return 0;
    }
    b = &p->slots.subs[i];
    opus_osu_init(b);
    opus_osu_copy(p, b, arg);
    b->serial = p->slots.serial;
    if ((u16)++p->slots.serial > 0xFFEF) {
        p->slots.serial = -0x8000;
    }
    b->tasks.pc[0] = pc;
    return b;
}

void func_002A08D0(void) {
}

u16 *opu_unit(ScriptThread *th, u16 *pc)
{
    OpusPool *pool;
    ScriptSub *parent;
    ScriptSub *unit;
    int serial;

    if (th->updatesPaused != 0) {
        th->result.self = th;
        return pc + 2;
    }
    pool = &th->pool;
    parent = th->sub;
    unit = &th->pool.slots.subs[opus_prog_on(pool, (th->flags & 0x3000) >> 12)];
    opus_osu_init(unit);
    opus_osu_copy(pool, unit, parent);
    unit->serial = (u16)th->pool.slots.serial;
    serial = (u16)th->pool.slots.serial + 1;
    th->pool.slots.serial = serial;
    if ((u16)serial > 0xFFEF) {
        th->pool.slots.serial = -0x8000;
    }
    unit->tasks.pc[0] = opusJumpAt(pc, 1);
    th->result.unit = unit;
    return pc + 2;
}

u16 *opu_unit_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
    u16 base;
    int i;
    u8 id;
    ScriptSub *b;

    switch ((s16)th->flags & 0xC000) {
    case 0:
        base = (th->pool.slots.serial + 0x10) & 0xFFF0;
        if (base > 0xFF7F) {
            base = 0x8000;
        }
        for (i = 0; i < e->targetCount; i++) {
            opu_unit(th, pc);
            b = th->result.unit;
            id = e->targets[i];
            b->serial = base + i;
            b->characterId = id;
        }
        th->pool.slots.serial = base + 0x10;
        pc += 2;
        break;
    case 0x4000:
        opu_unit(th, pc);
        b = th->result.unit;
        b->serial = sub->serial + pc[2];
        pc += 3;
        break;
    }
    return pc;
}

/* Script parameters are signed halfwords expanded into two float vectors. */
typedef struct {
    s16 xyz[3];
    s16 w;
} OpuPackedParameter;

typedef struct {
    u16 opcode;
    s16 table;
    s16 entry;
} OpuEffectStart;

typedef struct {
    u16 opcode;
    s16 serial;
    union {
        s16 jump;
        s16 fieldOffset;
    } operand;
} OpuSlotCommand;

typedef struct {
    u16 opcode;
    s16 slotOffset;
    u16 task;
    s16 jump;
} OpuTaskRedirect;

typedef struct {
    u16 opcode;
    u8 selector;
    u8 pad;
    OpusMotionOperands operands;
} OpuMotionCommand;

u16 *opu_unit_ex(ScriptThread *th, u16 *pc)
{
    OpuPackedParameter *tbl;
    ScriptSub *b;

    if ((th->flags & 0xF00) == 0) {
        opu_unit(th, pc);
        tbl = (OpuPackedParameter *)opusJumpAt(pc, 2);
        b = th->result.unit;
        pc += 3;
        b->params[0].xyz[0] = tbl[0].xyz[0];
        b->params[0].xyz[1] = tbl[0].xyz[1];
        b->params[0].xyz[2] = tbl[0].xyz[2];
        b->params[0].w = tbl[0].w;
        b->params[1].xyz[0] = tbl[1].xyz[0];
        b->params[1].xyz[1] = tbl[1].xyz[1];
        b->params[1].xyz[2] = tbl[1].xyz[2];
        b->params[1].w = tbl[1].w;
    }
    return pc;
}

u16 *opu_task(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u32 flag = (u32)((s16)th->flags & 0x8000) << 16;
    u8 i = (th->flags & 0x3000) >> 12;

    if (i == 0) {
        for (i = 1; i < OPUS_TASK_COUNT; i++) {
            if (sub->tasks.tagged[i] == 0) {
                goto found; /* DEBT(GOTO): free slot shares the store with the explicit-slot path */
            }
        }
    } else {
found:
        sub->tasks.tagged[i] = (sptr)opusJumpAt(pc, 1) | flag;
        sub->waitTicks[i] = 0;
    }
    return pc + 2;
}

u16 *opu_task_off(ScriptThread *th, u16 *pc) {
    u16 idx = th->flags >> 12;
    ScriptSub *sub = th->sub;

    if (idx == 0) {
        sub->tasks.tagged[3] = 0;
        sub->tasks.tagged[2] = 0;
        sub->tasks.tagged[1] = 0;
    } else {
        sub->tasks.tagged[idx] = 0;
    }
    return pc + 1;
}

u16 *opu_et_eff(ScriptThread *th, u16 *pc)
{
    int unused[4]; /* DEBT(PADDING): the original frame has 16 more bytes */
    OpuEffectStart *start = (OpuEffectStart *)pc;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        opu_et_unit(g_OpusHandlePool.cur, start->table, start->entry, -2);
        pc += 3;
        break;
    case 0x1000:
        op_et_eff_send_signal(-2, 0);
        pc += 2;
        break;
    case 0x2000:
        op_et_eff_off_signal(-2);
        pc += 1;
        break;
    }
    return pc;
}


u16 *opu_unit_etc(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    s16 flags = th->flags;
    int s;
    register void *v1_ptr __asm__("$3");

    switch (flags & 0xF000) {
    case 0: {
        OpuSlotCommand *cmd = (OpuSlotCommand *)pc;
        int id = cmd->serial;
        ScriptSub *p;

        s = cmd->operand.jump;
        p = opus_no_get(pool, sub, id);
        v1_ptr = pool->slots.subs;

        if (p == (ScriptSub *)v1_ptr) {
            if (id != 0) {
                pc += 3;
            } else if (sub == p) {
                pc += 3;
            } else if (p->serial == 0) {
                pc = (u16 *)((u8 *)pc + s);
                break;
            } else {
                pc += 3;
            }
        } else {
            if (sub != p) {
                pc = (u16 *)((u8 *)pc + s);
            } else {
                pc += 3;
            }
        }
        break;
    }
    case 0x1000: {
        ScriptSub *first = pool->slots.subs;
        s16 *tbl = pool->slots.lists[0];
        int idx = (s16)(sub - first);
        int v = *tbl;

        if (v >= 0) {
            pc += 1;
            do {
                if (v == idx) {
                    goto case1_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                v = *++tbl;
            } while (v >= 0);
            return pc;
        }
        pc += 1;
        break;
    case1_found:
        opus_prog_off(pool, v);
        opus_prog_on_id(pool, v, 1);
        th->yieldTicks = 1;
        th->taskIndex = 0;
        th->listCursor--;
        break;
    }
    case 0x2000: {
        OpuSlotCommand *cmd = (OpuSlotCommand *)pc;
        ScriptSub *p = opus_no_get(pool, sub, cmd->serial);

        s = cmd->operand.fieldOffset;
        *OPUS_HALFWORDS_AT(p, s) = (u16)th->slotIndex;
        pc += 3;
        break;
    }
    case 0x3000: {
        OpuTaskRedirect *redirect = (OpuTaskRedirect *)pc;

        s = redirect->slotOffset;
        s = (s16)*OPUS_HALFWORDS_AT(sub, s);
        if (s != 0) {
            register int sh __asm__("$5") = s * (int)sizeof(ScriptSub); /* DEBT(REG): Scale the slot number in a1 before adding the pool base. */
            int task = redirect->task;
            register ScriptSub *first __asm__("$4") = pool->slots.subs; /* DEBT(REG): Load the first slot in a0 before reusing it for the old task. */
            u32 mask = 0x80000000;
            int off = redirect->jump;
            register ScriptSub *base __asm__("$2") = (ScriptSub *)((u8 *)first + sh); /* DEBT(REG): Keep the target slot base in v0 for both task fields. */
            register u8 *bp __asm__("$6"); /* DEBT(REG): Keep the per-task byte address in a2 until the final store. */
            uptr old;
            int one;
            uptr nv;
            s = task & (OPUS_TASK_COUNT - 1);
            v1_ptr = &base->tasks.tagged[s];
            __asm__(""); /* DEBT(ORDER): Compute the command address before the counter address. */
            bp = (u8 *)base + s;
            __asm__ volatile("" : "+r"(v1_ptr) : "r"(bp)); /* DEBT(ORDER): Keep both task addresses and the branch operands live before the load. */
            old = *(sptr *)v1_ptr;
            one = 1;
            nv = old & mask;
            nv = (uptr)pc + nv + off;
            *(sptr *)v1_ptr = nv;
            bp[offsetof(ScriptSub, waitTicks)] = one;
        }
        pc += 4;
        break;
    }
    case 0x4000: {
        OpTimedHandler fn = pool->callbacks->timed;
        s = (s16)pc[1];

        if (s == 0) {
            op_func_before_ot_set(fn, 0, 0, 1);
        }
        if (s == 1) {
            op_func_after_ot3d_set(fn, 0, 0, 1);
        }
        if (s == 2) {
            op_func_before_wot_set(fn, 0, 0, 1);
        }
        if (s == 3) {
            op_func_final_set(fn, 0, 0, 1);
        }
        pc += 2;
        break;
    }
    case 0x5000:
        {
            u32 trig = th->flags & 0x800;
            trig <<= 16;
            op_wot_triger(trig >> 16);
        }
        pc += 1;
        break;
    }
    return pc;
}

u16 *ope_fin(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int mode;
    OpuMotionCommand *motion = (OpuMotionCommand *)pc;

    sub->updateSelector = motion->selector;
    mode = sub->updateSelector;
    sub->motion.id[0] = motion->operands.id[0];
    sub->motion.id[1] = motion->operands.id[1];
    switch (mode) {
    case 8:
    case 9:
        sub->params[1].xyz[0] = sub->pos[0] * 16.0f;
        sub->params[1].xyz[1] = sub->pos[1] * 16.0f;
        sub->params[1].xyz[2] = sub->pos[2] * 16.0f;
        break;
    case 11:
        sub->interpolationStartX = sub->pos[0];
        sub->params[1].xyz[1] = sub->pos[1];
        sub->params[1].xyz[2] = sub->pos[2];
        break;
    }
    return pc + 4;
}

extern void op_free(void *, void *);
extern int op_vector_m_to(void *, void *, void *);

typedef struct {
    u16 opcode;
    s16 count;
    s16 serialsOffset;
    s16 mode;
} OpuSplineBuild;

typedef struct {
    u16 opcode;
    s16 source;
    s16 scale;
} OpuSplineSample;

u16 *opu_spl(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpuSplBuf *buf;
    s16 i;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        const OpuSplineBuild *cmd = (const OpuSplineBuild *)pc;
        OpuSplBuf *b;
        s16 n;
        s16 mode;
        s16 *tbl;
        OpuSplinePoint *dst;

        n = cmd->count;
        op_free(th->pool.heap, sub->work.ptr);
        b = op_malloc(th->pool.heap, sizeof(OpuSplBuf) + n * (sizeof(OpuSplinePoint) + 4 * sizeof(float)));
        sub->work.spline = b;
        buf = b;
        buf->count = n;
        buf->path.points = (OpuSplinePoint *)(buf + 1);
        buf->table = (float *)(buf->path.points + n);
        dst = buf->path.points;
        tbl = (s16 *)((u8 *)pc + cmd->serialsOffset);
        mode = cmd->mode;
        for (i = 0; i < n; i++, tbl++) {
            ScriptSub *t = opus_no_get(&th->pool, sub, *tbl);
            if (mode == 0) {
                dst->x = t->params[1].xyz[0];
                dst->y = t->params[1].xyz[1];
                dst->z = t->params[1].xyz[2];
            } else {
                dst->x = t->pos[0];
                dst->y = t->pos[1];
                dst->z = t->pos[2];
            }
            dst++;
        }
        pc += 4;
        op_spline_xyz_table(b->table, b->path.values, n);
        if (mode == 0) {
            b->local = 1;
        } else {
            b->local = 0;
        }
        break;
    }
    case 0x1000: {
        const OpuSplineSample *cmd = (const OpuSplineSample *)pc;
        ScriptSub *t;
        i = cmd->source;
        if (i != 0) {
            t = opus_no_get(&th->pool, sub, i);
        } else {
            t = sub;
        }
        buf = t->work.spline;
        op_spline_xyz(th->result.values[0], sub->params[1].w * (1.0f / 256.0f), buf->path.values, buf->table, buf->count);
        if (cmd->scale == 0) {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 1.0f);
        } else {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
        pc += 3;
        break;
    }
    case 0x2000: {
        const OpuSplineSample *cmd = (const OpuSplineSample *)pc;
        ScriptSub *t;
        float f;
        i = cmd->source;
        if (i != 0) {
            t = opus_no_get(&th->pool, sub, i);
        } else {
            t = sub;
        }
        buf = t->work.spline;
        f = sub->params[1].w;
        op_spline_xyz(th->result.values[0], f * (1.0f / 256.0f), buf->path.values, buf->table, buf->count);
        if (sub->velocity[1].w == 0.0f) {
            f += 0.000001f;
        } else {
            f += sub->velocity[1].w;
        }
        op_spline_xyz(th->result.values[1], f * (1.0f / 256.0f), buf->path.values, buf->table, buf->count);
        if (cmd->scale == 0) {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 1.0f);
        } else {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
            op_xyz_scale(th->result.values[1], th->result.values[1], 16.0f);
        }
        op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
        op_xyz_scale(th->result.values[1], th->result.values[1], 0.0625f);
        op_vector_m_to(th->m40, sub->pos, th->result.values[1]);
        op_mul_m(sub->data.localMatrix, th->localMatrix, th->m40);
        pc += 3;
        break;
    }
    case 0x3000:
        sub->updateSelector = 10;
        sub->motion.id[0] = pc[1];
        sub->motion.id[1] = pc[2];
        pc += 3;
        break;
    }
    return pc;
}

u16 *ope_anm(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ShapeAnimation *a = (ShapeAnimation *)op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, 4, pc[1]);

    sub->drawSelector = 1;
    sub->data.draw.flags = 0x80;
    sub->data.draw.mode.drawId = 0x48;
    sub->data.draw.playback.anim.animation = a;
    sub->data.draw.playback.anim.scale = 0x100;
    sub->data.draw.playback.anim.rotation = 0;
    sub->data.draw.params.word = 0;
    {
        u8 *p = sub->a8.ub;
        p[0] = ((s16)th->flags & 0xE000) >> 13;
        p[1] = (th->flags & 0xE00) >> 9;
        p[2] = *(u8 *)&th->flags - 0x24;
    }
    opus_draw_on(&th->pool.slots, th->slotIndex);
    sub->data.draw.playback.anim.current = a->frames;
    sub->data.draw.playback.anim.packet = (OpShapePacket *)(a->frames[0].offset + (sptr)a);
    sub->data.draw.playback.anim.index = 0xFFFF;
    sub->data.draw.playback.anim.delay = 0x200;
    sub->data.draw.playback.anim.tick = 0x200;
    return pc + 2;
}

u16 *opu_anm_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    int a;
    int b;
    s16 v;
    float f;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->data.draw.flags |= 0x8000;
        pc += 1;
        break;
    case 0x1000:
        a = ((u8 *)pc)[2];
        b = ((u8 *)pc)[3];
        if (a != 0) {
            f = *OPUS_FLOAT_AT(sub, a); /* DEBT(FAKE): temp f only on this path (keeps it in $f20) */
            sub->data.draw.playback.anim.scale = f;
        }
        if (b != 0) {
            sub->data.draw.playback.anim.rotation = *OPUS_FLOAT_AT(sub, b);
        }
        pc += 3;
        break;
    case 0x2000:
        v = pc[1];
        if (flags & 0x200) {
            f = v;
            v = f * opus_cwidth_scale_get(sub->characterId, th->inBattle);
        }
        sub->data.draw.params.half[1] = v;
        pc += 2;
        break;
    case 0x3000:
        sub->data.draw.params.half[0] = pc[1];
        pc += 2;
        break;
    }
    return pc;
}

u16 *opu_otz(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    s16 val = pc[1];

    if (th->flags & 0x1000) {
        sub->data.draw.params.half[0] = val;
    } else {
        sub->data.draw.params.half[1] = val;
    }
    return pc + 2;
}

u16 *opu_alpha(ScriptThread *th, u16 *pc) {
    th->sub->data.draw.mode.drawId = pc[1];
    return pc + 2;
}

#include "vu0.h"

#define OPU_PACK_COLOR(rgba, sub) do { \
    VU0_LQC2(31, 0x40, sub); \
    VU0_CTC2_NI(21, 0x437F0000); \
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0"); \
    VU0_OP("vminii.xyzw $vf31, $vf31, I"); \
    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30"); \
    VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
    VU0_QMFC2_NI(rgba, 31); \
    MMI_OP2Z("ppach", rgba, rgba); \
    MMI_OP2Z("ppacb", rgba, rgba); \
} while (0)

void ope_flash_final(void *slot, void *command);

u16 *ope_flash(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    sub->a8.operands[0] = pc[1];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->drawSelector = 4;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    case 0x1000: {
        register u32 rgba __asm__("$7"); /* DEBT(REG): Pack the VU color in a3 before loading the command arguments. */
        u32 arg;
        u32 color;
        OPU_PACK_COLOR(rgba, sub);
        arg = ((u8 *)pc)[2];
        __asm__ volatile("move %0, %1" : "=&r"(color) : "r"(rgba));
        op_flash_path3(color, arg, ((u8 *)pc)[3]);
        break;
    }
    case 0x2000:
        op_func_final_set(ope_flash_final, sub, pc, 1);
        break;
    }
    return pc + 2;
}

void ope_flash_final(void *slot, void *command)
{
    ScriptSub *sub = slot;
    u8 *params = command;
    register u32 rgba __asm__("$3"); /* DEBT(REG): rgba in $3 holds the packed command color held until the conversion call. */
    u32 arg;
    u32 color;
    OPU_PACK_COLOR(rgba, sub);
    arg = params[3];
    __asm__ volatile("move %0, %1" : "=&r"(color) : "r"(rgba));
    op_flash_path3(color, params[2], arg);
}


u16 *ope_anm_sippo(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ShapeAnimation *a = op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, 4, pc[1]);
    int i;
    int cnt;
    int extra;
    int base_sz;
    u8 *cur;

    opus_draw_on(&th->pool.slots, th->slotIndex);
    sub->data.draw.flags = 0x80;
    sub->data.draw.mode.drawId = 0x48;
    sub->data.draw.params.word = 0;
    sub->data.draw.playback.yodare.count = 0;

    {
        ShapeFrame *p = a->frames;
        ShapeFrame *p0 = p;
        int sum = 0;
        int sz;

        for (i = 0; i < a->packetCount; i++) {
            sum += p->duration;
            p++;
        }
        sum /= 256;
        sub->data.draw.playback.yodare.count = sum;
        sz = (sum * (int)sizeof(OpShapePacket *) + 0xF) & 0x7FFFFFF0;
        cnt = (s16)pc[2];
        extra = cnt * (int)sizeof(OpFifoPoint);
        base_sz = extra + sizeof(OpPointFifo);
        if ((th->flags & 0x1000) == 0) {
            extra = 0;
        }
        sub->work.fifo = op_malloc(th->pool.heap, base_sz + sz + extra);
        op_mfifo_init(sub->work.fifo, 0, 0x8001, cnt);
        {
            u8 *base = sub->work.bytes;
            p = p0;
            i = 0;
            cur = (base + base_sz) + extra;
            sub->data.draw.playback.yodare.packets = (OpShapePacket **)cur;
            for (; i < a->packetCount; i++) {
                OpShapePacket *ent = shapePacketAt(a, p->offset);
                int j;
                for (j = 0; j < p->duration; j += 0x100) {
                    *(OpShapePacket **)cur = ent;
                    cur += sizeof(OpShapePacket *);
                }
                p++;
            }
        }
    }

    switch (th->flags & 0xF000) {
    case 0x0000:
        sub->drawSelector = 10;
        pc += 3;
        break;
    case 0x1000: {
        u8 *base;
        sub->drawSelector = 17;
        op_mfifo_reset_data(sub->work.fifo, sub->pos, 0);
        base = sub->work.bytes;
        cur = base + base_sz;
        for (i = 0; i < cnt; i++) {
            *(u_long128 *)cur = *(u_long128 *)sub->pos;
            cur += sizeof(u_long128);
        }
        sub->a8.operands[0] = pc[3];
        sub->a8.operands[1] = pc[4];
        if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
            sub->flags.events |= 1;
        }
        pc += 5;
        break;
    }
    }
    return pc;
}

u16 *ope_anmm(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *orig_sub = sub;
    OppAnimList *list;
    AnimWork *entry;
    s32 step;

    switch (th->flags & 0x7000) {
    case 0x0000: {
        u16 cnt;

        sub->drawSelector = OPUS_ANIM_LIST_DRAW;
        cnt = pc[1];
        {
            OppAnimList *p = op_malloc(th->pool.heap, cnt * sizeof(AnimWork) + sizeof(OppAnimList) + sizeof(AnimWork));
            sub->work.animations = p;
            list = p;
        }
        list->count = cnt;
        entry = list->entries;
        list->writeCursor = 0;
        list->drawParams.half[0] = sub->data.draw.params.half[0];
        list->drawParams.half[1] = sub->data.draw.params.half[1];
        list->color.word = sub->data.draw.color.word;
        sub->a8.animations = list;
        while (cnt != 0) {
            entry->pc = 0;
            cnt--;
            entry++;
        }
        opus_draw_on(&th->pool.slots, th->slotIndex);
        pc += 2;
        break;
    }
    case 0x1000:
        step = 4;
    common:
        if (th->updatesPaused == 0) {
            if (sub->drawSelector == OPUS_ANIM_LIST_DRAW) {
                u16 cur;
                u16 max;
                u32 next_cur;
                u32 idx;

                list = sub->a8.animations;
                cur = list->writeCursor;
                max = list->count;
                next_cur = cur + 1;
                idx = cur % max;

                list->writeCursor = next_cur;
                entry = &list->entries[idx];
                MMI_SQ_ZERO(0, entry);
                {
                    s32 v = (s16)pc[1];
                    entry->control.state.commandDelay = 1;
                    entry->animation = 0;
                    entry->pc = (u8 *)pc + v;
                    /* SQ aligns down to clear the final quadword, including subIndex. */
                    MMI_SQ_ZERO(0x4C, entry);
                    {
                        register u32 d __asm__("$3") = ((uptr)orig_sub - (uptr)th->pool.slots.subs) / sizeof(ScriptSub); /* DEBT(REG): Compute the source slot in v1 before storing its low half. */
                        entry->subIndex = d;
                    }
                    __asm__(""); /* DEBT(ORDER): Commit the slot index before loading the motion vectors. */
                    {
                        u_long128 q;
                        q = OPUS_PARAM_QUAD(orig_sub->velocity[1]);
                        entry->velocity.quad = q;
                        q = OPUS_PARAM_QUAD(orig_sub->acceleration[1]);
                        entry->acceleration.quad = q;
                    }
                    v = (s16)th->flags;
                    v &= 0x8000;
                    if (v) {
                        op_xyz_scale(entry->position.parts.xyz, orig_sub->pos, 16.0f);
                    } else {
                        entry->position.quad = OPUS_PARAM_QUAD(orig_sub->params[1]);
                    }
                }
            }
            /* DEBT(FAKE): Preserve the original unconditional store. If the target
             * lacks draw selector 9, entry is uninitialized on this path. */
            entry->acceleration.parts.angle.word = 0;
        }
        pc = (u16 *)((u8 *)pc + step);
        break;
    case 0x2000:
        sub = opus_no_get(&th->pool, sub, (s16)pc[2]);
        step = 6;
        goto common; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    return pc;
}

u16 *opu_rgba(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    register s16 *s0 __asm__("$16") = pc; /* DEBT(REG): Advance the color command in s0 across lookups. */
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    register ScriptSub *p __asm__("$3"); /* DEBT(REG): Use v1 for the VU load base after slot lookup. */
    u32 rgba;

    switch (th->flags >> 12) {
    case 0:
        p = opus_no_get(pool, sub, s0[1]);
        __asm__ volatile("lqc2 $vf31, 0x40(%0)" : : "r"(p) : "memory");
        s0 += 2;
        break;
    case 1:
        p = opus_no_get(pool, sub, s0[1]);
        __asm__ volatile("ctc2.ni %0, $vi21" : : "r"(0x3C000000));
        __asm__ volatile("lqc2 $vf31, 0x40(%0)" : : "r"(p) : "memory");
        __asm__ volatile("vmulw.xyz $vf31, $vf31, $vf31w");
        __asm__ volatile("vmuli.xyz $vf31, $vf31, I");
        th->result.words[3] = 0x43000000;
        __asm__ volatile("lqc2     $vf30, 0(%0)\n"
                         "vmove.w  $vf31, $vf30"
                         :
                         : "r"(th)
                         : "memory");
        s0 += 2;
        break;
    case 2:
        th->result.words[0] = s0[1];
        th->result.words[1] = s0[2];
        th->result.words[2] = s0[3];
        th->result.words[3] = s0[4];
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "vitof0.xyzw $vf31, $vf31"
                         :
                         : "r"(th)
                         : "memory");
        s0 += 5;
        break;
    case 3:
        __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(sub) : "memory");
        s0 += 1;
        break;
    case 4:
        p = opus_no_get(pool, sub, s0[1]);
        __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(p) : "memory");
        s0 += 2;
        break;
    case 5:
        th->result.words[0] = sub->data.draw.color.channel[0];
        th->result.words[1] = sub->data.draw.color.channel[1];
        th->result.words[2] = sub->data.draw.color.channel[2];
        th->result.words[3] = s0[1];
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "vitof0.xyzw $vf31, $vf31"
                         :
                         : "r"(th)
                         : "memory");
        s0 += 2;
        break;
    }

    __asm__ volatile("ctc2.ni  %1, $vi21\n"
                     "vsub.xyzw $vf30, $vf0, $vf0\n"
                     "vminii.xyzw $vf31, $vf31, I\n"
                     "vmax.xyzw $vf31, $vf31, $vf30\n"
                     "vftoi0.xyzw $vf31, $vf31\n"
                     "qmfc2.ni %0, $vf31\n"
                     "ppach    %0, $0, %0\n"
                     "ppacb    %0, $0, %0"
                     : "=r"(rgba)
                     : "r"(0x437F0000));
    sub->data.draw.color.word = rgba;
    return (u16 *)s0;
}

void yiSetRenderParam(s32);
void yiSetPaletteHsv(float, float, float, float);
void yiSetPaletteMulAdd(float, float, float, float, float, float);
void YiRenderStatus_clearBit8(void);
void yiApplyPaletteMulAdd(const float *mul, const float *add);
void opus_map_rgba_free(void);
void opus_map_back_color_restore(void);
void opus_map_back_color_set(const float *rgba);

u16 *opu_rgba_map(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch (th->flags & 0xF000) {
    case 0x0000:
        __asm__ volatile("lqc2 $vf31, 0x40(%0)" : : "r"(sub) : "memory");
        pc += 1;
        break;
    case 0x1000:
        opus_map_rgba_free();
        return pc + 1;
    case 0x2000:
        yiRenderDisable(4);
        yiRenderEnable(1);
        th->result.vectors[0].x = th->result.vectors[0].y = th->result.vectors[0].z = th->result.vectors[0].w = 1.0f;
        yiSetColorScale(th->result.values[0]);
        ((void (*)(void *))opus_map_back_color_restore)(sub->params[1].xyz);
        return pc + 1;
    case 0x3000:
        yiRenderEnable(4);
        yiRenderDisable(1);
        MMI_SQ_ZERO(0, th);
        yiSetColorScale(th->result.values[0]);
        opus_map_back_color_set(th->result.values[0]);
        return pc + 1;
    case 0x4000:
        yiSetRenderParam(4);
        yiSetPaletteHsv(
            sub->params[1].xyz[0] * (1.0f / 4096.0f),
            sub->params[1].xyz[1] * (1.0f / 4096.0f),
            sub->params[1].xyz[2] * (1.0f / 4096.0f),
            sub->params[0].w * (1.0f / 4096.0f));
        return pc + 1;
    case 0x5000:
    case 0xA000:
        YiRenderStatus_clearBit8();
        return pc + 1;
    case 0x6000:
        opus_map_back_color_set(sub->params[1].xyz);
        return pc + 1;
    case 0x7000:
        yiSetDrawMask(yiGetDrawMask() | 4);
        return pc + 1;
    case 0x8000:
        yiSetDrawMask(yiGetDrawMask() & 0xFFFFFFFBu);
        return pc + 1;
    case 0x9000:
        yiSetRenderParam(8);
        yiSetPaletteMulAdd(
            sub->params[1].xyz[0] * (1.0f / 256.0f),
            sub->params[1].xyz[1] * (1.0f / 256.0f),
            sub->params[1].xyz[2] * (1.0f / 256.0f),
            sub->params[0].xyz[0] * (1.0f / 16.0f),
            sub->params[0].xyz[1] * (1.0f / 16.0f),
            sub->params[0].xyz[2] * (1.0f / 16.0f));
        return pc + 1;
    case 0xB000: {
        float c[4];
        float p[4];
        c[0] = sub->params[1].xyz[0] * (1.0f / 256.0f);
        c[1] = sub->params[1].xyz[1] * (1.0f / 256.0f);
        c[2] = sub->params[1].xyz[2] * (1.0f / 256.0f);
        c[3] = 1.0f;
        p[0] = sub->params[0].xyz[0] * (1.0f / 16.0f);
        p[1] = sub->params[0].xyz[1] * (1.0f / 16.0f);
        p[2] = sub->params[0].xyz[2] * (1.0f / 16.0f);
        p[3] = 1.0f;
        yiApplyPaletteMulAdd(c, p);
        YiRenderStatus_clearBit8();
        return pc + 1;
    }
    }
    __asm__ volatile("lui      $2, 0x3f80\n\t"
                     "lui      $3, 0x3c00\n\t"
                     "ctc2.ni  $2, $vi21\n\t"
                     "qmtc2.ni $3, $vf29\n\t"
                     "vmulx.xyzw $vf31, $vf31, $vf29x\n\t"
                     "vsub.xyzw $vf30, $vf0, $vf0\n\t"
                     "vminii.xyzw $vf31, $vf31, I\n\t"
                     "vmax.xyzw $vf31, $vf31, $vf30\n\t"
                     "sqc2     $vf31, 0(%0)"
                     :
                     : "r"(th)
                     : "$2", "$3", "memory");
    yiRenderEnable(4);
    yiSetColorScale(th->result.values[0]);
    return pc;
}

void opus_map_rgba_free(void)
{
    float v[8]; /* DEBT(PADDING): only the first 4 floats are used, 32 bytes needed for the frame */

    v[0] = v[1] = v[2] = v[3] = 1.0f;
    yiRenderDisable(4);
    yiSetColorScale(v);
    opus_map_back_color_restore();
}

void opus_map_back_color_restore(void) {
    if (D_00703FF0.hasSavedBackColor) {
        yiSetBackColor(D_00703FF0.savedBackColor);
        D_00703FF0.hasSavedBackColor = 0;
    }
}

void opus_map_back_color_set(const float *rgba) {
    s32 sp[4];
    if (D_00703FF0.hasSavedBackColor == 0) {
        D_00703FF0.hasSavedBackColor = 1;
        yiGetBackColor(D_00703FF0.savedBackColor);
    }
    sp[0] = (s32)rgba[0];
    sp[1] = (s32)rgba[1];
    sp[2] = (s32)rgba[2];
    sp[3] = (s32)rgba[3];
    yiSetBackColor(sp);
}
