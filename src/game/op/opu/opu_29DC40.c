/* tu_318 0x29dc40-0x2a0618: low; ~opu; split at 0x2a0618: flag split: 0x2A0618-0x2A0718 needs -Btools/cc/ee-as-delay/ -Wa,-mips4 (config/cflags.txt), func_0029FD20 does not (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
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

void opus_v_en_all(OpEffectStatus *e, float *out, int check_flag);
void opus_v_chara_all(float *out);

u16 *opu_f(ScriptThread *th, u16 *pc)
{
    IdList *t = &th->pool.slots;
    ScriptSub *sub = th->sub;
    u32 mask = pc[1];
    int n;

    if ((s16)th->flags & 0x8000) {
        mask <<= 16;
    }
    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        t->flags |= mask;
        pc += 2;
        break;
    case 1:
        t->flags &= ~mask;
        pc += 2;
        break;
    case 2:
        if (t->flags & mask) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        if (!(t->flags & mask)) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 4:
        if (t->flags & mask) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 5:
        if (t->flags & mask) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 6:
        n = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->effectIndex].targetCount == n) {
            t->flags |= mask;
        }
        pc += 2;
        break;
    }
    return pc;
}

u16 *opu_f0(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s16 mask = pc[1];
    int n;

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
        n = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->effectIndex].targetCount == n) {
            sub->flags.events |= mask;
        }
        pc += 2;
        break;
    }
    return pc;
}

u16 *opu_fu(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = opus_no_get(&th->pool, th->sub, (s16)pc[1]);
    s16 mask = pc[2];
    int n;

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
        n = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->effectIndex].targetCount == n) {
            sub->flags.events |= mask;
        }
        pc += 3;
        break;
    }
    return pc;
}

u16 *opu_fc(ScriptThread *th, u16 *pc)
{
    OpEffectStatus *e = &owu_eff_status[th->sub->effectIndex];
    u32 mask = pc[1] | (pc[2] << 16);

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        e->flags |= mask;
        pc += 3;
        break;
    case 1:
        e->flags &= ~mask;
        pc += 3;
        break;
    case 2:
        if (e->flags & mask) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 3:
        if (!(e->flags & mask)) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 4:
        if (e->flags & mask) {
            th->yieldTicks = 1;
        } else {
            pc += 3;
        }
        break;
    case 5:
        if (!(e->flags & mask)) {
            th->yieldTicks = 1;
        } else {
            pc += 3;
        }
        break;
    }
    return pc;
}

u16 *opu_level(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int level;
    int sig;
    u16 val;

    if (!((s16)th->flags & 0x8000)) {
        level = (u8)Ch_EffectGetEffectLevel(owu_chr_hd[sub->characterId]);
    } else {
        opu_code_name_print(th, pc);
        sig = MsGetChrMotionSignal(sub->characterId);
    }
    val = pc[1];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if ((u16)level == val) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x1000:
        if ((u16)level == val) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x2000:
        if (level & val) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x3000:
        if (level & val) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x4000:
        if ((u16)level == val) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x5000:
        if ((u16)level != val) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x6000:
        Ch_EffectSetEffectLevel(owu_chr_hd[sub->characterId], val);
        pc += 2;
        break;
    case 0x8000:
        if (sig & val) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x9000:
        if (sig & val) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0xA000:
        if (sig & val) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 0xB000:
        if (sig & val) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    }
    return pc;
}

#if VU0_ASM
INCLUDE_HASM("game/op/opu/opu_29DC40", opu_v);

INCLUDE_HASM("game/op/opu/opu_29DC40", opu_v_256);

INCLUDE_HASM("game/op/opu/opu_29DC40", opu_vr);
#else
#include "../op_vector_c.h"

extern s32 D_00373620[6][4]; /* factors of opu_v_256 */

/* Vector number n: position, angle, and their velocities and accelerations */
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
    int used = opVectorSet(opuVector(th->sub, n), (s16 *)pc + 1, D_003735C0[n][0], th->flags, 4);

    return opuVectorEnd(th, pc + 1 + used);
}

/* The same with larger factors, and the vector in bits 9-11 of the flags. The first two factors are 0x100000. Their low
 * halfword is 0, so with vectors 0 and 1 the original stores zeros. */
u16 *opu_v_256(ScriptThread *th, u16 *pc)
{
    int n = th->flags >> 9 & 7;
    int used = opVectorSet(opuVector(th->sub, n), (s16 *)pc + 1, D_00373620[n][0], th->flags, 4);

    return opuVectorEnd(th, pc + 1 + used);
}

/* Adds to the selected components. Opcodes 0xD6 to 0xDB select the vector. */
u16 *opu_vr(ScriptThread *th, u16 *pc)
{
    int n = (th->flags & 0x1FF) - 0xD6;
    int used = opVectorAdd(opuVector(th->sub, n), (s16 *)pc + 1, D_003735C0[n][0], th->flags, 4, 0);

    return opuVectorEnd(th, pc + 1 + used);
}
#endif

void opu_vran_256(void) {
}

#if VU0_ASM
INCLUDE_HASM("game/op/opu/opu_29DC40", opu_vran);
#else
/* Adds random numbers to the selected components. Opcodes 0x12 to 0x17 select the vector. Each component has an operand
 * and a random factor of its own, -1..1. With flag 0x800 one operand and one factor serve all of them. (In that case
 * the original hangs if y or z is not selected, because two branches go back to themselves.) */
u16 *opu_vran(ScriptThread *th, u16 *pc)
{
    const s16 *operand = (const s16 *)pc + 1;
    int n = (th->flags & 0x1FF) - 0x12;
    float *v = opuVector(th->sub, n);
    s32 scale = D_003735C0[n][0];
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
static inline void opusClearXYZ(float *xyz)
{
    *(u64 *)xyz = 0; /* DEBT(CAST): preserve the paired XY store followed by a single Z store. */
    xyz[2] = 0.0f;
}

u16 *opu_vzero(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        OPU_ZERO_PARAMS(sub);
        jtbl_00373518[sub->updateSelector](th, pc);
        break;
    case 0x1000:
        opusClearXYZ(sub->params[1].xyz);
        jtbl_00373518[sub->updateSelector](th, pc);
        break;
    case 0x2000:
        opusClearXYZ(sub->params[0].xyz);
        jtbl_00373518[sub->updateSelector](th, pc);
        break;
    case 0x4000:
        OPU_ZERO_MOTION(sub);
        break;
    case 0x5000:
        opusClearXYZ(sub->velocity[1].xyz);
        opusClearXYZ(sub->acceleration[1].xyz);
        break;
    case 0x6000:
        opusClearXYZ(sub->velocity[0].xyz);
        opusClearXYZ(sub->acceleration[0].xyz);
        break;
    }
    return pc + 1;
}

u16 *opu_v_get(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt = opus_no_get(&th->pool, sub, (s16)pc[2]);
    s16 op = pc[1];
    int ofs = (op & 7) * sizeof(Vec4) + offsetof(ScriptSub, params);
    int *src = (int *)((char *)tgt + ofs);
    int *dst = (int *)((char *)sub + ofs);
    s16 fx;
    s16 fy;
    s16 fz;

    fx = op & 0x1000;
    if (fx) {
        dst[0] = src[0];
    }
    fy = op & 0x2000;
    if (fy) {
        dst[1] = src[1];
    }
    fz = op & 0x4000;
    if (fz) {
        dst[2] = src[2];
    }
    if (op & 0x8000) {
        dst[3] = src[3];
    }
    if (op & 0x10) {
        if (fx) {
            sub->pos[0] = tgt->pos[0];
        }
        if (fy) {
            sub->pos[1] = tgt->pos[1];
        }
        if (fz) {
            sub->pos[2] = tgt->pos[2];
        }
    }
    return pc + 3;
}

/* DEBT(TYPE): the original call does not reload the live flag in a1 after opus_cheight_get. */

u16 *opu_v_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float h;
    int bone;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opus_get_chr_pos(sub->characterId, th->result.values[0]);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    case 0x1000:
        h = opus_cheight_get(sub->characterId, th->inBattle) * 0.5f;
        EE_PROTO(s32 (*)(int, float *), opus_get_chr_pos)(sub->characterId, th->result.values[0]);
        if (th->inBattle != 0 && MsGetChrFly(sub->characterId) == 0 && MsBattleWater() == 0) {
            th->result.vectors[0].y -= h;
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
        h = opus_cheight_get(sub->characterId, th->inBattle) * 0.5f;
        if (EE_PROTO(int (*)(int), opus_chara_center_check)(sub->characterId HOST_ONLY(, th->inBattle)) != 0) {
            th->result.vectors[0].y += h;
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
    op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
    return pc + 1;
}

/* DEBT(TYPE): The original caller promotes dir to double in a GPR. The callee expects a float in f12. */
void MsSetMove(int id, int mode, int a2, float f12, int frames, int d0, int d1,
               float f13, float f14, float f15, float f16);
int MsSetChrPos2D(u8 id, float *pos);
float MsGetChrBtlDir(int id);

u16 *opu_v_en_move(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
    float f;
    float dir;
    float d;
    int id;
    int t;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opus_set_chr_pos(sub->characterId, sub->pos);
        pc += 1;
        break;
    case 0x2000:
        dir = opus_normaldeg_to_ffxdeg(sub->params[0].xyz[1]);
        EE_PROTO(void (*)(int, double), opus_set_chr_dirf)(sub->characterId, func_002ED038(dir));
        pc += 1;
        break;
    case 0x3000:
        EE_PROTO(int (*)(void *, u16 *), opu_code_name_print)(th, pc);
        if (th->flags & 0x800) {
            id = e->sources[0];
        } else {
            id = sub->characterId;
        }
        MsSetChrMoveFlag(id, 1);
        pc += 1;
        break;
    case 0x4000:
        EE_PROTO(int (*)(void *, u16 *), opu_code_name_print)(th, pc);
        if (th->flags & 0x800) {
            id = e->sources[0];
        } else {
            id = sub->characterId;
        }
        MsSetChrMoveFlag(id, 0);
        pc += 1;
        break;
    case 0x5000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsGetChrBtlPos(sub->characterId, th->result.values[0]);
        opus_set_chr_pos(sub->characterId, th->result.values[0]);
        dir = MsGetChrBtlDir(sub->characterId);
        EE_PROTO(void (*)(int, double), opus_set_chr_dirf)(sub->characterId, func_002ED038(dir));
        break;
    case 0x6000:
        opu_code_name_print(th, pc);
        d = (float)(s16)pc[2] * 0.0625f;
        if (th->flags & 0x800) {
            f = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        MsSetMove(e->sources[0], 2, e->targets[0], 0.0f, t, 0, 0, d, 1.0f, 0.0f, 0.0f);
        pc += 3;
        break;
    case 0x7000:
        opu_code_name_print(th, pc);
        d = (float)(s16)pc[2] * 0.0625f;
        if (th->flags & 0x800) {
            f = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        MsSetMove(e->sources[0], 1, e->sources[0], 0.0f, t, 0, 0, d, 1.0f, 0.0f, 0.0f);
        pc += 3;
        break;
    case 0x8000:
        EE_PROTO(int (*)(void *, u16 *), opu_code_name_print)(th, pc);
        if (th->flags & 0x800) {
            f = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        MsSetChrDirTarget(e->sources[0], 2, 0, e->targets[0], 0, t);
        pc += 2;
        break;
    case 0x9000:
        EE_PROTO(int (*)(void *, u16 *), opu_code_name_print)(th, pc);
        if (th->flags & 0x800) {
            HOST_ONLY(f = *OPUS_FLOAT_AT(sub, (s16)pc[1]);) /* not loaded in the original */
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        MsSetChrDirTarget(e->sources[0], 1, 0, e->targets[0], 0, t);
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
        MsMotionSpeedResetChr(e->key);
        break;
    }
    return pc;
}

u16 *opu_v_lerp(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpusPool *pool = &th->pool;
    ScriptSub *a = opus_no_get(pool, sub, (s16)pc[1]);
    ScriptSub *b = opus_no_get(pool, sub, (s16)pc[2]);
    float *factor = sub->params[1].xyz;

    VU0_LERP3_256(sub->pos, a->pos, b->pos, factor);
    return pc + 3;
}

u16 *opu_v_u2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *s1;
    ScriptSub *s2;
    float weight;
    float height;

    switch ((s16)th->flags & 0xF000) {
    case 0:
    {
        s32 idx;
        s1 = opus_no_get(&th->pool, sub, (s16)pc[2]);
        s2 = opus_no_get(&th->pool, sub, (s16)pc[3]);
        idx = (s16)pc[1];
        height = 0.0f;
        pc += 4;
        {
            u8 *base = OPUS_BYTES_AT(sub, idx * (int)sizeof(float));
            weight = *OPUS_FLOAT_AT(base, offsetof(ScriptSub, params));
        }
        break;
    }
    case 0x1000:
    {
        u32 heightOffset;
        u32 weightOffset;
        s1 = opus_no_get(&th->pool, sub, (s16)pc[1]);
        s2 = opus_no_get(&th->pool, sub, (s16)pc[2]);
        heightOffset = ((u8 *)pc)[7];
        weightOffset = ((u8 *)pc)[6];
        weight = *OPUS_FLOAT_AT(sub, weightOffset);
        if (heightOffset != 0) {
            float *q = OPUS_FLOAT_AT(sub, heightOffset);
            float k = 0.0625f;
            __asm__(""); /* DEBT(ORDER): prepare the height address and multiplier before loading the value */
            height = *q * k;
        } else {
            height = 0.0f;
        }
        pc += 4;
        break;
    }
    }
    {
        float *dst = sub->pos;
        register float *start __asm__("$6") = s1->pos; /* DEBT(REG): feed the first VU vector load from a2 */
        register float *end __asm__("$5"); /* DEBT(REG): feed the second VU vector load from a1 */
        register u32 scale __asm__("$2"); /* DEBT(REG): stage the 1/4096 scale in v0 for qmtc2 */
        u32 t3;
        u32 t4;
        u64 v;
        u32 w;
        __asm__("" : "+r"(dst)); /* DEBT(ORDER): form the destination address before loading the second position */
        end = s2->pos;
        scale = 0x39800000;
        /* DEBT(FAKE): Explicit MIPS_MFC1 keeps weight/height mfc1 ahead of the split qmtc2/lqc2 sequence (direct float "r" shifts schedule). */
        MIPS_MFC1(t3, weight);
        MIPS_MFC1(t4, height);
        OPU_LERP_POS(dst, start, end, t3, t4, scale, v, w);
    }
    return pc;
}

u16 *opu_r_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float dir;
    u8 ofs1;
    u8 ofs2;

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
        EE_PROTO(int (*)(void *, u16 *), opu_code_name_print)(th, pc);
        opus_v_en_all(&owu_eff_status[sub->effectIndex], th->result.values[0], 0);
        dir = op_deg_get(th->result.values[1], sub->pos[0], sub->pos[2], th->result.vectors[0].x, th->result.vectors[0].z);
        ofs1 = ((u8 *)pc)[2];
        ofs2 = ((u8 *)pc)[3];
        *OPUS_FLOAT_AT(sub, ofs1) = dir;
        if (th->flags & 0x800) {
            *OPUS_FLOAT_AT(sub, ofs2) = th->result.vectors[1].x;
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

u16 *opu_r_u(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
    float deg = op_deg_get(th->result.values[0], sub->pos[0], sub->pos[2], tgt->pos[0], tgt->pos[2]);
    u8 ofs1 = ((u8 *)pc)[4];
    u8 ofs2 = ((u8 *)pc)[5];

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (th->flags & 0x800) {
            deg += 2048.0f;
        }
        *OPUS_FLOAT_AT(sub, ofs1) = deg;
        pc += 3;
        break;
    case 0x1000:
        if (th->flags & 0x800) {
            deg += 2048.0f;
        }
        *OPUS_FLOAT_AT(sub, ofs1) = deg;
        *OPUS_FLOAT_AT(sub, ofs2) = th->result.vectors[0].x * 16.0f;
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

u16 *opu_v_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float y;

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
            y = opus_cheight_get(sub->characterId, th->inBattle);
            opus_cwidth_get(sub->characterId, th->inBattle);
            y *= (float)pc[2];
            y *= 0.0625f;
            pc += 3;
            *dst = y;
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
            float *p0 = OPUS_FLOAT_AT(sub, cmd->rotation[0]);
            float *p1 = OPUS_FLOAT_AT(sub, cmd->rotation[1]);
            float *p2 = OPUS_FLOAT_AT(sub, cmd->rotation[2]);
            float *q0, *q1, *q2;
            s16 s0, s1, s2;
            th->result.vectors[0].x = *p0;
            th->result.vectors[0].y = *p1;
            th->result.vectors[0].z = *p2;
            MMI_SQ_ZERO(0x10, th);
            m40 = th->m40;
            op_unit_m(m40[0]);
            op_rt_m_6(m40, m40, th->result.values[0], th->result.values[1], cmd->order);
            s0 = cmd->delta[0];
            s1 = cmd->delta[1];
            s2 = cmd->delta[2];
            th->result.vectors[2].x = (float)s0;
            th->result.vectors[2].y = (float)s1;
            th->result.vectors[2].z = (float)s2;
            op_apply_m_w1((Vec4 *)th->translation, (const Vec4 *)m40, &th->result.vectors[2]);
            q0 = OPUS_FLOAT_AT(sub, cmd->destination[0]);
            q1 = OPUS_FLOAT_AT(sub, cmd->destination[1]);
            q2 = OPUS_FLOAT_AT(sub, cmd->destination[2]);
            *q0 += th->translation[0];
            *q1 += th->translation[1];
            *q2 += th->translation[2];
            pc += sizeof(*cmd) / sizeof(*pc);
            op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
        }
        break;
    case 0x4000:
        opu_code_name_print(th, pc);
        pc += 1;
        y = MsGetChrBtlPosHeight(sub->characterId);
        sub->pos[1] = y;
        sub->params[1].xyz[1] = y * 16.0f;
        break;
    case 0x5000:
        {
            OpPointFifo *fifo = sub->work.fifo;
            OpFifoPoint *base = fifo->points;
            s32 previous = (s32)fifo->head - 1;
            s32 capacity = fifo->capacity;
            register s32 idx __asm__("$4") = previous % capacity; /* DEBT(REG): keep the remainder in a0 for the point stride. */
            OpFifoPoint *entry;
            u32 f16;
            __asm__("" :  : "r"(idx)); /* DEBT(ORDER): keep the remainder in a0 before scaling the index. */
            entry = base + idx;
            __asm__(""); /* DEBT(ORDER): finish the point address before loading 16.0f. */
            f16 = 0x41800000;
            OPU_VELOCITY_FROM_POINT(sub, entry, f16);
            pc += 2;
        }
        break;
    case 0x6000:
        {
            u64 v;
            u32 w;
            opu_code_name_print(th, pc);
            MsGetMapCenter(th);
            OPU_COPY_XYZ(sub->pos, th, v, w);
            __asm__(""); /* DEBT(ORDER): store Z before preparing the scale argument. */
            pc += 1;
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        break;
    case 0x7000:
        pc += 1;
        y = Sg_GetSuimen();
        sub->pos[1] = y;
        sub->params[1].xyz[1] = y * 16.0f;
        break;
    case 0x8000:
        {
            OpEffectStatus *eff = &owu_eff_status[sub->effectIndex];
            s32 n;
            EE_PROTO(s32 (*)(int, float *), opus_get_chr_pos)(eff->targets[0], th->result.values[0]);
            n = (s16)pc[1];
            y = (float)n;
            y *= 0.0625f;
            if (op_length_get(sub->pos, th->result.values[0]) >= y) {
                pc = opusJumpAt(pc, 2);
            } else {
                pc += 3;
            }
        }
        break;
    }
    return pc;
}

u16 *opu_r_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 ofs;
    s16 d_i;
    float f;
    float d;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        ofs = ((u8 *)pc)[3];
        d_i = pc[2];
        f = *OPUS_FLOAT_AT(sub, ofs);
        d = d_i;
        if (op_deg_in_check(*OPUS_FLOAT_AT(sub, ((u8 *)pc)[2]), f - d, f + d) != 0) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 0x1000:
        ofs = ((u8 *)pc)[3];
        d_i = pc[2];
        f = *OPUS_FLOAT_AT(sub, ofs);
        d = d_i;
        if (op_deg_in_check(*OPUS_FLOAT_AT(sub, ((u8 *)pc)[2]), f - d, f + d) != 0) {
            pc = opusJumpAt(pc, 3);
        } else {
            pc += 4;
        }
        break;
    }
    return pc;
}

u16 *opu_v_scale(ScriptThread *th, u16 *pc)
{
    s16 mask = pc[1];
    ScriptSub *sub = th->sub;
    float s;
    float *v;
    int i;

    switch ((s16)th->flags & 0xE000) {
    case 0x0000:
        s = opus_cscale_get(sub->characterId, th->inBattle);
        break;
    case 0x2000:
        if (th->inBattle != 0) {
            MsGetChrScale(sub->characterId, th->result.values[0]);
            s = th->result.vectors[0].y;
            if (s < 0.0f) {
                s = -s;
            }
        } else {
            s = 1.0f;
        }
        break;
    case 0x4000:
        s = opus_cwidth_scale_get(sub->characterId, th->inBattle);
        break;
    }
    switch ((s16)(th->flags & 0x1000)) {
    case 0x0000:
        v = sub->params[0].xyz;
        for (i = 0; i < 8; i++, v++) {
            if (mask & 1) {
                *v *= s;
            }
            mask >>= 1;
        }
        break;
    case 0x1000:
        v = sub->params[1].xyz;
        s *= 16.0f;
        mask >>= 4;
        for (i = 0; i < 3; i++, v++) {
            if (mask & 1) {
                *v *= s;
            }
            mask >>= 1;
        }
        break;
    }
    return pc + 2;
}

u16 *opu_ground(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    float h;

    opu_code_name_print(th, pc);
    sub = th->sub;
    h = MsGetChrGround(sub->characterId);
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (sub->pos[1] <= h) {
            pc = (u16 *)((char *)pc + (s16)pc[1]);
        } else {
            pc += 2;
        }
        break;
    case 0x1000:
        if (h <= sub->pos[1]) {
            pc = (u16 *)((char *)pc + (s16)pc[1]);
        } else {
            pc += 2;
        }
        break;
    }
    return pc;
}

u16 *opu_s_div(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float n = pc[1];

    switch (th->flags & 0xE00) {
    case 0x000:
        if (th->flags & 0x1000) {
            sub->acceleration[0].xyz[0] = -(sub->velocity[0].xyz[0] / n);
        }
        if (th->flags & 0x2000) {
            sub->acceleration[0].xyz[1] = -(sub->velocity[0].xyz[1] / n);
        }
        if (th->flags & 0x4000) {
            sub->acceleration[0].xyz[2] = -(sub->velocity[0].xyz[2] / n);
        }
        if (th->flags & 0x8000) {
            sub->acceleration[0].w = -(sub->velocity[0].w / n);
        }
        break;
    case 0x200:
        if (th->flags & 0x1000) {
            sub->acceleration[1].xyz[0] = -(sub->velocity[1].xyz[0] / n);
        }
        if (th->flags & 0x2000) {
            sub->acceleration[1].xyz[1] = -(sub->velocity[1].xyz[1] / n);
        }
        if (th->flags & 0x4000) {
            sub->acceleration[1].xyz[2] = -(sub->velocity[1].xyz[2] / n);
        }
        if (th->flags & 0x8000) {
            sub->acceleration[1].w = -(sub->velocity[1].w / n);
        }
        break;
    }
    return pc + 2;
}

u16 *opu_v_rev(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    u16 op = pc[1];
    float *v = OPUS_FLOAT_AT(sub, g_OpuVRevOffsetTable[op & 0xF]);
    u16 pos = op & 0x8000;
    u16 fx;
    u16 fy;
    u16 fz;

    fx = flags & 0x1000;
    if (fx) {
        v[0] = 0.0f - v[0];
    }
    fy = flags & 0x2000;
    if (fy) {
        v[1] = 0.0f - v[1];
    }
    fz = flags & 0x4000;
    if (fz) {
        v[2] = 0.0f - v[2];
    }
    if (flags & 0x8000) {
        v[3] = 0.0f - v[3];
    }
    if (pos) {
        v = sub->pos;
        if (fx) {
            v[0] = 0.0f - v[0];
        }
        if (fy) {
            v[1] = 0.0f - v[1];
        }
        if (fz) {
            v[2] = 0.0f - v[2];
        }
    }
    return pc + 2;
}

extern void op_rt_m(void *, void *, void *, void *);

u16 *opu_vran_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        int idx;
        float *operands;
        op_unit_m(th->result.values[0]);
        th->m80[0][0] = op_random(4096.0f);
        th->m80[0][1] = op_random(4096.0f);
        th->m80[0][2] = op_random(4096.0f);
        op_rt_m(th->result.values[0], th->result.values[0], th->m80, sub->params[1].xyz);
        idx = pc[1] & 0xF;
        operands = OPUS_FLOAT_AT(sub, offsetof(ScriptSub, params));
        MMI_SQ_ZERO(0x90, th);
        th->m80[1][2] = operands[idx];
        pc += 2;
        op_apply_m_w1((Vec4 *)&sub->params[1], &th->result.vectors[0], (const Vec4 *)th->m80[1]);
        op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
        break;
    }
    case 0x1000:
        th->result.vectors[0].x = op_random(sub->params[0].xyz[0]) + sub->params[1].xyz[0];
        pc += 1;
        th->result.vectors[0].y = op_random(sub->params[0].xyz[1]) + sub->params[1].xyz[1];
        th->result.vectors[0].z = op_random(sub->params[0].xyz[2]) + sub->params[1].xyz[2];
        op_xyz_scale(sub->pos, th->result.values[0], 0.0625f);
        break;
    case 0x2000: {
        float r0 = (float)(s16)pc[4] * 0.00390625f;
        float r1 = (float)(s16)pc[5] * 0.00390625f;
        float r2 = (float)(s16)pc[6] * 0.00390625f;
        u64 v;
        u32 v32;

        th->result.vectors[0].x = op_random_min_ratio((float)(s16)pc[1], r0);
        th->result.vectors[0].y = op_random_min_ratio((float)(s16)pc[2], r1);
        th->result.vectors[0].z = op_random_min_ratio((float)(s16)pc[3], r2);
        {
            u16 ofs;
            void *a0 = th->result.values[0];
            void *a1;
            a1 = th->result.values[0];
            ofs = pc[7];
            op_rot_m_y_apply(a0, a1, *OPUS_FLOAT_AT(sub, ofs));
        }
        OPU_ADD_PARAM_XYZ(sub, th, v, v32);
        __asm__("");
        op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
        pc += 8;
        break;
    }
    }
    return pc;
}

u16 *opu_length(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt;
    u16 ofs;

    if (((s16)th->flags & 0xF000) == 0) {
        ofs = pc[2];
        tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 3;
        *OPUS_FLOAT_AT(sub, ofs) = op_length_get(sub->pos, tgt->pos) * 16.0f;
    }
    return pc;
}

void op_trans_m(Vec4 *dst, const Vec4 *src, const Vec4 *translation);
void *opus_local_get(ScriptThread *th, ScriptSub *sub);
void op_rtp_w1(u_long128 *dst, const Vec4 *matrix, const Vec4 *src);

u16 *opu_v_2d(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt;
    int *projected = th->result.words;

    if (((s16)th->flags & 0xF000) == 0) {
        tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
        op_unit_m(th->m80[0]);
        op_trans_m((Vec4 *)th->m80, (const Vec4 *)th->m80, (const Vec4 *)tgt->pos);
        op_mul_m(th->m80, opus_local_get(th, tgt), th->m80);
        op_mul_m(th->mC0, th->m2C0, th->m80);
        MMI_SQ_ZERO(0x0, th);
        pc += 2;
        op_rtp_w1((u_long128 *)th->result.words, (const Vec4 *)th->mC0, &th->result.vectors[0]);
        sub->pos[0] = (float)((projected[0] - 0x8000) >> 4) * sub->params[1].xyz[0] * 0.00390625f;
        sub->pos[1] = (float)((projected[1] - 0x8000) >> 4) * sub->params[1].xyz[0] * 0.00390625f;
    }
    return pc;
}

u8 *MsGetBattleList(int mode, int *count);

void opus_v_en_all(OpEffectStatus *e, float *out, int check_flag)
{
    int i;
    int n = 0;
    float x;
    float y;
    float z;

    x = y = z = 0.0f;
    for (i = 0; i < e->targetCount; i++) {
        if (check_flag == 0 || MsEffectGetTargetFlag(e->targets[i]) != 0) {
            opus_get_chr_pos(e->targets[i], out);
            n++;
            x += out[0];
            y += out[1];
            z += out[2];
        }
    }
    out[0] = x / (float)n;
    out[1] = y / (float)n;
    out[2] = z / (float)n;
}

void opus_v_chara_all(float *out)
{
    int cnt;
    int i;
    int n = 0;
    float x;
    float y;
    float z;
    u8 *list;

    x = y = z = 0.0f;
    list = MsGetBattleList(0x10, &cnt);
    for (i = 0; i < cnt; i++) {
        opus_get_chr_pos((s8)*list++, out);
        n++;
        x += out[0];
        y += out[1];
        z += out[2];
    }
    out[0] = x / (float)n;
    out[1] = y / (float)n;
    out[2] = z / (float)n;
}
