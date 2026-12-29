/* tu_318 0x29dc40-0x2a0618: low; ~opu; split at 0x2a0618: flag split: 0x2A0618-0x2A0718 needs -Btools/cc/ee-as-delay/ -Wa,-mips4 (config/cflags.txt), func_0029FD20 does not (config/tu_map.tsv) */
/* Commands of the effect scripts for flags and vectors, called through the command table by opu_main_host in
 * opus.c. The flag commands set, clear, test or wait for bits of the script pool, a unit, the whole effect or
 * a character. The vector commands set, add to or randomize the position, angle, speed and acceleration of a unit,
 * take them from a character, other units or the map, and move or turn the character itself. */
#include "common.h"
#include "ffx/opus_operand.h"
#include "opu_vu0.h"
#include "ffx/op_trail.h"
#include "ffx/particle_vector.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"

VU0_CHECK_OFFSET(ScriptSub, params, 0x30);
VU0_CHECK_OFFSET(ScriptSub, velocity, 0x50);
VU0_CHECK_OFFSET(ScriptSub, acceleration, 0x70);
VU0_CHECK_OFFSET(ScriptSub, pos, 0x90);

void opus_v_en_all(OpEffectStatus *status, float *out, int flaggedOnly);
void opus_v_chara_all(float *out);

/* Flags of the pool, 0x8000 selects the upper 16. 0: set. 0x1000: clear. 0x2000 / 0x3000: jump if one of them is / none is set.
 * 0x4000 / 0x5000: wait while one is / none is set. 0x6000: set them if this unit is that of the last target. */
u16 *opu_f(ScriptThread *th, u16 *pc)
{
    IdList *slots = &th->pool.slots;
    ScriptSub *sub = th->sub;
    u32 mask = pc[1];
    int targetNumber;

    if ((s16)th->flags & 0x8000) {
        mask <<= 16;
    }
    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        slots->flags |= mask;
        pc += 2;
        break;
    case 1:
        slots->flags &= ~mask;
        pc += 2;
        break;
    case 2:
        if (slots->flags & mask) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        if (!(slots->flags & mask)) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 4:
        if (slots->flags & mask) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 5:
        if (slots->flags & mask) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 6:
        targetNumber = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->effectIndex].targetCount == targetNumber) {
            slots->flags |= mask;
        }
        pc += 2;
        break;
    }
    return pc;
}

/* The same modes for the flags of the unit */
u16 *opu_f0(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s16 mask = pc[1];
    int targetNumber;

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        sub->flags.events |= mask;
        pc += 2;
        break;
    case 1:
        sub->flags.events &= ~mask;
        pc += 2;
        break;
    case 2:
        if (sub->flags.events & mask) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        if (!(sub->flags.events & mask)) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 4:
        if (sub->flags.events & mask) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 5:
        if (sub->flags.events & mask) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 6:
        targetNumber = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->effectIndex].targetCount == targetNumber) {
            sub->flags.events |= mask;
        }
        pc += 2;
        break;
    }
    return pc;
}

/* The same modes for the flags of another unit */
u16 *opu_fu(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = opus_no_get(&th->pool, th->sub, (s16)pc[1]);
    s16 mask = pc[2];
    int targetNumber;

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        sub->flags.events |= mask;
        pc += 3;
        break;
    case 1:
        sub->flags.events &= ~mask;
        pc += 3;
        break;
    case 2:
        if (sub->flags.events & mask) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 3:
        if (!(sub->flags.events & mask)) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 4:
        if (sub->flags.events & mask) {
            th->yieldTicks = 1;
        } else {
            pc += 3;
        }
        break;
    case 5:
        if (sub->flags.events & mask) {
            pc += 3;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 6:
        targetNumber = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->effectIndex].targetCount == targetNumber) {
            sub->flags.events |= mask;
        }
        pc += 3;
        break;
    }
    return pc;
}

/* The same modes, without the last one, for the 32 flags of the effect */
u16 *opu_fc(ScriptThread *th, u16 *pc)
{
    OpEffectStatus *status = &owu_eff_status[th->sub->effectIndex];
    u32 mask = pc[1] | (pc[2] << 16);

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        status->flags |= mask;
        pc += 3;
        break;
    case 1:
        status->flags &= ~mask;
        pc += 3;
        break;
    case 2:
        if (status->flags & mask) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 3:
        if (!(status->flags & mask)) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 4:
        if (status->flags & mask) {
            th->yieldTicks = 1;
        } else {
            pc += 3;
        }
        break;
    case 5:
        if (!(status->flags & mask)) {
            th->yieldTicks = 1;
        } else {
            pc += 3;
        }
        break;
    }
    return pc;
}

/* Effect level of the character. 0 / 0x1000: jump if it is / is not the operand. 0x2000 / 0x3000: jump if they share a / no bit.
 * 0x4000 / 0x5000: wait while it is / is not the operand. 0x6000: set it.
 * 0x8000 to 0xB000 use the motion signals: jump if a bit of the operand is / none is set, wait while one is / none is set. */
u16 *opu_level(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int level;
    int signal;
    u16 operand;

    if (!((s16)th->flags & 0x8000)) {
        level = (u8)Ch_EffectGetEffectLevel(owu_chr_hd[sub->characterId]);
    } else {
        opu_code_name_print(th, pc);
        signal = MsGetChrMotionSignal(sub->characterId);
    }
    operand = pc[1];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if ((u16)level == operand) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x1000:
        if ((u16)level == operand) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x2000:
        if (level & operand) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x3000:
        if (level & operand) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x4000:
        if ((u16)level == operand) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x5000:
        if ((u16)level != operand) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x6000:
        Ch_EffectSetEffectLevel(owu_chr_hd[sub->characterId], operand);
        pc += 2;
        break;
    case 0x8000:
        if (signal & operand) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x9000:
        if (signal & operand) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0xA000:
        if (signal & operand) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0xB000:
        if (signal & operand) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    }
    return pc;
}

#if VU0_ASM
INCLUDE_HASM("game/op/opu/opu_vector", opu_v);

INCLUDE_HASM("game/op/opu/opu_vector", opu_v_256);

INCLUDE_HASM("game/op/opu/opu_vector", opu_vr);
#else
#include "../op_vector_c.h"

extern s32 g_OpVector256OperandScaleTable[6][4]; /* factors of opu_v_256 */

/* Vector number n: params[0] (angle), params[1] (position), and their velocities and accelerations */
static inline float *opuVector(ScriptSub *sub, int n)
{
    OpusParameterVector *pair = n < 2 ? sub->params : n < 4 ? sub->velocity : sub->acceleration;

    return pair[n & 1].xyz;
}

/* Flag 0x200 runs the motion update of the slot after the command. The original jumps to it, so its result is that of the
 * command: it is pc again, except after opf_spl_gw, which has no result. */
static inline u16 *opuVectorEnd(ScriptThread *th, u16 *pc)
{
    if (th->flags & 0x200) {
        jtbl_00373518[th->sub->updateSelector](th, pc);
    }
    return pc;
}

/* Sets the selected components. Opcodes 0x0A to 0x0F select the vector. */
u16 *opu_v(ScriptThread *th, u16 *pc)
{
    int n = (th->flags & 0x1FF) - 0x0A;
    int used = opVectorSet(opuVector(th->sub, n), (s16 *)pc + 1, g_OpVectorOperandScaleTable[n][0], th->flags, 4);

    return opuVectorEnd(th, pc + 1 + used);
}

/* The same with larger factors, and the vector in bits 9-11 of the flags. The first two factors are 0x100000. Their low
 * halfword is 0, so with vectors 0 and 1 the original stores zeros. */
u16 *opu_v_256(ScriptThread *th, u16 *pc)
{
    int n = th->flags >> 9 & 7;
    int used = opVectorSet(opuVector(th->sub, n), (s16 *)pc + 1, g_OpVector256OperandScaleTable[n][0], th->flags, 4);

    return opuVectorEnd(th, pc + 1 + used);
}

/* Adds to the selected components. Opcodes 0xD6 to 0xDB select the vector. */
u16 *opu_vr(ScriptThread *th, u16 *pc)
{
    int n = (th->flags & 0x1FF) - 0xD6;
    int used = opVectorAdd(opuVector(th->sub, n), (s16 *)pc + 1, g_OpVectorOperandScaleTable[n][0], th->flags, 4, 0);

    return opuVectorEnd(th, pc + 1 + used);
}
#endif

void opu_vran_256(void) {
}

#if VU0_ASM
INCLUDE_HASM("game/op/opu/opu_vector", opu_vran);
#else
/* Adds random numbers to the selected components. Opcodes 0x12 to 0x17 select the vector. Each component has an operand
 * and a random factor of its own, -1..1. With flag 0x800 one operand and one factor serve all of them. (In that case
 * the original hangs if y or z is not selected, because two branches go back to themselves.) */
u16 *opu_vran(ScriptThread *th, u16 *pc)
{
    const s16 *operand = (const s16 *)pc + 1;
    int n = (th->flags & 0x1FF) - 0x12;
    float *v = opuVector(th->sub, n);
    s32 scale = g_OpVectorOperandScaleTable[n][0];
    float random[4];
    u32 seed;
    int used;

    opVectorRandom3(random);
    /* the original seeds the generator from z again after w, so the next command starts with the number that w got */
    seed = vu0_regs.r;
    random[3] = vu0m_rand_next() * 2.0f - 3.0f;
    vu0_regs.r = seed;

    if (th->flags & 0x800) {
        float value = opVectorOperand(operand, 0, scale) * random[0];

        for (n = 0; n < 4; n++) {
            if (OP_VECTOR_SELECTED(th->flags, n)) {
                v[n] += value;
            }
        }
        used = 1;
    } else {
        used = opVectorAdd(v, operand, scale, th->flags, 4, random);
    }
    return opuVectorEnd(th, pc + 1 + used);
}
#endif

/* Clear only XYZ. The fourth component carries independent script data. */
static inline void opusClearXYZ(OpusParameterVector *v)
{
    __builtin_memset(v->xyz, 0, 2 * sizeof(float));
    v->xyz[2] = 0.0f;
}

/* Clears both parameter vectors, or x, y and z of params[1] (0x1000) or params[0] (0x2000). From 0x4000 on the same for the
 * velocities and accelerations. */
u16 *opu_vzero(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        OPU_ZERO_PARAMS(sub);
        jtbl_00373518[sub->updateSelector](th, pc);
        break;
    case 0x1000:
        opusClearXYZ(&sub->params[1]);
        jtbl_00373518[sub->updateSelector](th, pc);
        break;
    case 0x2000:
        opusClearXYZ(&sub->params[0]);
        jtbl_00373518[sub->updateSelector](th, pc);
        break;
    case 0x4000:
        OPU_ZERO_MOTION(sub);
        break;
    case 0x5000:
        opusClearXYZ(&sub->velocity[1]);
        opusClearXYZ(&sub->acceleration[1]);
        break;
    case 0x6000:
        opusClearXYZ(&sub->velocity[0]);
        opusClearXYZ(&sub->acceleration[0]);
        break;
    }
    return pc + 1;
}

/* Copies the selected components of one of the six vectors from another unit, with 0x10 the position too */
u16 *opu_v_get(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *source = opus_no_get(&th->pool, sub, (s16)pc[2]);
    s16 operand = pc[1];
    int offset = (operand & 7) * sizeof(Vec4) + offsetof(ScriptSub, params);
    int *src = (int *)((char *)source + offset);
    int *dst = (int *)((char *)sub + offset);
    s16 copyX;
    s16 copyY;
    s16 copyZ;

    copyX = operand & 0x1000;
    if (copyX) {
        dst[0] = src[0];
    }
    copyY = operand & 0x2000;
    if (copyY) {
        dst[1] = src[1];
    }
    copyZ = operand & 0x4000;
    if (copyZ) {
        dst[2] = src[2];
    }
    if (operand & 0x8000) {
        dst[3] = src[3];
    }
    if (operand & 0x10) {
        if (copyX) {
            sub->pos[0] = source->pos[0];
        }
        if (copyY) {
            sub->pos[1] = source->pos[1];
        }
        if (copyZ) {
            sub->pos[2] = source->pos[2];
        }
    }
    return pc + 3;
}

/* DEBT(TYPE): the original call does not reload the live flag in a1 after opus_cheight_get. */

/* Position of the unit from its character. 0: its position. 0x1000: x and z of bone point 3, y its own, minus half the
 * height (in battle, on land, not flying). 0x2000: average of all targets, 0x5000: of those with MsEffectGetTargetFlag.
 * 0x3000: battle position. 0x4000: position, y plus half the height if it flies or the battle is in water. 0x6000 /
 * 0x7000: bone point 0x10 / 0x11. 0x8000: average of the characters of the battle. */
u16 *opu_v_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float halfHeight;
    int bone;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opus_get_chr_pos(sub->characterId, th->result.values[0]);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x1000:
        halfHeight = opus_cheight_get(sub->characterId, th->inBattle) * 0.5f;
        opus_get_chr_pos(sub->characterId, th->result.values[0]);
        if (th->inBattle != 0 && MsGetChrFly(sub->characterId) == 0 && MsBattleWater() == 0) {
            th->result.vectors[0].y -= halfHeight;
        }
        opus_get_bone_vertex(&th->result.vectors[1], owu_chr_hd[sub->characterId], 0x8003);
        th->result.vectors[0].x = th->result.vectors[1].x;
        th->result.vectors[0].z = th->result.vectors[1].z;
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        opus_v_en_all(&owu_eff_status[sub->effectIndex], th->result.values[0], 0);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x3000:
        opu_code_name_print(th, pc);
        MsGetChrBtlPos(sub->characterId, th->result.values[0]);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x4000:
        opus_get_chr_pos(sub->characterId, th->result.values[0]);
        halfHeight = opus_cheight_get(sub->characterId, th->inBattle) * 0.5f;
        if (EE_PROTO(int (*)(int), opus_chara_center_check)(sub->characterId HOST_ONLY(, th->inBattle)) != 0) {
            th->result.vectors[0].y += halfHeight;
        }
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x5000:
        opu_code_name_print(th, pc);
        opus_v_en_all(&owu_eff_status[sub->effectIndex], th->result.values[0], 1);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x6000:
    case 0x7000:
        bone = (th->flags & 0x1000) ? 0x11 : 0x10;
        opus_get_bone_vertex(&th->result.vectors[0], owu_chr_hd[sub->characterId], bone | 0x8000);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x8000:
        opu_code_name_print(th, pc);
        opus_v_chara_all(th->result.values[0]);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    }
    op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
    return pc + 1;
}

/* DEBT(TYPE): The original caller promotes dir to double in a GPR. The callee expects a float in f12. */
void MsSetMove(int id, int mode, int targetId, float initialSpeed, int frames, int accelRatio, int brakeRatio,
               float f13, float f14, float f15, float f16);
int MsSetChrPos2D(u8 id, float *pos);
float MsGetChrBtlDir(int id);

/* Moves the character. 0: to the unit. 0x2000: turned like the unit. 0x3000 / 0x4000: move flag on / off (0x800: of the source).
 * 0x5000: back to battle position and direction. 0x6000 / 0x7000: MsSetMove of the source with mode 2 to the target / mode 1.
 * 0x8000 / 0x9000: turn the source, mode 2 / 1. In these four 0x800 takes the frames from a field of the unit.
 * 0xA000: x and z only. 0xB000: MsMotionSpeedResetChr. */
u16 *opu_v_en_move(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *status = &owu_eff_status[sub->effectIndex];
    float value;
    float dir;
    float targetOffset;
    int character;
    int frames;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opus_set_chr_pos(sub->characterId, sub->pos);
        pc += 1;
        break;
    case 0x2000:
        dir = opus_normaldeg_to_ffxdeg(sub->params[0].xyz[1]);
        EE_PROTO(void (*)(int, double), opus_set_chr_dirf)(sub->characterId, dir);
        pc += 1;
        break;
    case 0x3000:
        opu_code_name_print(th, pc);
        if (th->flags & 0x800) {
            character = status->sources[0];
        } else {
            character = sub->characterId;
        }
        MsSetChrMoveFlag(character, 1);
        pc += 1;
        break;
    case 0x4000:
        opu_code_name_print(th, pc);
        if (th->flags & 0x800) {
            character = status->sources[0];
        } else {
            character = sub->characterId;
        }
        MsSetChrMoveFlag(character, 0);
        pc += 1;
        break;
    case 0x5000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsGetChrBtlPos(sub->characterId, th->result.values[0]);
        opus_set_chr_pos(sub->characterId, th->result.values[0]);
        dir = MsGetChrBtlDir(sub->characterId);
        EE_PROTO(void (*)(int, double), opus_set_chr_dirf)(sub->characterId, dir);
        break;
    case 0x6000:
        opu_code_name_print(th, pc);
        targetOffset = (float)(s16)pc[2] * (1.0f / 16.0f);
        if (th->flags & 0x800) {
            value = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            frames = (int)value;
        } else {
            frames = (s16)pc[1];
        }
        MsSetMove(status->sources[0], 2, status->targets[0], 0.0f, frames, 0, 0, targetOffset, 1.0f, 0.0f, 0.0f);
        pc += 3;
        break;
    case 0x7000:
        opu_code_name_print(th, pc);
        targetOffset = (float)(s16)pc[2] * (1.0f / 16.0f);
        if (th->flags & 0x800) {
            value = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            frames = (int)value;
        } else {
            frames = (s16)pc[1];
        }
        MsSetMove(status->sources[0], 1, status->sources[0], 0.0f, frames, 0, 0, targetOffset, 1.0f, 0.0f, 0.0f);
        pc += 3;
        break;
    case 0x8000:
        opu_code_name_print(th, pc);
        if (th->flags & 0x800) {
            value = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            frames = (int)value;
        } else {
            frames = (s16)pc[1];
        }
        MsSetChrDirTarget(status->sources[0], 2, 0, status->targets[0], 0, frames);
        pc += 2;
        break;
    case 0x9000:
        opu_code_name_print(th, pc);
        if (th->flags & 0x800) {
            HOST_ONLY(value = *OPUS_FLOAT_AT(sub, (s16)pc[1]);) /* not loaded in the original */
            frames = (int)value;
        } else {
            frames = (s16)pc[1];
        }
        MsSetChrDirTarget(status->sources[0], 1, 0, status->targets[0], 0, frames);
        pc += 2;
        break;
    case 0xA000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsSetChrPos2D(sub->characterId, sub->pos);
        break;
    case 0xB000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsMotionSpeedResetChr(status->key);
        break;
    }
    return pc;
}

/* Between two units, params[1] has a weight for each component, 256 is the second unit */
u16 *opu_v_lerp(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpusPool *pool = &th->pool;
    ScriptSub *from = opus_no_get(pool, sub, (s16)pc[1]);
    ScriptSub *to = opus_no_get(pool, sub, (s16)pc[2]);
    float *factor = sub->params[1].xyz;

    VU0_LERP3_256(sub->pos, from->pos, to->pos, factor);
    return pc + 3;
}

/* Between two units, one weight, 4096 is the second unit. 0x1000: also a height from a field, 16 to a unit of length. */
u16 *opu_v_u2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *from;
    ScriptSub *to;
    float weight;
    float height;

    switch ((s16)th->flags & 0xF000) {
    case 0:
    {
        s32 index;
        from = opus_no_get(&th->pool, sub, (s16)pc[2]);
        to = opus_no_get(&th->pool, sub, (s16)pc[3]);
        index = (s16)pc[1];
        height = 0.0f;
        pc += 4;
        {
            u8 *base = OPUS_BYTES_AT(sub, index * (int)sizeof(float));
            weight = *OPUS_FLOAT_AT(base, offsetof(ScriptSub, params));
        }
        break;
    }
    case 0x1000:
    {
        u32 heightOffset;
        u32 weightOffset;
        from = opus_no_get(&th->pool, sub, (s16)pc[1]);
        to = opus_no_get(&th->pool, sub, (s16)pc[2]);
        heightOffset = ((u8 *)pc)[7];
        weightOffset = ((u8 *)pc)[6];
        weight = *OPUS_FLOAT_AT(sub, weightOffset);
        if (heightOffset != 0) {
            height = *OPUS_FLOAT_AT(sub, heightOffset) * (1.0f / 16.0f);
        } else {
            height = 0.0f;
        }
        pc += 4;
        break;
    }
    }
    OPU_LERP_POS(sub->pos, from->pos, to->pos, weight, height);
    return pc;
}

/* Direction of the character, 0: as the only angle. 0x1000: into params[1].z. 0x2000: into the y angle. 0x5000 / 0x6000: into a
 * field, now / of the battle position. 0x3000: turn the source to the character. 0x4000: direction to the average of the
 * targets into a field, with 0x800 the distance into another. */
u16 *opu_r_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float dir;
    u8 angleOffset;
    u8 distanceOffset;

    opus_get_chr_dirf(sub->characterId, th->result.values[0]);
    dir = opus_ffxdeg_to_normaldeg(th->result.vectors[0].x);
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->params[0].xyz[1] = dir;
        sub->params[0].xyz[0] = 0.0f;
        sub->params[0].xyz[2] = 0.0f;
        pc += 1;
        break;
    case 0x1000:
        sub->params[1].xyz[2] = dir;
        pc += 1;
        break;
    case 0x2000:
        sub->params[0].xyz[1] = dir;
        pc += 1;
        break;
    case 0x3000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsSetChrDirTarget(owu_eff_status[sub->effectIndex].sources[0], 2, 0, sub->characterId, 0, 0);
        break;
    case 0x4000:
        opu_code_name_print(th, pc);
        opus_v_en_all(&owu_eff_status[sub->effectIndex], th->result.values[0], 0);
        dir = op_deg_get(th->result.values[1], sub->pos[0], sub->pos[2], th->result.vectors[0].x, th->result.vectors[0].z);
        angleOffset = ((u8 *)pc)[2];
        distanceOffset = ((u8 *)pc)[3];
        *OPUS_FLOAT_AT(sub, angleOffset) = dir;
        if (th->flags & 0x800) {
            *OPUS_FLOAT_AT(sub, distanceOffset) = th->result.vectors[1].x;
        }
        pc += 2;
        break;
    case 0x5000:
        *OPUS_FLOAT_AT(sub, pc[1]) = dir;
        pc += 2;
        break;
    case 0x6000:
        opu_code_name_print(th, pc);
        dir = opus_ffxdeg_to_normaldeg(MsGetChrBtlDir(sub->characterId));
        *OPUS_FLOAT_AT(sub, pc[1]) = dir;
        pc += 2;
        break;
    }
    return pc;
}

/* Direction to another unit into a field, 0x800: plus half a circle. 0x1000: also the distance times 16. */
u16 *opu_r_u(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *target = opus_no_get(&th->pool, sub, (s16)pc[1]);
    float angle = op_deg_get(th->result.values[0], sub->pos[0], sub->pos[2], target->pos[0], target->pos[2]);
    u8 angleOffset = ((u8 *)pc)[4];
    u8 distanceOffset = ((u8 *)pc)[5];

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (th->flags & 0x800) {
            angle += 2048.0f;
        }
        *OPUS_FLOAT_AT(sub, angleOffset) = angle;
        pc += 3;
        break;
    case 0x1000:
        if (th->flags & 0x800) {
            angle += 2048.0f;
        }
        *OPUS_FLOAT_AT(sub, angleOffset) = angle;
        *OPUS_FLOAT_AT(sub, distanceOffset) = th->result.vectors[0].x * 16.0f;
        pc += 3;
        break;
    }
    return pc;
}

extern void MsGetMapCenter(void *);
float opus_cwidth_get(int id, int in_battle);
extern void op_rt_m_6(void *, void *, void *, void *, s32);
void op_apply_m_w1(Vec4 *dst, const Vec4 *matrix, const Vec4 *src);

/* opu_v_etc mode 3 rotates an immediate displacement and adds it to
 * three destination fields. Both triples use signed byte offsets. */
typedef struct OpusRotateAdd {
    u16 opcode;
    s16 order;
    s16 delta[3];
    s8 rotation[3];
    s8 destination[3];
} OpusRotateAdd;

/* 0: y of the centre of the map. 0x1000: height of the character times the operand / 16 into a parameter. 0x2000: move the unit
 * now. 0x3000: add an offset, see OpusRotateAdd. 0x4000: y of the battle position. 0x5000: speed from the last point of the
 * trail to here. 0x6000: centre of the map. 0x7000: y of the water. 0x8000: jump if the first target is at least that far away. */
u16 *opu_v_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float value;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsGetMapCenter(th);
        sub->params[1].xyz[1] = th->result.vectors[0].y * 16.0f;
        sub->pos[1] = th->result.vectors[0].y;
        break;
    case 0x1000:
        {
            u8 *base = (u8 *)sub->params[0].xyz;
            float *dst;
            dst = (float *)(base + ((s16)pc[1] << 2));
            value = opus_cheight_get(sub->characterId, th->inBattle);
            opus_cwidth_get(sub->characterId, th->inBattle);
            value *= (float)pc[2];
            value *= 1.0f / 16.0f;
            pc += 3;
            *dst = value;
        }
        break;
    case 0x2000:
        jtbl_00373518[sub->updateSelector](th, pc);
        pc += 1;
        break;
    case 0x3000:
        {
            const OpusRotateAdd *cmd = (const OpusRotateAdd *)pc;
            float (*m40)[4];
            float *rotationX = OPUS_FLOAT_AT(sub, cmd->rotation[0]);
            float *rotationY = OPUS_FLOAT_AT(sub, cmd->rotation[1]);
            float *rotationZ = OPUS_FLOAT_AT(sub, cmd->rotation[2]);
            float *outX, *outY, *outZ;
            s16 deltaX, deltaY, deltaZ;
            th->result.vectors[0].x = *rotationX;
            th->result.vectors[0].y = *rotationY;
            th->result.vectors[0].z = *rotationZ;
            MMI_SQ_ZERO(0x10, th);
            m40 = th->workMatrix.values;
            op_unit_m(m40[0]);
            op_rt_m_6(m40, m40, th->result.values[0], th->result.values[1], cmd->order);
            deltaX = cmd->delta[0];
            deltaY = cmd->delta[1];
            deltaZ = cmd->delta[2];
            th->result.vectors[2].x = (float)deltaX;
            th->result.vectors[2].y = (float)deltaY;
            th->result.vectors[2].z = (float)deltaZ;
            op_apply_m_w1((Vec4 *)th->translation, (const Vec4 *)m40, &th->result.vectors[2]);
            outX = OPUS_FLOAT_AT(sub, cmd->destination[0]);
            outY = OPUS_FLOAT_AT(sub, cmd->destination[1]);
            outZ = OPUS_FLOAT_AT(sub, cmd->destination[2]);
            *outX += th->translation[0];
            *outY += th->translation[1];
            *outZ += th->translation[2];
            pc += sizeof(*cmd) / sizeof(*pc);
            op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
        }
        break;
    case 0x4000:
        opu_code_name_print(th, pc);
        pc += 1;
        value = MsGetChrBtlPosHeight(sub->characterId);
        sub->pos[1] = value;
        sub->params[1].xyz[1] = value * 16.0f;
        break;
    case 0x5000: {
        OpPointFifo *fifo = sub->work.fifo;
        OpFifoPoint *point = fifo->points;

        point += (fifo->head - 1) % fifo->capacity;
        OPU_VELOCITY_FROM_POINT(sub, point);
        pc += 2;
        break;
    }
    case 0x6000:
        opu_code_name_print(th, pc);
        MsGetMapCenter(th);
        OPU_COPY_RESULT_TO_POS(sub, th);
        pc += 1;
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x7000:
        pc += 1;
        value = Sg_GetSuimen();
        sub->pos[1] = value;
        sub->params[1].xyz[1] = value * 16.0f;
        break;
    case 0x8000:
        {
            OpEffectStatus *status = &owu_eff_status[sub->effectIndex];
            s32 radius;
            opus_get_chr_pos(status->targets[0], th->result.values[0]);
            radius = (s16)pc[1];
            value = (float)radius;
            value *= 1.0f / 16.0f;
            if (op_length_get(sub->pos, th->result.values[0]) >= value) {
                pc = opusJumpAt(pc, 2);
            } else {
                pc += 3;
            }
        }
        break;
    }
    return pc;
}

/* Jumps if one angle is within a tolerance of the other. Both modes are the same. */
u16 *opu_r_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 centerOffset;
    s16 rangeOperand;
    float center;
    float range;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        centerOffset = ((u8 *)pc)[3];
        rangeOperand = pc[2];
        center = *OPUS_FLOAT_AT(sub, centerOffset);
        range = rangeOperand;
        if (op_deg_in_check(*OPUS_FLOAT_AT(sub, ((u8 *)pc)[2]), center - range, center + range) != 0) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 0x1000:
        centerOffset = ((u8 *)pc)[3];
        rangeOperand = pc[2];
        center = *OPUS_FLOAT_AT(sub, centerOffset);
        range = rangeOperand;
        if (op_deg_in_check(*OPUS_FLOAT_AT(sub, ((u8 *)pc)[2]), center - range, center + range) != 0) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    }
    return pc;
}

/* Scales the selected ones of the eight parameters, or x, y and z of params[1] (0x1000, factor times 16). 0: scale of the
 * character. 0x2000: y of its battle scale. 0x4000: scale of its width. */
u16 *opu_v_scale(ScriptThread *th, u16 *pc)
{
    s16 mask = pc[1];
    ScriptSub *sub = th->sub;
    float scale;
    float *component;
    int i;

    switch ((s16)th->flags & 0xE000) {
    case 0x0000:
        scale = opus_cscale_get(sub->characterId, th->inBattle);
        break;
    case 0x2000:
        if (th->inBattle != 0) {
            MsGetChrScale(sub->characterId, th->result.values[0]);
            scale = th->result.vectors[0].y;
            if (scale < 0.0f) {
                scale = -scale;
            }
        } else {
            scale = 1.0f;
        }
        break;
    case 0x4000:
        scale = opus_cwidth_scale_get(sub->characterId, th->inBattle);
        break;
    }
    switch ((s16)(th->flags & 0x1000)) {
    case 0x0000:
        component = sub->params[0].xyz;
        for (i = 0; i < 8; i++, component++) {
            if (mask & 1) {
                *component *= scale;
            }
            mask >>= 1;
        }
        break;
    case 0x1000:
        component = sub->params[1].xyz;
        scale *= 16.0f;
        mask >>= 4;
        for (i = 0; i < 3; i++, component++) {
            if (mask & 1) {
                *component *= scale;
            }
            mask >>= 1;
        }
        break;
    }
    return pc + 2;
}

/* Jumps if y of the unit is up to (0) or from (0x1000) that of the ground under the character */
u16 *opu_ground(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    float ground;

    opu_code_name_print(th, pc);
    sub = th->sub;
    ground = MsGetChrGround(sub->characterId);
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (sub->pos[1] <= ground) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    case 0x1000:
        if (ground <= sub->pos[1]) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    }
    return pc;
}

/* Acceleration that ends the selected speeds after a number of ticks. 0: of params[0], 0x200: of params[1]. */
u16 *opu_s_div(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float ticks = pc[1];

    switch (th->flags & 0xE00) {
    case 0x000:
        if (th->flags & 0x1000) {
            sub->acceleration[0].xyz[0] = -(sub->velocity[0].xyz[0] / ticks);
        }
        if (th->flags & 0x2000) {
            sub->acceleration[0].xyz[1] = -(sub->velocity[0].xyz[1] / ticks);
        }
        if (th->flags & 0x4000) {
            sub->acceleration[0].xyz[2] = -(sub->velocity[0].xyz[2] / ticks);
        }
        if (th->flags & 0x8000) {
            sub->acceleration[0].w = -(sub->velocity[0].w / ticks);
        }
        break;
    case 0x200:
        if (th->flags & 0x1000) {
            sub->acceleration[1].xyz[0] = -(sub->velocity[1].xyz[0] / ticks);
        }
        if (th->flags & 0x2000) {
            sub->acceleration[1].xyz[1] = -(sub->velocity[1].xyz[1] / ticks);
        }
        if (th->flags & 0x4000) {
            sub->acceleration[1].xyz[2] = -(sub->velocity[1].xyz[2] / ticks);
        }
        if (th->flags & 0x8000) {
            sub->acceleration[1].w = -(sub->velocity[1].w / ticks);
        }
        break;
    }
    return pc + 2;
}

/* Changes the sign of the selected components, with 0x8000 those of the position too */
u16 *opu_v_rev(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    u16 operand = pc[1];
    float *vector = OPUS_FLOAT_AT(sub, g_OpuVRevOffsetTable[operand & 0xF]);
    u16 alsoPosition = operand & 0x8000;
    u16 negateX;
    u16 negateY;
    u16 negateZ;

    negateX = flags & 0x1000;
    if (negateX) {
        vector[0] = 0.0f - vector[0];
    }
    negateY = flags & 0x2000;
    if (negateY) {
        vector[1] = 0.0f - vector[1];
    }
    negateZ = flags & 0x4000;
    if (negateZ) {
        vector[2] = 0.0f - vector[2];
    }
    if (flags & 0x8000) {
        vector[3] = 0.0f - vector[3];
    }
    if (alsoPosition) {
        vector = sub->pos;
        if (negateX) {
            vector[0] = 0.0f - vector[0];
        }
        if (negateY) {
            vector[1] = 0.0f - vector[1];
        }
        if (negateZ) {
            vector[2] = 0.0f - vector[2];
        }
    }
    return pc + 2;
}

extern void op_rt_m(void *, void *, void *, void *);

/* Random position. 0: around params[1], at the distance in a parameter, in any direction. 0x1000: up to params[0] away from
 * params[1]. 0x2000: params[1] moves by a random vector with a smallest share for each component, turned by a field. */
u16 *opu_vran_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        int index;
        float *operands;
        op_unit_m(th->result.values[0]);
        th->modelMatrix[0][0] = op_random(4096.0f);
        th->modelMatrix[0][1] = op_random(4096.0f);
        th->modelMatrix[0][2] = op_random(4096.0f);
        op_rt_m(th->result.values[0], th->result.values[0], th->modelMatrix, sub->params[1].xyz);
        index = pc[1] & 0xF;
        operands = OPUS_FLOAT_AT(sub, offsetof(ScriptSub, params));
        MMI_SQ_ZERO(0x90, th);
        th->modelMatrix[1][2] = operands[index];
        pc += 2;
        op_apply_m_w1((Vec4 *)&sub->params[1], &th->result.vectors[0], (const Vec4 *)th->modelMatrix[1]);
        op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
        break;
    }
    case 0x1000:
        th->result.vectors[0].x = op_random(sub->params[0].xyz[0]) + sub->params[1].xyz[0];
        pc += 1;
        th->result.vectors[0].y = op_random(sub->params[0].xyz[1]) + sub->params[1].xyz[1];
        th->result.vectors[0].z = op_random(sub->params[0].xyz[2]) + sub->params[1].xyz[2];
        op_xyz_scale(sub->pos, th->result.values[0], 1.0f / 16.0f);
        break;
    case 0x2000: {
        float ratioX = (float)(s16)pc[4] * (1.0f / 256.0f);
        float ratioY = (float)(s16)pc[5] * (1.0f / 256.0f);
        float ratioZ = (float)(s16)pc[6] * (1.0f / 256.0f);

        th->result.vectors[0].x = op_random_min_ratio((float)(s16)pc[1], ratioX);
        th->result.vectors[0].y = op_random_min_ratio((float)(s16)pc[2], ratioY);
        th->result.vectors[0].z = op_random_min_ratio((float)(s16)pc[3], ratioZ);
        op_rot_m_y_apply(th->result.values[0], th->result.values[0], *OPUS_FLOAT_AT(sub, pc[7]));
        OPU_ADD_PARAM_XYZ(sub, sub, th);
        op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
        pc += 8;
        break;
    }
    }
    return pc;
}

/* Distance to another unit times 16 into a field */
u16 *opu_length(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *target;
    u16 offset;

    if (((s16)th->flags & 0xF000) == 0) {
        offset = pc[2];
        target = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 3;
        *OPUS_FLOAT_AT(sub, offset) = op_length_get(sub->pos, target->pos) * 16.0f;
    }
    return pc;
}

void op_trans_m(Vec4 *dst, const Vec4 *src, const Vec4 *translation);
void *opus_local_get(ScriptThread *th, ScriptSub *sub);
void op_rtp_w1(u_long128 *dst, const Vec4 *matrix, const Vec4 *src);

/* Position of another unit on the screen, params[1].x / 256 scales it */
u16 *opu_v_2d(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt;
    int *projected = th->result.words;

    if (((s16)th->flags & 0xF000) == 0) {
        tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
        op_unit_m(th->modelMatrix[0]);
        op_trans_m((Vec4 *)th->modelMatrix, (const Vec4 *)th->modelMatrix, (const Vec4 *)tgt->pos);
        op_mul_m(th->modelMatrix, opus_local_get(th, tgt), th->modelMatrix);
        op_mul_m(th->drawMatrix, th->screenMatrix, th->modelMatrix);
        MMI_SQ_ZERO(0x0, th);
        pc += 2;
        op_rtp_w1((u_long128 *)th->result.words, (const Vec4 *)th->drawMatrix, &th->result.vectors[0]);
        sub->pos[0] = (float)((projected[0] - 0x8000) >> 4) * sub->params[1].xyz[0] * (1.0f / 256.0f);
        sub->pos[1] = (float)((projected[1] - 0x8000) >> 4) * sub->params[1].xyz[0] * (1.0f / 256.0f);
    }
    return pc;
}

u8 *MsGetBattleList(int mode, int *count);

/* Average position of the targets of an effect */
void opus_v_en_all(OpEffectStatus *status, float *out, int flaggedOnly)
{
    int i;
    int count = 0;
    float sumX;
    float sumY;
    float sumZ;

    sumX = sumY = sumZ = 0.0f;
    for (i = 0; i < status->targetCount; i++) {
        if (flaggedOnly == 0 || MsEffectGetTargetFlag(status->targets[i]) != 0) {
            opus_get_chr_pos(status->targets[i], out);
            count++;
            sumX += out[0];
            sumY += out[1];
            sumZ += out[2];
        }
    }
    out[0] = sumX / (float)count;
    out[1] = sumY / (float)count;
    out[2] = sumZ / (float)count;
}

/* Average position of the characters of list 0x10 of MsGetBattleList */
void opus_v_chara_all(float *out)
{
    int listCount;
    int i;
    int count = 0;
    float sumX;
    float sumY;
    float sumZ;
    u8 *list;

    sumX = sumY = sumZ = 0.0f;
    list = MsGetBattleList(0x10, &listCount);
    for (i = 0; i < listCount; i++) {
        opus_get_chr_pos((s8)*list++, out);
        count++;
        sumX += out[0];
        sumY += out[1];
        sumZ += out[2];
    }
    out[0] = sumX / (float)count;
    out[1] = sumY / (float)count;
    out[2] = sumZ / (float)count;
}

#ifndef FFX_PARTIAL_EE
/* opu_v_rev uses the vector number to find its first float in ScriptSub. */
s16 g_OpuVRevOffsetTable[6] PAL_DATA("op_vector_offsets") = {
    offsetof(ScriptSub, params[0]), offsetof(ScriptSub, params[1]),
    offsetof(ScriptSub, velocity[0]), offsetof(ScriptSub, velocity[1]),
    offsetof(ScriptSub, acceleration[0]), offsetof(ScriptSub, acceleration[1])
};

/* Scale one signed operand per lane. Position, velocity and acceleration
 * have two vectors each. The 256 variant multiplies each factor by 256. */
#define VECTOR_FACTORS(scale) { (scale), (scale), (scale), (scale) }
s32 g_OpVectorOperandScaleTable[6][4] PAL_DATA("op_vector_scale") = {
    VECTOR_FACTORS(4096), VECTOR_FACTORS(4096),
    VECTOR_FACTORS(16), VECTOR_FACTORS(16),
    VECTOR_FACTORS(1), VECTOR_FACTORS(1)
};
s32 g_OpVector256OperandScaleTable[6][4] PAL_DATA("op_vector_scale256") = {
    VECTOR_FACTORS(4096 * 256), VECTOR_FACTORS(4096 * 256),
    VECTOR_FACTORS(16 * 256), VECTOR_FACTORS(16 * 256),
    VECTOR_FACTORS(256), VECTOR_FACTORS(256)
};
#undef VECTOR_FACTORS
#endif
