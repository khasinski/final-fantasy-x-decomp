/* tu_321 0x2a43d8-0x2a6fe8: low; ~opu (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: script/event flag helpers (see w10.h). */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/model_draw.h"
#include "opu_vu0.h"
#include "../opp_vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/globals.h"

VU0_CHECK_OFFSET(ScriptSub, params[1], 0x40);
VU0_CHECK_OFFSET(ScriptSub, pos, 0x90);
VU0_CHECK_OFFSET(ScriptThread, mC0, 0xC0);

void op_unit_m_scale2(void *m, void *n);
void op_rt_m_6(void *m, void *n, void *a, void *b, int c);
void op_mul_m33(void *a, void *b, void *c);
void op_apply_m_w1(void *a, void *b, void *c);

typedef struct {
    u16 opcode;
    s16 xyz[3];
} OpuWorldScale;

/* Matrix of the unit from params[0] (angles) and its position, scale 1 or three operands / 256 (0x400). It is multiplied by the
 * matrix of the thread; 0x200: only the position is. 0x800: neither, with 0x200 all but the position. */
u16 *opu_world(ScriptThread *th, u16 *pc)
{
    const OpuWorldScale *cmd = (const OpuWorldScale *)pc;
    ScriptSub *sub;
    int order;

    sub = th->sub;

    if (th->flags & 0x400) {
        th->result.values[0][0] = cmd->xyz[0];
        th->result.values[0][1] = cmd->xyz[1];
        th->result.values[0][2] = cmd->xyz[2];
        th->result.values[0][0] *= 1.0f / 256.0f;
        th->result.values[0][1] *= 1.0f / 256.0f;
        th->result.values[0][2] *= 1.0f / 256.0f;
        pc += 4;
        op_unit_m_scale2(th, th);
    } else {
        op_unit_m_scale(th, 1.0f);
        pc += 1;
    }
    order = (th->flags & 0x7000) >> 12;
    sub->matrixFlags = order;
    op_rt_m_6(th, th, sub->params[0].xyz, sub->pos, order);
    if (!(th->flags & 0x800)) {
        if (!(th->flags & 0x200)) {
            op_mul_m(sub->data.localMatrix, th->localMatrix, th);
        } else {
            op_apply_m_w1(th->translation, th->localMatrix, th->translation);
            op_m_copy(sub->data.localMatrix, th);
        }
    } else {
        if (th->flags & 0x200) {
            float (*matrix)[4] = sub->data.localMatrix;
            op_mul_m33(matrix, th->localMatrix, th);
            *(volatile u_long128 *)matrix[3] = *(u_long128 *)(th->translation); /* DEBT(FAKE): the plain copy gives other code */
        } else {
            op_m_copy(sub->data.localMatrix, th);
        }
    }
    return pc;
}

void sceVu0CameraMatrix(void *arg0, float *arg1, void *arg2, s32 *arg3);
extern float g_OpuLocalEtcUpVec[];

/* Matrix along the line from one unit to another, at this unit or at 0 (0x400). 0x8000: multiplied by the matrix of the thread.
 * 0x200: instead a camera matrix at this unit with that direction. */
u16 *opu_local_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *from = opus_no_get(&th->pool, sub, (s16)pc[1]);
    register ScriptSub *to __asm__("$4") = opus_no_get(&th->pool, sub, (s16)pc[2]); /* DEBT(REG): a0 holds the vector address for the VU load. */
    float (*m)[4];
    u32 one;
    u32 flags;

    one = 0x3F800000;
    __asm__("" : "+r"(one) : "r"(to)); /* DEBT(ORDER): materialize 1.0f after opus_no_get return */
    OPU_POS_DELTA(th, from, to);
    th->result.bits[3] = one;
    __asm__(""); /* DEBT(ORDER): Keep memory accesses on their original side of the read of the flags. */
    flags = th->flags;
    flags &= 0x400;
    if (flags) {
        MMI_SQ_ZERO(0x10, th);
        m = th->m40;
        op_vector_m(m[0], th->result.values[1], th->result.values[0]);
    } else {
        m = th->m40;
        op_vector_m(m[0], sub->pos, th->result.values[0]);
        one = 0x3F800000;
        OPU_SET_TRANSLATION(m, sub);
        *(u32 *)&m[3][3] = one;
    }
    flags = th->flags;
    if ((s16)flags & 0x8000) {
        op_mul_m(sub->data.localMatrix, th->localMatrix, m);
    } else if (flags & 0x200) {
        sceVu0CameraMatrix(sub->data.localMatrix, sub->pos, th, (s32 *)g_OpuLocalEtcUpVec);
    } else {
        op_m_copy(sub->data.localMatrix, m);
    }
    return pc + 3;
}

void opus_get_bone_matrix(void *dst, Chr *chr, int bone);
void opus_chara_root_m_get(void *dst, Chr *chr);
void opus_chara_matrix_jack(Chr *chr, float *matrix);
void op_rot_m(void *a, void *b, void *c);
void op_trans_m(void *a, void *b, void *c);

/* 0: position into the space of another unit's matrix. 0x1000 / 0x5000: matrix of a bone, alone / times that of the character.
 * 0x2000: matrix goes to the position, which it transforms itself. 0x3000: matrix times that of the thread. 0x4000: moved by the
 * position. 0x6000: the character gets the matrix. 0x7000: turned by params[0]. 0x8000: matrix of the character times this one. */
u16 *opu_matrix_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Chr *chr = owu_chr_hd[sub->characterId];
    u16 savedLocalId;
    void *p;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        savedLocalId = sub->control.local.id;
        sub->control.local.id = pc[1];
        p = opus_local_get(th, sub);
        pc += 2;
        sceVu0InversMatrix(th, p);
        op_apply_m_w1(sub->pos, th, sub->pos);
        op_xyz_scale(sub->params[1].xyz, sub->pos, 16.0f);
        sub->control.local.id = savedLocalId;
        break;
    case 0x1000:
        opus_get_bone_matrix(sub->data.localMatrix, chr, (s16)pc[1]);
        pc += 2;
        break;
    case 0x5000:
        opus_chara_root_m_get(th, chr);
        p = th->m40[0];
        opus_get_bone_matrix(p, chr, (s16)pc[1]);
        pc += 2;
        op_mul_m(sub->data.localMatrix, th, p);
        break;
    case 0x2000:
        op_apply_m_w1(sub->data.localMatrix[3], sub->data.localMatrix, sub->pos);
        pc += 1;
        break;
    case 0x3000:
        pc += 1;
        op_mul_m(sub->data.localMatrix, sub->data.localMatrix, th->localMatrix);
        break;
    case 0x4000:
        pc += 1;
        op_trans_m(sub->data.localMatrix, sub->data.localMatrix, sub->pos);
        break;
    case 0x6000:
        opus_chara_matrix_jack(chr, sub->data.localMatrix[0]);
        pc += 1;
        break;
    case 0x7000:
        op_unit_m(th);
        pc += 1;
        op_rot_m(th, th, sub->params[0].xyz);
        op_mul_m(sub->data.localMatrix, sub->data.localMatrix, th);
        break;
    case 0x8000:
        opus_chara_root_m_get(th, chr);
        pc += 1;
        op_mul_m(sub->data.localMatrix, th, sub->data.localMatrix);
        break;
    }
    return pc;
}

/* Search the three execution lists in priority order, falling back to slot zero. */
void *opus_local_get(ScriptThread *th, ScriptSub *sub)
{
    s16 id = sub->control.local.id;
    IdList *slots = &th->pool.slots;
    s16 *list;
    int slot;

    if (id == 0) {
        return th->localMatrix;
    }
    if (id >= 0) {
search:
        list = slots->lists[1];
        for (slot = *list; slot >= 0; slot = *++list) {
            sub = &slots->subs[slot];
            if (sub->serial == id) {
                return sub->data.localMatrix;
            }
        }
        list = slots->lists[0];
        for (slot = *list; slot >= 0; slot = *++list) {
            sub = &slots->subs[slot];
            if (sub->serial == id) {
                return sub->data.localMatrix;
            }
        }
        list = slots->lists[2];
        for (slot = *list; slot >= 0; slot = *++list) {
            sub = &slots->subs[slot];
            if (sub->serial == id) {
                return sub->data.localMatrix;
            }
        }
        return slots->subs[0].data.localMatrix;
    }
    if (id == -0x100) {
        return sub->data.localMatrix;
    }
    if (id == -1) {
        sub = &slots->subs[sub->parentIndex];
        return sub->data.localMatrix;
    }
    if ((id & 0xFF00) == 0xFE00) {
        OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];
        sub = effect->sub;
        id = (sub->serial & 0x7FF0) | (id & 0xF);
        goto search; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    for (; id < 0; id++) {
        sub = &slots->subs[sub->parentIndex];
    }
    return sub->data.localMatrix;
}

/* Projection to the screen with its centre at 2048, 2048 */
void opus_view_screen_matrix(void *matrix)
{
    sceVu0ViewScreenMatrix(matrix, 512.0f, 0.8f, 0.87285f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
}

/* Draws the unit as a model of its effect file */
u16 *ope_md(ScriptThread *th, u16 *pc)
{
    int *model;
    ScriptSub *sub;

    sub = th->sub;
    model = op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, 4, pc[1]);
    sub->drawSelector = 2;
    sub->data.draw.playback.resource = model;
    sub->data.draw.flags = 0x80;
    sub->data.draw.mode.drawId = 0x48;

    sub->a8.ub[0] = ((s16)th->flags & 0xE000) >> 13;
    sub->a8.ub[1] = ((u32)th->flags & 0xE00) >> 9;

    opus_draw_on(&th->pool.slots, th->slotIndex);
    return pc + 2;
}

void op_md_tex0_change_tbp_cbp(OmdH *a0, u16 a1, u16 a2);
void opus_md_tex0_reset_multi(Oef2Hdr *resource, int first, int last, u64 tex0);
extern int g_OpuMdEtcVnIndexDone;
extern float g_OpScreenMatrix[];
extern float g_OpCameraMatrix[];

/* Models of the effect file. 0: copy one. 0x1000: free one. 0x2000 / 0x4000: TEX0 from the file / the operands. 0x3000: only its
 * texture and palette address. 0x5000: opu_md_etc_draw. 0x6000: 0x4000 for a range of models. */
u16 *opu_md_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Oef2Hdr *resource = th->pool.resources[sub->resourceIndex].effect;
    OmdH *model = op_oef2_a_get(resource, 4, pc[1]);
    u64 tex0;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        void *copy = (void *)op_malloc(th->pool.heap, op_md_size_get(model));
        op_md_copy(model, copy);
        op_oef2_a_set(resource, 4, (s16)pc[2], copy);
        pc += 3;
        break;
    }
    case 0x1000:
        op_free(th->pool.heap, model);
        pc += 2;
        break;
    case 0x2000: {
        u64 *source = (u64 *)op_oef2_a_get(resource, 2, (s16)pc[2]);
        pc += 3;
        op_md_tex0_change(model, *source);
        break;
    }
    case 0x3000:
        op_md_tex0_change_tbp_cbp(model, pc[2], pc[3]);
        pc += 4;
        break;
    case 0x4000: {
        s16 *words = (s16 *)((u8 *)pc + (s16)pc[2]);

        OPU_LOAD_TEX0(tex0, words);
        op_md_tex0_reset(model, tex0);
        pc += 3;
        break;
    }
    case 0x5000: {
        void *m = op_oef2_a_get(resource, 4, (s16)pc[1]);
        void *m40, *mC0, *loc;
        if (g_OpuMdEtcVnIndexDone == 0) {
            op_md_vn_index(m, (void *)0x6800000, (void *)0x6C00000);
            g_OpuMdEtcVnIndexDone++;
        }
        m40 = th->m40[0];
        mC0 = th->mC0[0];
        pc += 2;
        op_unit_m_scale(th, sub->params[0].w * (1.0f / 2097152.0f));
        loc = opus_local_get(th, sub);
        op_mul_m(m40, g_OpScreenMatrix, g_OpCameraMatrix);
        op_mul_m(mC0, loc, th);
        op_mul_m(mC0, g_OpScreenMatrix, mC0);
        opu_md_etc_draw(m, mC0, th, m40, th->pool.slots.workBuffer);
        break;
    }
    case 0x6000: {
        s16 *words = (s16 *)((u8 *)pc + (s16)pc[3]);

        OPU_LOAD_TEX0(tex0, words);
        opus_md_tex0_reset_multi(resource, (s16)pc[1], (s16)pc[2], tex0);
        pc += 4;
        break;
    }
    }
    return pc;
}

void opus_md_tex0_reset_multi(Oef2Hdr *resource, int first, int last, u64 tex0)
{
    int i;
    int *model;

    for (i = first; i <= last; i++) {
        model = op_oef2_a_get(resource, 4, i);
        if (model != 0) {
            op_md_tex0_reset(model, tex0);
        }
    }
}

/* 0: draw function and two operands for it. 0x2000: the same with a list behind the command. 0x1000 / 0x3000: set / clear draw
 * flags. 0x4000: do not draw the unit. */
u16 *ope_draw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 selector;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        selector = pc[1];
        sub->drawSelector = selector;
        sub->a8.operands[0] = pc[2];
        sub->a8.operands[1] = pc[3];
        pc += 4;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    case 0x1000:
        sub->data.draw.flags = pc[1] | sub->data.draw.flags;
        pc += 2;
        break;
    case 0x2000:
        selector = pc[1];
        sub->drawSelector = selector;
        sub->a8.p = pc + 3;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        pc = (u16 *)((u8 *)pc + (u16)((s16)pc[2] * 2) + 6);
        break;
    case 0x3000:
        sub->data.draw.flags &= ~pc[1];
        pc += 2;
        break;
    case 0x4000:
        sub->drawSelector = 0;
        opus_draw_off(&th->pool.slots, th->slotIndex);
        pc += 1;
        break;
    }
    return pc;
}

/* 0: start a particle effect of the effect file. 0x1000: scale it by the larger of height and width of the character / 18.
 * 0x2000: use an entry of a particle file as a model. */
u16 *opu_part_init(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Oef2Hdr *resource = th->pool.resources[sub->resourceIndex].effect;
    OpusPoolCallbacks *callbacks;
    float size, width;
    int partIndex;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        partIndex = (s16)pc[2];
        sub->data.particle.config = op_oef2_a_get(resource, 8, (s16)pc[1]);
        sub->data.particle.partIndex = partIndex;
        sub->data.particle.scale = (s16)pc[3] * (1.0f / 256.0f);
        pc += 4;
        callbacks = &th->pool.callbacks->pool;
        callbacks->prepareParticle(sub);
        callbacks->startParticle(sub);
        sub->drawSelector = OPUS_PARTICLE_DRAW;
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        size = MsGetChrHeight(sub->characterId);
        width = MsGetChrWidth(sub->characterId);
        if (size < width) {
            size = width;
        }
        size /= 18.0f;
        pc += 1;
        sub->data.particle.scale *= size;
        break;
    case 0x2000: {
        void *link = op_oef2_entry_link(op_oef2_a_get(resource, 8, (s16)pc[1]), (s16)pc[2]);
        op_oef2_a_set(resource, 4, (s16)pc[3], link);
        pc += 4;
        break;
    }
    }
    return pc;
}

/* One tick of the particle effect at the position of the unit. Jumps when it has ended or if there is none. */
u16 *opu_part_run(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Slot80 *particle;
    u8 *part;
    float *angles = th->result.values[0];
    s8 finished;
    void *loc;
    u8 *base;

    if (sub->drawSelector != OPUS_PARTICLE_DRAW) {
        return opusJumpAt(pc, 1);
    }
    if (th->updatesPaused != 0) {
        g_pppUpdatePaused = -1;
    } else {
        g_pppUpdatePaused = 0;
    }
    g_pppChrScale.x = 1.0f;
    g_pppChrScale.y = 1.0f;
    g_pppChrScale.z = 1.0f;
    g_pppChrScale.w = 1.0f;
    particle = sub->work.particle;
    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        particle->scale[0] = 0;
        particle->scale[1] = 0;
        particle->scale[2] = 0;
        particle->scale[3] = 0;
    } else {
        u8 *color = sub->data.particle.color;
        particle->scale[0] = color[0] << 5;
        particle->scale[1] = color[1] << 5;
        particle->scale[2] = color[2] << 5;
        particle->scale[3] = color[3] << 5;
    }
    base = (u8 *)sub->data.particle.config;
    part = base + (sub->data.particle.partIndex * 16 + 0x20);
    particle->pose.position.x = sub->pos[0];
    particle->pose.position.y = sub->pos[1];
    particle->pose.position.z = sub->pos[2];
    particle->pose.position.w = 1.0f;
    angles[0] = sub->params[0].xyz[0] * 16.0f;
    angles[1] = sub->params[0].xyz[1] * 16.0f;
    angles[2] = sub->params[0].xyz[2] * 16.0f;
    angles[3] = 1.0f;
    {
        base = (u8 *)particle->pose.angles;
        if (sub->data.particle.flags & 1) {
            angles[1] = -angles[1];
        }
        vu0_ftoi0_vf31(base, th);
    }
    sceVu0ScaleVector(particle->pose.scale, part, sub->data.particle.scale * sub->params[0].w * (1.0f / 256.0f));
    pppSetMatrix(particle);
    loc = opus_local_get(th, sub);
    op_m_copy(g_pppCameraMatrix, loc);
    if (sub->matrixFlags & OPUS_ALT_MATRIX) {
        OPP_COPY_MATRIX(g_pppScreenMatrix, g_OpViewScreenMatrix);
    } else {
        OPP_COPY_MATRIX(g_pppScreenMatrix, th->m2C0);
    }
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    if (sub->flags.mode & OPUS_GLOBAL_PACKET) {
        g_pppPacketPtr = (u8 *)g_OpGlobalPacketCursor;
    } else {
        g_pppPacketPtr = th->pool.packetCursor;
    }
    finished = th->pool.callbacks->pool.runParticle(th->sub);
    if (sub->flags.mode & OPUS_GLOBAL_PACKET) {
        g_OpGlobalPacketCursor = (sptr)g_pppPacketPtr;
    } else {
        th->pool.packetCursor = g_pppPacketPtr;
    }
    if (finished != 0) {
        return opusJumpAt(pc, 1);
    }
    return pc + 2;
}

u16 *opu_part_kill(ScriptThread *th, u16 *pc)
{
    th->pool.callbacks->pool.releaseSub(th->sub);
    return pc + 1;
}

u32 op_part_init_check(const HeapCfg *config) {
    return DISC_ADDR(config->res) > 0xFFFFF;
}

int opus_motion_set(int id, int seq, int flag);
int MsEffectCheckMotion2(int chrid);
void Ch_MotionSetNextHokan(Chr *chr, int v);
void Ch_ClothReset2(Chr *chr);

/* 0, 0x1000: battle motion of the character (the first skips one operand). 0x3000: its length goes to a field. 0x4000: event
 * sequence. 0x2000: wait while a motion runs. 0x5000: no blending into the next motion, cloth reset. */
u16 *opu_motion(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opus_motion_set(sub->characterId, pc[2], 0);
        pc += 3;
        break;
    case 0x1000:
        opus_motion_set(sub->characterId, pc[1], 0);
        pc += 2;
        break;
    case 0x2000: {
        int wait;
        if (th->inBattle != 0 && sub->characterId < OP_BATTLE_HANDLES) {
            wait = MsEffectCheckMotion2(sub->characterId);
            if (wait) {
                wait = 0;
            } else {
                wait = 1;
            }
        } else {
            wait = Ch_GetWaitMotion(owu_chr_hd[sub->characterId]);
        }
        if (wait == 0) {
            pc += 1;
        } else {
            th->yieldTicks = 1;
        }
        break;
    }
    case 0x3000:
        *OPUS_FLOAT_AT(sub, (s16)pc[2]) = (float)opus_motion_set(sub->characterId, pc[1], 0);
        pc += 3;
        break;
    case 0x4000:
        opus_motion_set(sub->characterId, (pc[2] << 16) | pc[1], 1);
        pc += 3;
        break;
    case 0x5000: {
        Chr *chr = owu_chr_hd[sub->characterId];
        pc += 1;
        Ch_MotionSetNextHokan(chr, 0);
        Ch_ClothReset2(chr);
        break;
    }
    }
    return pc;
}

extern int g_OpuMotionIdTable[];

/* Speed / end-motion commands of the unit's character */
u16 *opu_motion_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Chr *chr = owu_chr_hd[sub->characterId];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        Ch_SetMotionSpeed(chr, pc[1]);
        pc += 2;
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsEffectEndMotion(sub->characterId, 0);
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        MsEffectEndMotion(sub->characterId, g_OpuMotionIdTable[pc[1]]);
        pc += 2;
        break;
    }
    return pc;
}

void op_rot_m(void *a, void *b, void *c);
void op_rt_m(void *a, void *b, void *c, void *d);
void opus_chara_matrix_jack_free(Chr *chr);
void opus_get_bone_matrix(void *dst, Chr *chr, int bone);
void opus_chara_matrix_jack(Chr *chr, float *matrix);
void opus_rt_m_chara(void *dst, int id, float scale, void *angles, void *position, int inBattle);

/* Gives the character a matrix from its size, params[0] and the position; 0x800: multiplied by a matrix of opus_local_get.
 * 0 / 0x4000: with / without the position. 0x2000 / 0x5000: the same two, always multiplied. 0x1000: its own matrix again.
 * 0x6000: the position changes by half the offset of bone point 1, unless opus_chara_center_check. 0x7000: width and height
 * from params[0].w and params[1].w. */
u16 *opu_matrix_chara(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Chr *chr = owu_chr_hd[sub->characterId];
    void *loc;

    Ch_GetDataScale(chr);
    if (th->flags & 0x800) {
        loc = opus_local_get(th, sub);
    }
    switch (th->flags & 0xF000) {
    case 0x0000:
    case 0x4000:
do_chara:
        opus_rt_m_chara(th, sub->characterId, sub->params[0].w, 0, 0, th->inBattle);
        if (th->flags & 0x4000) {
            op_rot_m(th, th, sub->params[0].xyz);
        } else {
            op_rt_m(th, th, sub->params[0].xyz, sub->pos);
        }
        if (th->flags & 0x800) {
            op_mul_m(sub->data.localMatrix, loc, th);
        } else {
            op_m_copy(sub->data.localMatrix, th);
        }
        opus_chara_matrix_jack(chr, sub->data.localMatrix[0]);
        pc += 1;
        break;
    case 0x1000:
        opus_chara_matrix_jack_free(chr);
        pc += 1;
        break;
    case 0x2000:
    case 0x5000:
        loc = opus_local_get(th, sub);
        if (((s16)th->flags & 0xF000) == 0x2000) {
            th->flags = 0x800;
        } else {
            th->flags = 0x4800;
        }
        goto do_chara; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x6000: {
        void *m100 = th->scratch.matrix;
        opus_rt_m_chara(m100, sub->characterId, sub->params[0].w, 0, 0, th->inBattle);
        op_rt_m(th, m100, sub->params[0].xyz, sub->pos);
        if (th->flags & 0x800) {
            op_mul_m(th, loc, th);
        }
        opus_get_bone_matrix(th->m80[0], chr, 0x8001);
        if (EE_PROTO(int (*)(int), opus_chara_center_check)(sub->characterId HOST_ONLY(, 1) /* $a1 holds a pointer */) == 0) {
            op_apply_m_w1(th->m40[1], m100, th->m80[3]);
            op_apply_m_w1(th->m40[0], th, th->m80[3]);
            th->translation[1] -= (th->m40[0][1] - th->translation[1]) * 0.5f;
            th->translation[0] -= (th->m40[0][0] - th->translation[0]) * 0.5f;
            th->translation[2] -= (th->m40[0][2] - th->translation[2]) * 0.5f;
            th->translation[1] += th->m40[1][1] * 0.5f;
        }
        op_m_copy(sub->data.localMatrix, th);
        pc += 1;
        opus_chara_matrix_jack(chr, sub->data.localMatrix[0]);
        break;
    }
    case 0x7000: {
        float xz = sub->params[0].w * (1.0f / 256.0f) * 0.001f;
        th->m40[0][2] = xz;
        th->m40[0][0] = xz;
        th->m40[0][1] = sub->params[1].w * 0.00390625f * 0.001f;
        op_unit_m_scale2(th, th->m40[0]);
        op_rt_m(th, th, sub->params[0].xyz, sub->pos);
        if (th->flags & 0x800) {
            op_mul_m(sub->data.localMatrix, loc, th);
        } else {
            op_m_copy(sub->data.localMatrix, th);
        }
        opus_chara_matrix_jack(chr, sub->data.localMatrix[0]);
        pc += 1;
        break;
    }
    }
    return pc;
}

float Ch_GetDataScale(Chr *chr);
int op_irandom_p(int n);
extern float eff_sin_t[];
extern u8 g_OpuVEnBoneAxisOrderTable[];

/* Position of the unit from a bone, in the world or (even opcode) in the space of the character. 0: the bone. 1: plus params[0],
 * 4: the same, bone from a parameter. 5: plus three operands. 2: a named point. 3: any bone from 4 on. 6: any of a range.
 * 7: any of a list. 8: around the bone in polar coordinates of params[1]. 9: between two bones of the weapon.
 * 10: bone from a field. */
u16 *opu_v_en_bone(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int lastBone;
    int inWorld = th->flags & 1;
    u16 bone = pc[1];
    Chr *chr = owu_chr_hd[sub->characterId];
    float scale = Ch_GetDataScale(chr);
    float f;
    float *p30;
    int tmp0;
    int n;

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0:
        if (inWorld) {
            opus_get_bone_vertex(&th->result.vectors[0], chr, bone);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        } else {
            Ch_ElemGetBaseMatrix(chr, bone, th);
            op_xyz_scale(sub->params[1].xyz, th->translation, 0.016f);
        }
        pc += 2;
        break;
    case 1:
        p30 = sub->params[0].xyz;
    case1_body:
        if (inWorld) {
            void *m40 = th->m40[0];
            void *m80 = th->m80[0];
            opus_chara_root_m_get(th, chr);
            opus_get_bone_matrix(m40, chr, bone);
            op_mul_m(th, th, m40);
            op_xyz_scale(m80, p30, 10.0f / scale);
            op_apply_m_w1(m40, th, m80);
            op_xyz_scale(sub->params[1].xyz, m40, 16.0f);
        } else {
            void *m40 = th->m40[0];
            void *m80 = th->m80[0];
            opus_get_bone_matrix(m40, chr, bone);
            op_xyz_scale(m80, p30, 10.0f / scale);
            op_apply_m_w1(m40, th, m80);
            op_xyz_scale(sub->params[1].xyz, m40, 0.016f);
        }
        pc += 2;
        break;
    case 2:
        if (inWorld) {
            Ch_OptposGet(chr, bone, th);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 2;
        break;
    case 3: {
        int count = Ch_GetNbElem(chr);
        lastBone = count - 1;
        if (lastBone >= 4) {
            bone = op_irandom_p(count - 5) + 4;
        } else {
            bone = lastBone;
        }
        if ((int)bone > lastBone) {
            bone = lastBone;
        }
        if (inWorld) {
            opus_chara_root_m_get(th, chr);
            opus_get_bone_matrix(th->m40[0], chr, bone);
            op_apply_m_w1(th, th, th->m40[3]);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 1;
        break;
    }
    case 4: {
        float *base = sub->params[0].xyz;

        p30 = base;
        f = base[bone];
        bone = (u16)(int)f;
        goto case1_body; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 5:
        f = (s16)pc[2];
        th->mC0[0][0] = f;
        f = (s16)pc[3];
        th->mC0[0][1] = f;
        f = (s16)pc[4];
        th->mC0[0][2] = f;
        op_xyz_scale(th->mC0[0], th->mC0[0], 10.0f / scale);
        if (inWorld) {
            opus_chara_root_m_get(th, chr);
            opus_get_bone_matrix(th->m40[0], chr, bone);
            op_mul_m(th, th, th->m40[0]);
            op_apply_m_w1(th->m40[0], th, th->mC0[0]);
            op_xyz_scale(sub->params[1].xyz, th->m40[0], 16.0f);
        } else {
            opus_get_bone_matrix(th->m40[0], chr, bone);
            op_apply_m_w1(th->m40[0], th, th->mC0[0]);
            op_xyz_scale(sub->params[1].xyz, th->m40[0], 0.016f);
        }
        pc += 5;
        break;
    case 6:
        n = Ch_GetNbElem(chr) - 1;
        lastBone = n;
        tmp0 = (s16)pc[2];
        if (tmp0 < n) {
            n = tmp0;
        }
        tmp0 = (s16)pc[1];
        bone = op_irandom_p(n - tmp0) + tmp0;
        if (bone > lastBone) {
            bone = lastBone;
        }
        if (inWorld) {
            Ch_ElemGetPos(chr, bone, 0, &th->result.vectors[0]);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 3;
        break;
    case 7: {
        s16 *table = (s16 *)((u8 *)pc + (s16)pc[1]);
        s16 pick;
        tmp0 = table[0];
        pick = op_irandom_p(tmp0);
        if (pick >= tmp0) {
            pick = tmp0 - 1;
        }
        bone = (u16)table[pick + 1];
        if (inWorld) {
            Ch_ElemGetPos(chr, bone, 0, &th->result.vectors[0]);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 2;
        break;
    }
    case 8: {
        float *pC0;
        int axis;
        u8 mode = sub->flags.mode;

        n = *(u32 *)&sub->params[1].xyz[2];
        VU0_FTOI0_INPLACE(n);
        n &= 0xFFF;
        {
            float *sin_tbl;
            MIPS_HI_V(sin_tbl, eff_sin_t); /* DEBT(FAKE): split eff_sin_t load around mode |= 4 */
            mode |= OPUS_SKIP_POSITION_UPDATE;
            MIPS_LO_V(sin_tbl, eff_sin_t); /* DEBT(FAKE): complete eff_sin_t address */
            sub->flags.mode = mode;
            f = sin_tbl[n];
            th->result.vectors[0].x = (f * sub->params[1].xyz[0] * (1.0f / 16.0f)) / 0.001f;
            n = (n + 0x400) & 0xFFF;
            f = sin_tbl[n];
        }
        th->result.vectors[0].z = (f * sub->params[1].xyz[0] * (1.0f / 16.0f)) / 0.001f;
        th->result.vectors[0].y = (sub->params[1].xyz[1] * (1.0f / 16.0f)) / 0.001f;
        pC0 = th->mC0[0];
        axis = (s16)((s16)pc[2] * 4);
        /* n: byte offset of the component that takes x, y and z */
        n = g_OpuVEnBoneAxisOrderTable[axis] * sizeof(float);
        *(float *)((u8 *)pC0 + n) = th->result.vectors[0].x;
        n = g_OpuVEnBoneAxisOrderTable[axis + 1] * sizeof(float);
        *(float *)((u8 *)pC0 + n) = th->result.vectors[0].y;
        n = g_OpuVEnBoneAxisOrderTable[axis + 2] * sizeof(float);
        *(float *)((u8 *)pC0 + n) = th->result.vectors[0].z;
        opus_chara_root_m_get(th, chr);
        opus_get_bone_matrix(th->m40[0], chr, (s16)pc[1]);
        op_mul_m(th, th, th->m40[0]);
        op_xyz_scale(pC0, pC0, 10.0f / scale);
        op_apply_m_w1(sub->pos, th, pC0);
        return pc + 3;
    }
    case 9:
        opu_code_name_print(th, pc);
        chr = MsGetWeaponHandle(sub->characterId, 0);
        if (chr != 0) {
            f = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
            f *= 1.0f / 256.0f;
            opus_chara_root_m_get(th, chr);
            opus_get_bone_matrix(th->m40[0], chr, (s16)pc[2]);
            opus_get_bone_matrix(th->m80[0], chr, (s16)pc[3]);
            op_mul_m(th->mC0[0], th, th->m40[3]);
            op_mul_m(th->mC0[1], th, th->m80[3]);
            {
                u32 fraction;
                OPU_LERP_BONES(sub, th, f, fraction);
            }
        }
        pc += 4;
        break;
    case 10:
        f = *OPUS_FLOAT_AT(sub, (s16)pc[1]);
        opus_get_bone_vertex(&th->result.vectors[0], chr, (u16)(int)f);
        pc += 2;
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        break;
    default:
        opu_code_name_print(th, pc);
        MsGetChrPos(sub->characterId, th->result.values[0]);
        op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        sub->params[1].xyz[1] -= 256.0f;
        break;
    }
    op_xyz_scale(sub->pos, sub->params[1].xyz, 1.0f / 16.0f);
    return pc;
}

int op_mdc_size_get(Chr *chr, int b, int c);
void *op_malloc(void *, int);
int opus_get_chr_status_index(Chr *, int, int);

/* Copy of the models of the character. 0: make it, 0x1000: free it. 0x2000: draw it, 0x6000: and one of its models once more.
 * 0x4000: textures back to their own place. 0x5000: load them. */
u16 *opu_mdc(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    Oef2Hdr *resource = pool->resources[sub->resourceIndex].effect;
    void *slot;
    Chr *chr = owu_chr_hd[sub->characterId];
    void *m80;
    void *mC0;
    OpMdDrawReq *m100;
    void *loc;
    MdcHdr *mdc;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        {
            s16 idx;
            int size;
            void *mem;
            s16 id;
            int status;

            opus_mdc_free(resource, chr, th->pool.heap);
            idx = (s16)pc[2];
            Ch_TextureSetImageBase(chr, -1, 0x3C00);
            Ch_TextureSetClutBase(chr, -1, 0x2EE0);
            size = op_mdc_size_get(chr, idx, 1);
            if (size == 0) {
                return pc + 3;
            }
            mem = op_malloc(th->pool.heap, size);
            id = (s16)pc[1];
            op_oef2_a_set(resource, 4, id, mem);
            if (th->flags & 0x800) {
                op_mdc_all_make(mem, chr, idx, pool->slots.workBuffer);
            } else {
                op_mdc_all_make_delhide(mem, chr, idx, pool->slots.workBuffer);
            }
            status = opus_get_chr_status_index(chr, 0, 0);
            {
                OpCharacterStatus *entry = &owu_chr_status[status];
                if ((th->flags & 0x400) == 0) {
                    if ((uptr)sub <= 0x1AFFFFFU) {
                        entry->mdcSlot[0] = id;
                    } else {
                        entry->mdcSlot[1] = id;
                    }
                }
            }
            pc += 3;
            break;
        }
    case 0x1000:
        opus_mdc_free(resource, chr, th->pool.heap);
        pc += 2;
        break;
    case 0x2000:
        slot = th->m80[0];
        mC0 = th->mC0[0];
        m100 = &th->scratch.draw;
        __asm__(""); /* DEBT(ORDER): compute request address before copying rotation */
        *(u_long128 *)th = OPUS_PARAM_QUAD(sub->params[0]);
        th->result.words[0] = 0;
        __asm__(""); /* DEBT(ORDER): clear the first component before preparing arguments */
        {
            register void *_a0 __asm__("$4") = slot; /* DEBT(REG): pass the actor matrix in a0 */
            int _t0 = th->inBattle;
            void *_a2 = th;
            int _a1;
            void *_a3;
            float _f12;
            __asm__ volatile("" : "+r"(_a2)); /* DEBT(ORDER): prepare matrix and rotation before character fields */
            _a1 = sub->characterId;
            _a3 = sub->pos;
            _f12 = sub->params[0].w;
            opus_rt_m_chara(_a0, _a1, _f12, _a2, _a3, _t0);
        }
        loc = opus_local_get(th, sub);
        op_mul_m(mC0, loc, slot);
        op_mul_m(mC0, th->m2C0[0], mC0);
        mdc = opps_mdc_init(m100, th, pool, sub, (s16)pc[1]);
        m100->flags |= 0x40;
        opps_mdc_point4_init(m100, th, pool, sub, (s16 *)pc + 1);
        pc += 6;
        pool->packetCursor = op1_mdc_draw(mdc, m100, slot, th->localMatrix[0], th->m2C0[0]);
        break;
    case 0x3000:
        break;
    case 0x4000:
        Ch_TextureSetImageBase(chr, -1, -1);
        pc += 1;
        Ch_TextureSetClutBase(chr, -1, -1);
        Ch_ClutDispose(chr);
        break;
    case 0x5000:
        Ch_TextureLoadImage(chr, -1);
        pc += 1;
        Ch_TextureLoadClut(chr, -1);
        break;
    case 0x6000:
        {
            MdcModelEntry *modelEntry;
            int entryIndex;
            float *fp;
            u_long128 tmp;

            slot = th->m80[0];
            mC0 = th->mC0[0];
            m100 = &th->scratch.draw;
            __asm__(""); /* DEBT(ORDER): form request address before loading rotation */
            tmp = OPUS_PARAM_QUAD(sub->params[0]);
            *(u_long128 *)th = tmp;
            __asm__("" : : "r"(tmp)); /* DEBT(ORDER): finish the rotation copy before testing flags */
            if ((th->flags & 0x200) == 0) {
                th->result.words[0] = 0;
            } else {
                th->result.vectors[0].x = sub->data.localMatrix[0][3];
            }
            opus_rt_m_chara(slot, sub->characterId, sub->params[0].w, th, sub->pos, th->inBattle);
            loc = opus_local_get(th, sub);
            op_mul_m(mC0, loc, slot);
            op_mul_m(mC0, th->m2C0[0], mC0);
            if ((th->flags & 0x200) == 0) {
                mdc = opps_mdc_init(m100, th, pool, sub, (s16)pc[1]);
            } else {
                mdc = opps_mdc_init_notc(m100, th, pool, sub, (s16)pc[1]);
            }
            m100->flags |= 0x40;
            {
                u16 *_t0 = pc + 1;
                void *_a1 = th;
                register void *_a2 __asm__("$6") = pool; /* DEBT(REG): keep pool argument in a2 */
                void *_a0 = m100;
                __asm__("" : "+r"(_a1) : "r"(_t0)); /* DEBT(ORDER): prepare operands before thread argument */
                __asm__("" : "+r"(_a2) : "r"(_a1)); /* DEBT(ORDER): prepare thread before pool */
                __asm__("" : "+r"(_a0) : "r"(_a2)); /* DEBT(ORDER): prepare pool before draw request */
                opps_mdc_point4_init(_a0, _a1, _a2, sub, _t0);
            }
            {
                float *fp_v1 = OPUS_FLOAT_AT(sub, (s16)pc[6]);
                float fv, fv2;
                m100->matrix = mC0;
                m100->localMatrix = slot;
                fv = *fp_v1;
                pc += 7;
                fv2 = fv;
                __asm__("" : "+f"(fv2)); /* DEBT(ORDER): advance pc before converting the index */
                entryIndex = (int)fv2;
            }
            modelEntry = &mdc->entries[entryIndex];
            op_mul_m(slot, slot, modelEntry->mat);
            op_mul_m(mC0, loc, slot);
            op_mul_m(mC0, th->m2C0[0], mC0);
            op_md_chara_path3(mdcModel(modelEntry), m100);
            break;
        }
    }
    return pc;
}

/* 0: Ch_DrawSetSituation of the character. 0x1000: draw those of one situation now. 0x2000 / 0x3000: clipping on / off. */
u16 *opu_situation(ScriptThread *th, u16 *pc)
{
    u_long128 saved[64];
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        EE_PROTO(void (*)(Chr *, s16), Ch_DrawSetSituation)(owu_chr_hd[sub->characterId], (s16)pc[1]);
        pc += 2;
        break;
    case 0x1000:
        opus_copy_1k_save((u_long128 *)th, saved);
        Ch_DrawMainSituation((s16)pc[1]);
        pc += 2;
        opus_copy_1k_restore((u_long128 *)th, saved);
        break;
    case 0x2000:
        Ch_EnClip(owu_chr_hd[sub->characterId], 1);
        pc += 1;
        break;
    case 0x3000:
        Ch_EnClip(owu_chr_hd[sub->characterId], 0);
        pc += 1;
        break;
    }
    return pc;
}

/* Matrix on a bone, turned by params[0] and moved by the position, without the scale. 0x1000: bone from a field. */
u16 *opu_matrix_bone(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Chr *chr = owu_chr_hd[sub->characterId];
    int bone;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opu_code_name_print(th, pc);
        bone = (s16)pc[1];
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        bone = (int)*OPUS_FLOAT_AT(sub, (u8)pc[1]);
        break;
    default:
        return pc;
    }
    opus_chara_root_m_get(th, chr);
    opus_get_bone_matrix(th->m40, chr, bone);
    op_mul_m(th, th, th->m40);
    op_unit_m_scale(th->m80, 999.99993896484375f);
    op_xyz_scale(th->mC0[0], sub->pos, 999.99993896484375f);
    op_rt_m(th->m80, th->m80, sub->params[0].xyz, th->mC0);
    op_mul_m(th, th, th->m80);
    OPU_NORMALIZE_BASIS(th);
    pc += 2;
    op_mul_m(sub->data.localMatrix, th->localMatrix, th);
    return pc;
}

float MsGetChrGround(int a);
enum {
    MDC_BREAK_BASE = 0x1B00000,
    MDC_BREAK_STRIDE = 0x100000,
    MDC_BREAK_SLOTS = 3,
    MDC_BREAK_MODEL = MDC_BREAK_BASE + MDC_BREAK_SLOTS * MDC_BREAK_STRIDE
};
void MsEffectWaitFlag(int a);

/* Breaks the models of the character into triangles. 0: prepare one of three work areas, wait if all are in use. 0x1000: move and
 * draw them. 0x2000: give the area back. */
u16 *opu_mdc_break(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    Chr *chr = owu_chr_hd[sub->characterId];
    MdcBreakWork *work;
    int i;
    s8 bit;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        {
            MdcBreakParams *params;
            void *center;

            opu_code_name_print(th, pc);
            bit = 1;
            for (i = 0; i < MDC_BREAK_SLOTS; i++) {
                if ((bit & pool->breakSlots) == 0) {
                    goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                bit <<= 1;
            }
            th->yieldTicks = 1;
            return pc;
        found:
            work = (MdcBreakWork *)(uptr)(MDC_BREAK_BASE + i * MDC_BREAK_STRIDE);
            pool->breakSlots |= bit;
            Ch_TextureSetImageBase(chr, -1, 0x3C00);
            center = th->m40;
            Ch_TextureSetClutBase(chr, -1, 0x2EE0);
            op_mdc_all_make_delhide((MdcHdr *)MDC_BREAK_MODEL, chr, 0, pool->slots.workBuffer);
            op_mdc_mem_transfer_cue_free(chr);
            params = (MdcBreakParams *)((u8 *)pc + (s16)pc[1]);
            sub->a8.breakWork = work;
            opus_rt_m_chara(th, sub->characterId, sub->params[0].w, sub->params[0].xyz, sub->pos, th->inBattle);
            pc += 2;
            opus_get_bone_vertex(center, chr, 0x8010);
            opus_mdc_break_make_VitaSafe((MdcHdr *)MDC_BREAK_MODEL, work, params, th, center, MsGetChrGround(sub->characterId));
        }
        break;
    case 0x1000:
        work = sub->a8.breakWork;
        Ch_TextureLoadImage(chr, -1);
        pc += 1;
        Ch_TextureLoadClut(chr, -1);
        opus_mdc_break_calc_draw(work, sub, th->localMatrix, th->m2C0, th->updatesPaused);
        MsEffectWaitFlag(1);
        sub->flags.mode |= OPUS_GLOBAL_PACKET;
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        Ch_TextureSetImageBase(chr, -1, -1);
        Ch_TextureSetClutBase(chr, -1, -1);
        i = sub->a8.w;
        i = (i - MDC_BREAK_BASE) / MDC_BREAK_STRIDE;
        bit = 1;
        while (i > 0) {
            bit <<= 1;
            i--;
        }
        bit = ~(u8)bit;
        pool->breakSlots &= bit;
        sub->flags.mode &= ~OPUS_GLOBAL_PACKET;
        if (pool->breakSlots == 0) {
            MsEffectWaitFlag(0);
        }
        pc += 1;
        break;
    }
    return pc;
}

/* Bone of the character, or with 0x8000 one of its named points */
void opus_get_bone_matrix(void *dst, Chr *chr, int bone)
{
    Vec4 offset;
    u8 *matrix = dst;

    if (bone & 0x8000) {
        Ch_ElemGetBaseMatrix(chr, Ch_OptposGetElement(chr, bone & 0xFF, &offset), matrix);
        op_apply_m_w1(matrix + 0x30, matrix, &offset);
    } else {
        Ch_ElemGetBaseMatrix(chr, bone, dst);
        MMI_SQ_ZERO(0x40, matrix);
    }
}

struct Chr;

void opus_get_bone_vertex(Vec4 *out, Chr *chr, int bone)
{
    Vec4 unused; /* DEBT(PADDING): the original frame has 16 more bytes */

    if (bone & 0x8000) {
        Ch_OptposGet(chr, bone & 0x7FFF, out);
    } else {
        Ch_ElemGetPos(chr, bone, 0, out);
    }
}

void opus_chara_root_m_get(void *dst, Chr *chr)
{
    float *own = Ch_GetOrgMatrix(chr);

    if (own != 0) {
        op_m_copy(dst, own);
    } else {
        Ch_GetRootGlobalMatrix(chr, dst);
    }
}

void opus_chara_matrix_jack(Chr *chr, float *matrix) {
    if (chr != 0) {
        Ch_SetOrgMatrix(chr, matrix);
        Ch_EnClip(chr, 0);
    }
}

void opus_chara_matrix_jack_free(Chr *chr)
{
    if (chr != 0) {
        Ch_SetOrgMatrix(chr, 0);
        Ch_EnClip(chr, 1);
    }
}

void op_rot_m(void *a, void *b, void *c);
void op_trans_m(void *a, void *b, void *c);
void op_rt_m(void *a, void *b, void *c, void *d);

/* Matrix with the size of the character, scale 256 is its own; angles and position may be 0 */
void opus_rt_m_chara(void *dst, int id, float scale, void *angles, void *position, int inBattle)
{
    Vec4 factors;
    Chr *chr = owu_chr_hd[id];

    if (inBattle != 0 && id < OP_BATTLE_HANDLES) {
        MsGetChrScale(id, &factors);
    } else {
        factors.x = Ch_GetScaleX(chr);
        factors.y = Ch_GetScaleY(chr);
        factors.z = Ch_GetScaleZ(chr);
    }
    op_xyz_scale((float *)&factors, (float *)&factors, Ch_GetDataScale(chr) * scale * 0.001f * (1.0f / 256.0f));
    op_unit_m_scale2(dst, &factors);
    if (angles != 0) {
        if (position != 0) {
            op_rt_m(dst, dst, angles, position);
            return;
        }
        op_rot_m(dst, dst, angles);
    }
    if (position != 0) {
        op_trans_m(dst, dst, position);
    }
}
