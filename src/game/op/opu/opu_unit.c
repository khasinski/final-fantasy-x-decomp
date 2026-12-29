/* tu_319 0x2a0820-0x2a2220: medium; ~opu (config/tu_map.tsv) */
/* Commands of the effect scripts, called by opu_main_host in opus.c. They create script units, one per target
 * if wanted, and extra tasks in a unit; choose the motion type of a unit or move it along a spline; and start a shape
 * animation, a trail of shapes along its past positions, an animation list or a full-screen flash. The last group
 * sets the color of a unit and of the map with its background color, which can be restored. */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/op_trail.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_packed_resource.h"
#include "opu_vu0.h"

VU0_CHECK_OFFSET(ScriptSub, params, 0x30);
VU0_CHECK_OFFSET(AnimWork, finishArgs, 0x40);

/* A free unit of the pool as a copy of parent, with pc as its first task, in one of the execution lists. NULL if no unit is free. */
ScriptSub *opus_osu_set(OpusPool *pool, ScriptSub *parent, u16 *pc, int list)
{
    int slot = opus_prog_on(pool, list);
    ScriptSub *unit;

    if (slot < 0) {
        return 0;
    }
    unit = &pool->slots.subs[slot];
    opus_osu_init(unit);
    opus_osu_copy(pool, unit, parent);
    unit->serial = pool->slots.serial;
    if ((u16)++pool->slots.serial > 0xFFEF) {
        pool->slots.serial = -0x8000;
    }
    unit->tasks[0] = pc;
    return unit;
}

void func_002A08D0(void) {
}

/* Starts a unit at the jump target. In a paused tick the result is the thread itself, which later commands may write to. */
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
    unit->tasks[0] = opusJumpAt(pc, 1);
    th->result.unit = unit;
    return pc + 2;
}

/* 0: one unit for each target of the effect, with serials that follow each other from a multiple of 16.
 * 0x4000: one unit with a serial relative to that of this unit. */
u16 *opu_unit_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];
    u16 firstSerial;
    int i;
    u8 target;
    ScriptSub *unit;

    switch ((s16)th->flags & 0xC000) {
    case 0:
        firstSerial = (th->pool.slots.serial + 0x10) & 0xFFF0;
        if (firstSerial > 0xFF7F) {
            firstSerial = 0x8000;
        }
        for (i = 0; i < effect->targetCount; i++) {
            opu_unit(th, pc);
            unit = th->result.unit;
            target = effect->targets[i];
            unit->serial = firstSerial + i;
            unit->characterId = target;
        }
        th->pool.slots.serial = firstSerial + 0x10;
        pc += 2;
        break;
    case 0x4000:
        opu_unit(th, pc);
        unit = th->result.unit;
        unit->serial = sub->serial + pc[2];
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

/* opu_unit, then both parameter vectors from the packed table at the second jump target */
u16 *opu_unit_ex(ScriptThread *th, u16 *pc)
{
    OpuPackedParameter *packed;
    ScriptSub *unit;

    if ((th->flags & 0xF00) == 0) {
        opu_unit(th, pc);
        packed = (OpuPackedParameter *)opusJumpAt(pc, 2);
        unit = th->result.unit;
        pc += 3;
        unit->params[0].xyz[0] = packed[0].xyz[0];
        unit->params[0].xyz[1] = packed[0].xyz[1];
        unit->params[0].xyz[2] = packed[0].xyz[2];
        unit->params[0].w = packed[0].w;
        unit->params[1].xyz[0] = packed[1].xyz[0];
        unit->params[1].xyz[1] = packed[1].xyz[1];
        unit->params[1].xyz[2] = packed[1].xyz[2];
        unit->params[1].w = packed[1].w;
    }
    return pc;
}

/* Starts a task of this unit at the jump target, in the task slot of the flags. 0 takes the first free slot from 1 on. */
u16 *opu_task(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u32 secondPass = (u32)((s16)th->flags & 0x8000) << 16;
    u8 task = (th->flags & 0x3000) >> 12;

    if (task == 0) {
        for (task = 1; task < OPUS_TASK_COUNT; task++) {
            if (sub->tasks[task] == 0) {
                goto found; /* DEBT(GOTO): free slot shares the store with the explicit-slot path */
            }
        }
    } else {
found:
        sub->tasks[task] = (u16 *)((sptr)opusJumpAt(pc, 1) | secondPass);
        sub->waitTicks[task] = 0;
    }
    return pc + 2;
}

/* Stops one task, or with 0 all tasks but the first */
u16 *opu_task_off(ScriptThread *th, u16 *pc) {
    u16 task = th->flags >> 12;
    ScriptSub *sub = th->sub;

    if (task == 0) {
        sub->tasks[3] = 0;
        sub->tasks[2] = 0;
        sub->tasks[1] = 0;
    } else {
        sub->tasks[task] = 0;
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

/* 0: jump if another unit has the serial. opus_no_get gives slot 0 if there is none, so serial 0 is compared once more.
 * 0x1000: move this unit from the first execution list to the second. 0x2000: store the own slot number in a field of
 * another unit. 0x3000: let a task of the unit whose slot number stands in a field go on elsewhere. 0x4000: hand the timed
 * callback of the pool to op_func_before_ot (0), _after_ot3d (1), _before_wot (2) or _final (3). 0x5000: op_wot_triger. */
u16 *opu_unit_etc(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    s16 flags = th->flags;
    ScriptSub *other;
    int operand; /* one variable for the operands of all cases */

    switch (flags & 0xF000) {
    case 0: {
        OpuSlotCommand *cmd = (OpuSlotCommand *)pc;
        int id = cmd->serial;

        operand = cmd->operand.jump;
        other = opus_no_get(pool, sub, id);
        if (other == pool->slots.subs) {
            if (id != 0) {
                pc += 3;
            } else if (sub == other) {
                pc += 3;
            } else if (other->serial == 0) {
                pc = OPUS_HALFWORDS_AT(pc, operand);
                break;
            } else {
                pc += 3;
            }
        } else {
            if (sub != other) {
                pc = OPUS_HALFWORDS_AT(pc, operand);
            } else {
                pc += 3;
            }
        }
        break;
    }
    case 0x1000: {
        ScriptSub *first = pool->slots.subs;
        s16 *list = pool->slots.lists[0];
        int self = (s16)(sub - first);
        int slot = *list;

        if (slot >= 0) {
            pc += 1;
            do {
                if (slot == self) {
                    goto case1_found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                slot = *++list;
            } while (slot >= 0);
            return pc;
        }
        pc += 1;
        break;
    case1_found:
        opus_prog_off(pool, slot);
        opus_prog_on_id(pool, slot, 1);
        th->yieldTicks = 1;
        th->taskIndex = 0;
        th->listCursor--;
        break;
    }
    case 0x2000: {
        OpuSlotCommand *cmd = (OpuSlotCommand *)pc;

        other = opus_no_get(pool, sub, cmd->serial);
        operand = cmd->operand.fieldOffset;
        *OPUS_HALFWORDS_AT(other, operand) = (u16)th->slotIndex;
        pc += 3;
        break;
    }
    case 0x3000: {
        OpuTaskRedirect *redirect = (OpuTaskRedirect *)pc;

        operand = redirect->slotOffset;
        operand = (s16)*OPUS_HALFWORDS_AT(sub, operand); /* slot number, then the task */
        if (operand != 0) {
            uptr next;

            other = pool->slots.subs + operand;
            operand = redirect->task & (OPUS_TASK_COUNT - 1);
            next = (sptr)other->tasks[operand] & OPUS_PC_SECOND_PASS;
            next = (uptr)pc + next + redirect->jump;
            other->tasks[operand] = (u16 *)next;
            other->waitTicks[operand] = 1;
        }
        pc += 4;
        break;
    }
    case 0x4000: {
        OpTimedHandler callback = pool->callbacks->timed;
        operand = (s16)pc[1];

        if (operand == 0) {
            op_func_before_ot_set(callback, 0, 0, 1);
        }
        if (operand == 1) {
            op_func_after_ot3d_set(callback, 0, 0, 1);
        }
        if (operand == 2) {
            op_func_before_wot_set(callback, 0, 0, 1);
        }
        if (operand == 3) {
            op_func_final_set(callback, 0, 0, 1);
        }
        pc += 2;
        break;
    }
    case 0x5000:
        {
            u32 trigger = th->flags & 0x800;
            trigger <<= 16;
            op_wot_triger(trigger >> 16);
        }
        pc += 1;
        break;
    }
    return pc;
}

/* Selects how the unit moves (updateSelector) and the two operands of that motion. Some motions start at the position of now. */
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

void op_vector_m_to(float *a, void *b, void *c);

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

/* 0: build a spline through the units of a list (mode 0: their parameters, 16 to a unit of length; else their positions).
 * 0x1000: go to the point params[1].w / 256 of it. 0x2000: the same, and turn along the curve. 0x3000: do it on every tick. */
u16 *opu_spl(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpuSplBuf *spline;
    s16 i;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        const OpuSplineBuild *cmd = (const OpuSplineBuild *)pc;
        OpuSplBuf *created;
        s16 count;
        s16 mode;
        s16 *serials;
        OpuSplinePoint *point;

        count = cmd->count;
        op_free(th->pool.heap, sub->work.ptr);
        created = op_malloc(th->pool.heap, sizeof(OpuSplBuf) + count * (sizeof(OpuSplinePoint) + 4 * sizeof(float)));
        sub->work.spline = created;
        spline = created;
        spline->count = count;
        spline->path.points = (OpuSplinePoint *)(spline + 1);
        spline->table = (float *)(spline->path.points + count);
        point = spline->path.points;
        serials = (s16 *)((u8 *)pc + cmd->serialsOffset);
        mode = cmd->mode;
        for (i = 0; i < count; i++, serials++) {
            ScriptSub *source = opus_no_get(&th->pool, sub, *serials);
            if (mode == 0) {
                point->x = source->params[1].xyz[0];
                point->y = source->params[1].xyz[1];
                point->z = source->params[1].xyz[2];
            } else {
                point->x = source->pos[0];
                point->y = source->pos[1];
                point->z = source->pos[2];
            }
            point++;
        }
        pc += 4;
        op_spline_xyz_table(created->table, created->path.values, count);
        if (mode == 0) {
            created->local = 1;
        } else {
            created->local = 0;
        }
        break;
    }
    case 0x1000: {
        const OpuSplineSample *cmd = (const OpuSplineSample *)pc;
        ScriptSub *source;
        i = cmd->source;
        if (i != 0) {
            source = opus_no_get(&th->pool, sub, i);
        } else {
            source = sub;
        }
        spline = source->work.spline;
        op_spline_xyz(th->result.values[0], sub->params[1].w * (1.0f / 256.0f), spline->path.values, spline->table, spline->count);
        if (cmd->scale == 0) {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 1.0f);
        } else {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
        pc += 3;
        break;
    }
    case 0x2000: {
        const OpuSplineSample *cmd = (const OpuSplineSample *)pc;
        ScriptSub *source;
        float position;
        i = cmd->source;
        if (i != 0) {
            source = opus_no_get(&th->pool, sub, i);
        } else {
            source = sub;
        }
        spline = source->work.spline;
        position = sub->params[1].w;
        op_spline_xyz(th->result.values[0], position * (1.0f / 256.0f), spline->path.values, spline->table, spline->count);
        if (sub->velocity[1].w == 0.0f) {
            position += 0.000001f;
        } else {
            position += sub->velocity[1].w;
        }
        op_spline_xyz(th->result.values[1], position * (1.0f / 256.0f), spline->path.values, spline->table, spline->count);
        if (cmd->scale == 0) {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 1.0f);
        } else {
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
            op_xyz_scale(th->result.values[1], th->result.values[1], 16.0f);
        }
        op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
        op_xyz_scale(th->result.values[1], th->result.values[1], 1.0f / 16.0f);
        op_vector_m_to(th->workMatrix.values[0], sub->pos, th->result.values[1]);
        op_mul_m(sub->data.localMatrix, th->localMatrix, th->workMatrix.values);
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

/* Draws the unit as a shape animation, see opp_anm */
u16 *ope_anm(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ShapeAnimation *animation = (ShapeAnimation *)op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, OEF2_TABLE_MODELS, pc[1]);

    sub->drawSelector = 1;
    sub->data.draw.flags = OPP_SHAPE_DEFAULT_FLAGS;
    sub->data.draw.mode.alphaBlend = 0x48;
    sub->data.draw.playback.anim.animation = animation;
    sub->data.draw.playback.anim.scale = 0x100;
    sub->data.draw.playback.anim.rotation = 0;
    sub->data.draw.params.word = 0;
    {
        u8 *modes = sub->scratch.ub;
        modes[0] = ((s16)th->flags & 0xE000) >> 13;
        modes[1] = (th->flags & 0xE00) >> 9;
        modes[2] = *(u8 *)&th->flags - 0x24; /* the opcode: one command without and one with rotation by params[0] */
    }
    opus_draw_on(&th->pool.slots, th->slotIndex);
    sub->data.draw.playback.anim.current = animation->frames;
    sub->data.draw.playback.anim.packet = (OpShapePacket *)(animation->frames[0].offset + (sptr)animation);
    sub->data.draw.playback.anim.index = 0xFFFF;
    sub->data.draw.playback.anim.delay = OPP_FRAME_TICKS;
    sub->data.draw.playback.anim.tick = OPP_FRAME_TICKS;
    return pc + 2;
}

/* Shape animation, 0: repeat it. 0x1000: scale and rotation from fields of the unit. 0x2000: depth bias.
 * 0x3000: index in the ordering table. */
u16 *opu_anm_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    int scaleOffset;
    int rotationOffset;
    s16 depthBias;
    float value;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->data.draw.flags |= OPP_SHAPE_REPEAT;
        pc += 1;
        break;
    case 0x1000:
        scaleOffset = ((u8 *)pc)[2];
        rotationOffset = ((u8 *)pc)[3];
        if (scaleOffset != 0) {
            value = *OPUS_FLOAT_AT(sub, scaleOffset);
            sub->data.draw.playback.anim.scale = value;
        }
        if (rotationOffset != 0) {
            float rotation = *OPUS_FLOAT_AT(sub, rotationOffset);

            sub->data.draw.playback.anim.rotation = rotation;
        }
        pc += 3;
        break;
    case 0x2000:
        depthBias = pc[1];
        if (flags & 0x200) {
            value = depthBias;
            depthBias = value * opus_cwidth_scale_get(sub->characterId, th->inBattle);
        }
        sub->data.draw.params.half[1] = depthBias;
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
    s16 value = pc[1];

    if (th->flags & 0x1000) {
        sub->data.draw.params.half[0] = value;
    } else {
        sub->data.draw.params.half[1] = value;
    }
    return pc + 2;
}

u16 *opu_alpha(ScriptThread *th, u16 *pc) {
    th->sub->data.draw.mode.alphaBlend = pc[1];
    return pc + 2;
}

void ope_flash_final(void *slot, void *command);

/* Full-screen flash in the colour of the unit, 0: on every tick. 0x1000: once, now. 0x2000: once, through op_func_final_set. */
u16 *ope_flash(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    sub->scratch.operands[0] = pc[1];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->drawSelector = 4;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    case 0x1000: {
        u32 rgba;
        u32 blend;
        u32 color;
        OPU_PACK_COLOR(rgba, sub);
        blend = ((u8 *)pc)[2];
        MIPS_COPY_REG(color, rgba);
        op_flash_path3(color, blend, ((u8 *)pc)[3]);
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
    u32 rgba;
    u32 fix;
    u32 color;
    OPU_PACK_COLOR(rgba, sub);
    fix = params[3];
    MIPS_COPY_REG(color, rgba);
    op_flash_path3(color, params[2], fix);
}

/* Draws a shape animation as a trail along the last positions (0: opp_anm_sippo, 0x1000: opp_anm_yodare with a second set
 * of points). Behind the points stands a table with the packet of the animation for each tick. */
u16 *ope_anm_sippo(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ShapeAnimation *animation = op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, 4, pc[1]);
    int i;
    int count;
    int copySize;
    int fifoSize;
    u8 *cursor;

    opus_draw_on(&th->pool.slots, th->slotIndex);
    sub->data.draw.flags = OPP_SHAPE_DEFAULT_FLAGS;
    sub->data.draw.mode.alphaBlend = 0x48;
    sub->data.draw.params.word = 0;
    sub->data.draw.playback.yodare.count = 0;

    {
        ShapeFrame *frame = animation->frames;
        ShapeFrame *frames = frame;
        int ticks = 0;
        int tableSize;

        for (i = 0; i < animation->packetCount; i++) {
            ticks += frame->duration;
            frame++;
        }
        ticks /= 256;
        sub->data.draw.playback.yodare.count = ticks;
        tableSize = (ticks * (int)sizeof(OpShapePacket *) + 0xF) & 0x7FFFFFF0;
        count = (s16)pc[2];
        copySize = count * (int)sizeof(OpFifoPoint);
        fifoSize = copySize + sizeof(OpPointFifo);
        if ((th->flags & 0x1000) == 0) {
            copySize = 0;
        }
        sub->work.fifo = op_malloc(th->pool.heap, fifoSize + tableSize + copySize);
        op_mfifo_init(sub->work.fifo, 0, OP_FIFO_TRACK_DISTANCE | 1, count);
        {
            u8 *base = sub->work.bytes;
            frame = frames;
            i = 0;
            cursor = (base + fifoSize) + copySize;
            sub->data.draw.playback.yodare.packets = (OpShapePacket **)cursor;
            for (; i < animation->packetCount; i++) {
                OpShapePacket *packet = shapePacketAt(animation, frame->offset);
                int tick;
                for (tick = 0; tick < frame->duration; tick += 0x100) {
                    *(OpShapePacket **)cursor = packet;
                    cursor += sizeof(OpShapePacket *);
                }
                frame++;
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
        cursor = base + fifoSize;
        for (i = 0; i < count; i++) {
            *(u_long128 *)cursor = *(u_long128 *)sub->pos;
            cursor += sizeof(u_long128);
        }
        sub->scratch.operands[0] = pc[3];
        sub->scratch.operands[1] = pc[4];
#if !(defined(FFX_TARGET_JP) || defined(FFX_TARGET_OPM) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA))
        if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
            sub->flags.events |= 1;
        }
#endif
        pc += 5;
        break;
    }
    }
    return pc;
}

/* 0: make a list of small animations for this unit. 0x1000 and 0x2000: start one in the list of this or another unit. */
u16 *ope_anmm(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *origin = sub;
    OppAnimList *list;
    AnimWork *entry HOST_ONLY(= 0);
    s32 step;

    switch (th->flags & 0x7000) {
    case 0x0000: {
        u16 count;

        sub->drawSelector = OPUS_ANIM_LIST_DRAW;
        count = pc[1];
        {
            OppAnimList *created = op_malloc(th->pool.heap, count * sizeof(AnimWork) + sizeof(OppAnimList) + sizeof(AnimWork));
            sub->work.animations = created;
            list = created;
        }
        list->count = count;
        entry = list->entries;
        list->writeCursor = 0;
        list->drawParams.half[0] = sub->data.draw.params.half[0];
        list->drawParams.half[1] = sub->data.draw.params.half[1];
        list->color.word = sub->data.draw.color.word;
        sub->scratch.animations = list;
        while (count != 0) {
            entry->pc = 0;
            count--;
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
                u16 cursor;
                u16 capacity;
                u32 nextCursor;
                u32 index;
                uptr value;
                u_long128 lanes;

                list = sub->scratch.animations;
                cursor = list->writeCursor;
                capacity = list->count;
                nextCursor = cursor + 1;
                index = cursor % capacity;

                list->writeCursor = nextCursor;
                entry = &list->entries[index];
                OPU_CLEAR_ANIM_HEAD(entry);
                value = (s16)pc[1];
                entry->control.state.commandDelay = 1;
                entry->animation = 0;
                entry->pc = (u8 *)pc + value;
                OPU_CLEAR_ANIM_TAIL(entry);
                /* slot number of the source unit: a ScriptSub has 0x100 bytes on the EE, and retail shifts */
                value = (uptr)th->pool.slots.subs;
                value = (uptr)origin - value;
                EE_ONLY(value >>= 8;)
                HOST_ONLY(value /= sizeof(ScriptSub);)
                entry->subIndex = value;
                /* the unions keep these copies behind the store of subIndex */
                lanes = ((OppAnimVelocity *)&origin->velocity[1])->quad;
                entry->velocity.quad = lanes;
                lanes = ((OppAnimAcceleration *)&origin->acceleration[1])->quad;
                entry->acceleration.quad = lanes;
                value = (s16)th->flags;
                value &= 0x8000;
                if (value) {
                    op_xyz_scale(entry->position.parts.xyz, origin->pos, 16.0f);
                } else {
                    entry->position.quad = OPUS_PARAM_QUAD(origin->params[1]);
                }
            }
            /* Bug of the original: the store is unconditional, so entry may be unset here
             * (when the target does not have draw selector 9). */
            HOST_ONLY(if (entry != 0))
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

/* Colour of the unit, 0 and 4: params[1] or params[0] of another unit. 1: params[1] of another unit, times its w / 128, alpha 128.
 * 2: four operands. 3: params[0]. 5: only a new alpha. */
u16 *opu_rgba(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    register ScriptSub *source __asm__("$3"); /* DEBT(REG): Use v1 for the VU load base after slot lookup. */
    u32 rgba;

    switch (th->flags >> 12) {
    case 0:
        source = opus_no_get(pool, sub, (s16)pc[1]);
        OPU_COLOR_LOAD_PARAM(source, 1);
        pc += 2;
        break;
    case 1:
        source = opus_no_get(pool, sub, (s16)pc[1]);
        OPU_COLOR_LOAD_SHADED(source, th);
        pc += 2;
        break;
    case 2:
        th->result.words[0] = (s16)pc[1];
        th->result.words[1] = (s16)pc[2];
        th->result.words[2] = (s16)pc[3];
        th->result.words[3] = (s16)pc[4];
        OPU_COLOR_LOAD_WORDS(th);
        pc += 5;
        break;
    case 3:
        OPU_COLOR_LOAD_PARAM(sub, 0);
        pc += 1;
        break;
    case 4:
        source = opus_no_get(pool, sub, (s16)pc[1]);
        OPU_COLOR_LOAD_PARAM(source, 0);
        pc += 2;
        break;
    case 5:
        th->result.words[0] = sub->data.draw.color.channel[0];
        th->result.words[1] = sub->data.draw.color.channel[1];
        th->result.words[2] = sub->data.draw.color.channel[2];
        th->result.words[3] = (s16)pc[1];
        OPU_COLOR_LOAD_WORDS(th);
        pc += 2;
        break;
    }

    OPU_COLOR_PACK(rgba);
    sub->data.draw.color.word = rgba;
    return pc;
}

void yiSetRenderParam(int v);
void yiSetPaletteHsv(float a, float b, float c, float d);
void yiSetPaletteMulAdd(float a, float b, float c, float d, float e, float f);
void YiRenderStatus_clearBit8(void);
void yiApplyPaletteMulAdd(const float *mul, const float *add);
void yiSetPaletteHsvInt(int h, int s, int v, int a);
void opus_map_rgba_free(void);
void opus_map_back_color_restore(void);
void opus_map_back_color_set(const float *rgba);

u16 *opu_rgba_map(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch (th->flags & 0xF000) {
    case 0x0000:
        OPU_COLOR_LOAD_PARAM(sub, 1);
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
        EE_PROTO(void (*)(void *), opus_map_back_color_restore)(EE_ONLY(sub->params[1].xyz));
        return pc + 1;
    case 0x3000:
        yiRenderEnable(4);
        yiRenderDisable(1);
        MMI_SQ_ZERO(0, th);
        yiSetColorScale(th->result.values[0]);
        opus_map_back_color_set(th->result.values[0]);
        return pc + 1;
    case 0x4000:
#ifdef FFX_OP_PRE_US
        yiRenderEnable(0x100);
        yiSetPaletteHsvInt((int)sub->params[1].xyz[0], (int)sub->params[1].xyz[1],
                           (int)sub->params[1].xyz[2], (int)sub->params[0].w);
        return pc + 1;
    case 0x5000:
        yiRenderDisable(0x100);
        return pc + 1;
#else
        yiSetRenderParam(4);
        yiSetPaletteHsv(
            sub->params[1].xyz[0] * (1.0f / 4096.0f),
            sub->params[1].xyz[1] * (1.0f / 4096.0f),
            sub->params[1].xyz[2] * (1.0f / 4096.0f),
            sub->params[0].w * (1.0f / 4096.0f));
        return pc + 1;
#ifndef FFX_OP_EARLY
    case 0x5000:
    case 0xA000:
        YiRenderStatus_clearBit8();
        return pc + 1;
#endif
#endif
    case 0x6000:
        opus_map_back_color_set(sub->params[1].xyz);
        return pc + 1;
    case 0x7000:
        yiSetDrawMask(yiGetDrawMask() | 4);
        return pc + 1;
    case 0x8000:
        yiSetDrawMask(yiGetDrawMask() & 0xFFFFFFFBu);
        return pc + 1;
#ifndef FFX_OP_PRE_US
    case 0x9000: {
#ifdef FFX_OP_EARLY
        const float biasScale = 1.0f / 256.0f;
#else
        const float biasScale = 1.0f / 16.0f;
#endif
        yiSetRenderParam(8);
        yiSetPaletteMulAdd(
            sub->params[1].xyz[0] * (1.0f / 256.0f),
            sub->params[1].xyz[1] * (1.0f / 256.0f),
            sub->params[1].xyz[2] * (1.0f / 256.0f),
            sub->params[0].xyz[0] * biasScale,
            sub->params[0].xyz[1] * biasScale,
            sub->params[0].xyz[2] * biasScale);
        return pc + 1;
    }
#ifdef FFX_OP_EARLY
    case 0x5000:
    case 0xA000:
        YiRenderStatus_clearBit8();
        return pc + 1;
#else
    case 0xB000: {
        float mul[4];
        float add[4];
        mul[0] = sub->params[1].xyz[0] * (1.0f / 256.0f);
        mul[1] = sub->params[1].xyz[1] * (1.0f / 256.0f);
        mul[2] = sub->params[1].xyz[2] * (1.0f / 256.0f);
        mul[3] = 1.0f;
        add[0] = sub->params[0].xyz[0] * (1.0f / 16.0f);
        add[1] = sub->params[0].xyz[1] * (1.0f / 16.0f);
        add[2] = sub->params[0].xyz[2] * (1.0f / 16.0f);
        add[3] = 1.0f;
        yiApplyPaletteMulAdd(mul, add);
        YiRenderStatus_clearBit8();
        return pc + 1;
    }
#endif
#endif
    }
    OPU_COLOR_STORE_UNIT(th);
    yiRenderEnable(4);
    yiSetColorScale(th->result.values[0]);
    return pc;
}

void opus_map_rgba_free(void)
{
    float white[8]; /* DEBT(PADDING): only the first 4 floats are used, 32 bytes needed for the frame */

    white[0] = white[1] = white[2] = white[3] = 1.0f;
    yiRenderDisable(4);
    yiSetColorScale(white);
    opus_map_back_color_restore();
}

void opus_map_back_color_restore(void) {
    if (g_OpSysFlags.hasSavedBackColor) {
        yiSetBackColor(g_OpSysFlags.savedBackColor);
        g_OpSysFlags.hasSavedBackColor = 0;
    }
}

void opus_map_back_color_set(const float *rgba) {
    s32 color[4];
    if (g_OpSysFlags.hasSavedBackColor == 0) {
        g_OpSysFlags.hasSavedBackColor = 1;
        yiGetBackColor(g_OpSysFlags.savedBackColor);
    }
    color[0] = (s32)rgba[0];
    color[1] = (s32)rgba[1];
    color[2] = (s32)rgba[2];
    color[3] = (s32)rgba[3];
    yiSetBackColor(color);
}
