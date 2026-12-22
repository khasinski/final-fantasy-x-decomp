/* tu_321 0x2a43d8-0x2a6fe8: low; ~opu (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: script/event flag helpers (see w10.h). */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ffx/globals.h"

void op_unit_m_scale2(void *m, void *n);
void op_rt_m_6(void *m, void *n, void *a, void *b, int c);
void op_mul_m33(void *a, void *b, void *c);
void op_apply_m_w1(void *a, void *b, void *c);

typedef struct {
    u16 opcode;
    s16 xyz[3];
} OpuWorldScale;

u16 *opu_world(ScriptThread *o, u16 *p)
{
    const OpuWorldScale *cmd = (const OpuWorldScale *)p;
    ScriptSub *t;
    float *f = o->result.values[0];
    int idx;

    t = o->sub;

    if (o->flags & 0x400) {
        f[0] = cmd->xyz[0];
        f[1] = cmd->xyz[1];
        f[2] = cmd->xyz[2];
        f[0] *= 0.00390625f;
        f[1] *= 0.00390625f;
        f[2] *= 0.00390625f;
        p += 4;
        op_unit_m_scale2(o, o);
    } else {
        op_unit_m_scale(o, 1.0f);
        p += 1;
    }
    idx = (o->flags & 0x7000) >> 12;
    t->matrixFlags = idx;
    op_rt_m_6(o, o, t->params[0].xyz, t->pos, idx);
    if (!(o->flags & 0x800)) {
        if (!(o->flags & 0x200)) {
            op_mul_m(t->data.localMatrix, o->localMatrix, o);
        } else {
            op_apply_m_w1(o->translation, o->localMatrix, o->translation);
            op_m_copy(t->data.localMatrix, o);
        }
    } else {
        if (o->flags & 0x200) {
            float (*matrix)[4] = t->data.localMatrix;
            op_mul_m33(matrix, o->localMatrix, o);
            *(volatile u_long128 *)matrix[3] = *(u_long128 *)(o->translation);
        } else {
            op_m_copy(t->data.localMatrix, o);
        }
    }
    return p;
}

void op_vector_m(void *dst, void *a, void *b);
void sceVu0CameraMatrix(void *arg0, float *arg1, void *arg2, s32 *arg3);
extern float g_OpuLocalEtcUpVec[];

u16 *opu_local_etc(ScriptThread *s2, u16 *s4)
{
    register void *s0 __asm__("$16") = &s2->pool; /* DEBT(REG): retain the pool across both script lookups. */
    ScriptSub *s3 = s2->sub;
    ScriptSub *s1 = opus_no_get(s0, s3, (s16)s4[1]);
    register ScriptSub *a0 __asm__("$4") = opus_no_get(s0, s3, (s16)s4[2]); /* DEBT(REG): a0 in $4 holds the incoming vector address for the initial VU load. */

    register u32 flag __asm__("$3"); /* DEBT(REG): flag in $3 holds the branch selector for choosing the vector initialization. */

    {
        u32 one = 0x3F800000;
        __asm__("" : "+r"(one) : "r"(a0)); /* DEBT(ORDER): materialize 1.0f after opus_no_get return */
        __asm__ volatile("lqc2     $vf31, 0x90(%0)\n"
                         "lqc2     $vf30, 0x90(%1)\n"
                         "vsub.xyzw $vf31, $vf30, $vf31\n"
                         "sqc2     $vf31, 0(%2)"
                         :
                         : "r"(s1), "r"(a0), "r"(s2)
                         : "memory");
        s2->result.bits[3] = one;
        __asm__(""); /* DEBT(ORDER): Keep memory accesses on their original side of the update of flag. */
    }
    flag = s2->flags & 0x400;
    if (flag) {
        MMI_SQ_ZERO(0x10, s2);
        s0 = (u8 *)s2 + 0x40;
        op_vector_m(s0, (u8 *)s2 + 0x10, s2);
    } else {
        s0 = (u8 *)s2 + 0x40;
        op_vector_m(s0, s3->pos, s2);
        {
            u32 one = 0x3F800000;
            __asm__("" : "+r"(one), "+r"(s0)); /* DEBT(ORDER): materialize 1.0f and keep s0 base before VU0 block */
            __asm__ volatile("lqc2     $vf31, 0x90(%0)\n"
                             "sqc2     $vf31, 0x30(%1)"
                             :
                             : "r"(s3), "r"(s0)
                             : "memory");
            *(u32 *)((u8 *)s0 + 0x3C) = one;
        }
    }
    if ((s16)s2->flags & 0x8000) {
        op_mul_m(s3->data.localMatrix, s2->localMatrix, s0);
    } else if (s2->flags & 0x200) {
        sceVu0CameraMatrix(s3->data.localMatrix, (float *)(s3->pos), s2, (s32 *)g_OpuLocalEtcUpVec);
    } else {
        op_m_copy(s3->data.localMatrix, s0);
    }
    return s4 + 3;
}

void opus_get_bone_matrix(void *dst, Chr *chr, int bone);
void opus_chara_root_m_get(void *dst, Chr *chr);
void opus_chara_matrix_jack(Chr *chr, float *matrix);
void op_rot_m(void *a, void *b, void *c);
void op_trans_m(void *a, void *b, void *c);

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
    s16 *p;
    int idx;

    if (id == 0) {
        return th->localMatrix;
    }
    if (id >= 0) {
search:
        p = slots->lists[1];
        for (idx = *p; idx >= 0; idx = *++p) {
            sub = &slots->subs[idx];
            if (sub->serial == id) {
                return sub->data.localMatrix;
            }
        }
        p = slots->lists[0];
        for (idx = *p; idx >= 0; idx = *++p) {
            sub = &slots->subs[idx];
            if (sub->serial == id) {
                return sub->data.localMatrix;
            }
        }
        p = slots->lists[2];
        for (idx = *p; idx >= 0; idx = *++p) {
            sub = &slots->subs[idx];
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
        OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
        sub = e->sub;
        id = (sub->serial & 0x7FF0) | (id & 0xF);
        goto search; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    for (; id < 0; id++) {
        sub = &slots->subs[sub->parentIndex];
    }
    return sub->data.localMatrix;
}

void opus_view_screen_matrix(void *a)
{
    sceVu0ViewScreenMatrix(a, 512.0f, 0.8f, 0.87285f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
}

u16 *ope_md(ScriptThread *thread, u16 *op)
{
    int *entry;
    ScriptSub *state;

    state = thread->sub;
    entry = op_oef2_a_get(thread->pool.resources[state->resourceIndex].effect, 4, op[1]);
    state->drawSelector = 2;
    state->data.draw.playback.resource = entry;
    state->data.draw.flags = 0x80;
    state->data.draw.mode.drawId = 0x48;

    state->a8.ub[0] = ((s16)thread->flags & 0xE000) >> 13;
    state->a8.ub[1] = ((u32)thread->flags & 0xE00) >> 9;

    opus_draw_on(&thread->pool.slots, thread->slotIndex);
    return op + 2;
}

void op_md_tex0_change_tbp_cbp(OmdH *a0, u16 a1, u16 a2);
void op_md_tex0_reset(void *md, u64 tex0);
void opus_md_tex0_reset_multi(Oef2Hdr *a, int lo, int hi, u64 arg);
extern int g_OpuMdEtcVnIndexDone;
extern float g_OpScreenMatrix[];
extern float g_OpCameraMatrix[];

static inline u64 opuReadTex0(const s16 *words)
{
    register u64 value __asm__("$16"); /* DEBT(REG): value in $16 holds the packed texture descriptor reconstructed from its fields. */

    __asm__ volatile("lh       $2, 0(%1)\n\t"
                     "lh       $3, 4(%1)\n\t"
                     "pextlh   %0, $3, $2\n\t"
                     "lh       $2, 2(%1)\n\t"
                     "lh       $3, 6(%1)\n\t"
                     "pextlh   $2, $3, $2\n\t"
                     "pextlh   %0, $2, %0"
                     : "=&r"(value)
                     : "r"(words)
                     : "$2", "$3", "memory");
    return value;
}

u16 *opu_md_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Oef2Hdr *res = th->pool.resources[sub->resourceIndex].effect;
    OmdH *md = op_oef2_a_get(res, 4, pc[1]);
    u64 tex0;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        void *buf = (void *)op_malloc(th->pool.heap, op_md_size_get(md));
        op_md_copy(md, buf);
        op_oef2_a_set(res, 4, (s16)pc[2], buf);
        pc += 3;
        break;
    }
    case 0x1000:
        op_free(th->pool.heap, md);
        pc += 2;
        break;
    case 0x2000: {
        u64 *t = (u64 *)op_oef2_a_get(res, 2, (s16)pc[2]);
        pc += 3;
        op_md_tex0_change(md, *t);
        break;
    }
    case 0x3000:
        op_md_tex0_change_tbp_cbp(md, pc[2], pc[3]);
        pc += 4;
        break;
    case 0x4000: {
        s16 *p = (s16 *)((u8 *)pc + (s16)pc[2]);
        u64 t = opuReadTex0(p);
        op_md_tex0_reset(md, t);
        pc += 3;
        break;
    }
    case 0x5000: {
        void *m = op_oef2_a_get(res, 4, (s16)pc[1]);
        void *m40, *mC0, *loc;
        if (g_OpuMdEtcVnIndexDone == 0) {
            int t;
            op_md_vn_index(m, (void *)0x6800000, (void *)0x6C00000);
            t = g_OpuMdEtcVnIndexDone + 1;
            g_OpuMdEtcVnIndexDone = t;
        }
        m40 = th->m40[0];
        mC0 = th->mC0[0];
        pc += 2;
        op_unit_m_scale(th, sub->params[0].w * 0.000000476837158203125f);
        loc = opus_local_get(th, sub);
        op_mul_m(m40, g_OpScreenMatrix, g_OpCameraMatrix);
        op_mul_m(mC0, loc, th);
        op_mul_m(mC0, g_OpScreenMatrix, mC0);
        opu_md_etc_draw(m, mC0, th, m40, th->pool.slots.workBuffer);
        break;
    }
    case 0x6000: {
        s16 *p = (s16 *)((u8 *)pc + (s16)pc[3]);
        u64 t = opuReadTex0(p);
        opus_md_tex0_reset_multi(res, (s16)pc[1], (s16)pc[2], t);
        pc += 4;
        break;
    }
    }
    return pc;
}

void opus_md_tex0_reset_multi(Oef2Hdr *a, int lo, int hi, u64 arg)
{
    int i;
    int *v;

    for (i = lo; i <= hi; i++) {
        v = op_oef2_a_get(a, 4, i);
        if (v != 0) {
            op_md_tex0_reset(v, arg);
        }
    }
}

u16 *ope_draw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        register u8 b __asm__("$3") = pc[1];
        sub->drawSelector = b;
        sub->a8.operands[0] = pc[2];
        sub->a8.operands[1] = pc[3];
        pc += 4;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    case 0x1000:
        sub->data.draw.flags = pc[1] | sub->data.draw.flags;
        pc += 2;
        break;
    case 0x2000:
        sub->drawSelector = pc[1];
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

u16 *opu_part_init(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Oef2Hdr *res = th->pool.resources[sub->resourceIndex].effect;
    OpusPoolCallbacks *ops;
    float h, w;
    int v;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        v = (s16)pc[2];
        sub->data.particle.config = op_oef2_a_get(res, 8, (s16)pc[1]);
        sub->data.particle.partIndex = v;
        sub->data.particle.scale = (s16)pc[3] * 0.00390625f;
        pc += 4;
        ops = &th->pool.callbacks->pool;
        ops->prepareParticle(sub);
        ops->startParticle(sub);
        sub->drawSelector = OPUS_PARTICLE_DRAW;
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        h = MsGetChrHeight(sub->characterId);
        w = MsGetChrWidth(sub->characterId);
        if (h < w) {
            h = w;
        }
        h /= 18.0f;
        pc += 1;
        sub->data.particle.scale *= h;
        break;
    case 0x2000: {
        void *part = op_oef2_entry_link(op_oef2_a_get(res, 8, (s16)pc[1]), (s16)pc[2]);
        op_oef2_a_set(res, 4, (s16)pc[3], part);
        pc += 4;
        break;
    }
    }
    return pc;
}


void pppSetMatrix_p(void *) __asm__("pppSetMatrix");

/* Square inline op_m_copy: four 128-bit quadwords loaded then stored in strict 0..3 order
 * (volatile: Square's op_m_copy helper uses volatile u_long128 * to preserve quadword order) */
#define OPU_PART_M_COPY(d, s) \
    { \
        u_long128 q0, q1, q2, q3; \
        q0 = ((volatile u_long128 *)(s))[0]; /* volatile: Square inline op_m_copy quadword order */ \
        q1 = ((volatile u_long128 *)(s))[1]; /* volatile: Square inline op_m_copy quadword order */ \
        q2 = ((volatile u_long128 *)(s))[2]; /* volatile: Square inline op_m_copy quadword order */ \
        q3 = ((volatile u_long128 *)(s))[3]; /* volatile: Square inline op_m_copy quadword order */ \
        ((volatile u_long128 *)(d))[0] = q0; /* volatile: Square inline op_m_copy quadword order */ \
        ((volatile u_long128 *)(d))[1] = q1; /* volatile: Square inline op_m_copy quadword order */ \
        ((volatile u_long128 *)(d))[2] = q2; /* volatile: Square inline op_m_copy quadword order */ \
        ((volatile u_long128 *)(d))[3] = q3; /* volatile: Square inline op_m_copy quadword order */ \
    }

u16 *opu_part_run(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    Slot80 *p;
    u8 *e;
    float *f = th->result.values[0];
    s8 r;
    void *loc;
    u8 *base;

    if (sub->drawSelector == OPUS_PARTICLE_DRAW) {
        if (th->updatesPaused != 0) {
            g_pppUpdatePaused = -1;
        } else {
            g_pppUpdatePaused = 0;
        }
        g_pppChrScale.x = 1.0f;
        g_pppChrScale.y = 1.0f;
        g_pppChrScale.z = 1.0f;
        g_pppChrScale.w = 1.0f;
        p = sub->work.particle;
        if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
            p->scale[0] = 0;
            p->scale[1] = 0;
            p->scale[2] = 0;
            p->scale[3] = 0;
        } else {
            u8 *c = sub->data.particle.color;
            p->scale[0] = c[0] << 5;
            p->scale[1] = c[1] << 5;
            p->scale[2] = c[2] << 5;
            p->scale[3] = c[3] << 5;
        }
        base = (u8 *)sub->data.particle.config;
        e = base + (sub->data.particle.partIndex * 16 + 0x20);
        p->pose.position.x = sub->pos[0];
        p->pose.position.y = sub->pos[1];
        p->pose.position.z = sub->pos[2];
        p->pose.position.w = 1.0f;
        f[0] = sub->params[0].xyz[0] * 16.0f;
        f[1] = sub->params[0].xyz[1] * 16.0f;
        f[2] = sub->params[0].xyz[2] * 16.0f;
        f[3] = 1.0f;
        {
            base = (u8 *)p->pose.angles;
            if (sub->data.particle.flags & 1) {
                f[1] = -f[1];
            }
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "vftoi0.xyzw $vf31, $vf31\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(th), "r"(base)
                             : "memory");
        }
        sceVu0ScaleVector(p->pose.scale, e, sub->data.particle.scale * sub->params[0].w * 0.00390625f);
        pppSetMatrix_p(p);
        loc = opus_local_get(th, sub);
        op_m_copy(g_pppCameraMatrix, loc);
        {
            register u_long128 *cp __asm__("$6");
            u_long128 *cq;
            if (sub->matrixFlags & OPUS_ALT_MATRIX) {
                cp = (u_long128 *)g_OpViewScreenMatrix;
                cq = (u_long128 *)g_pppScreenMatrix;
                OPU_PART_M_COPY(cq, cp);
            } else {
                cq = (u_long128 *)th->m2C0;
                cp = (u_long128 *)g_pppScreenMatrix;
                __asm__("" : "+r"(cq)); /* DEBT(ORDER): compute both addresses before the quad loads */
                OPU_PART_M_COPY(cp, cq);
            }
        }
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        if (sub->flags.mode & OPUS_GLOBAL_PACKET) {
            g_pppPacketPtr = (u8 *)g_OpGlobalPacketCursor;
        } else {
            g_pppPacketPtr = th->pool.packetCursor;
        }
        r = th->pool.callbacks->pool.runParticle(th->sub);
        if (sub->flags.mode & OPUS_GLOBAL_PACKET) {
            g_OpGlobalPacketCursor = (sptr)g_pppPacketPtr;
        } else {
            th->pool.packetCursor = g_pppPacketPtr;
        }
        if (r == 0) {
            goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return opusJumpAt(pc, 1);
next:
    return pc + 2;
}


u16 *opu_part_kill(ScriptThread *o, u16 *pc)
{
    o->pool.callbacks->pool.releaseSub(o->sub);
    return pc + 1;
}

u32 op_part_init_check(const HeapCfg *config) {
    return DISC_ADDR(config->res) > 0xFFFFF;
}

int opus_motion_set(int id, int seq, int flag);
int MsEffectCheckMotion2(int chrid);
void Ch_MotionSetNextHokan(Chr *chr, int v);
void Ch_ClothReset2(Chr *chr);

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
        if (th->inBattle != 0 && sub->characterId < 0x20) {
            wait = (MsEffectCheckMotion2(sub->characterId) == 0);
            if (wait) {
                wait = 1;
            } else {
                wait = 0;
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
    ScriptSub *u = th->sub;
    Chr *c = owu_chr_hd[u->characterId];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        Ch_SetMotionSpeed(c, pc[1]);
        pc += 2;
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsEffectEndMotion(u->characterId, 0);
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        MsEffectEndMotion(u->characterId, g_OpuMotionIdTable[pc[1]]);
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
void opus_rt_m_chara(void *dst, int id, float scale, void *a2, void *a3, int live);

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
        if (((int (*)(int))opus_chara_center_check)(sub->characterId) == 0) {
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
        float xz = sub->params[0].w * 0.00390625f * 0.001f;
        th->m40[0][2] = xz;
        th->m40[0][0] = xz;
        th->m40[0][1] = sub->params[1].w * 0.00390625f * 0.001f;
        op_unit_m_scale2(th, th->m40[0]);
        op_rt_m(th, th, sub->params[0].xyz, sub->pos);
do_jack:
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

u16 *opu_v_en_bone(ScriptThread *th, u16 *pc)
{
    register float *r2_2_1 __asm__("$2");
    register s32 r2_7_1 __asm__("$7");
    ScriptSub *sub = th->sub;
    int flag1 = th->flags & 1;
    u16 bone = pc[1];
    Chr *chr = owu_chr_hd[sub->characterId];
    float scale = Ch_GetDataScale(chr);
    float f;
    float *p30;
    int max_bone;
    int tmp0;

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0:
        if (flag1) {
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
        if (flag1) {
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
        if (flag1) {
            Ch_OptposGet(chr, bone, th);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 2;
        break;
    case 3: {
        int n = Ch_GetNbElem(chr);
        max_bone = n - 1;
        if (max_bone >= 4) {
            bone = op_irandom_p(n - 5) + 4;
        } else {
            bone = max_bone;
        }
        if ((int)bone > max_bone) {
            bone = max_bone;
        }
        if (flag1) {
            opus_chara_root_m_get(th, chr);
            opus_get_bone_matrix(th->m40[0], chr, bone);
            op_apply_m_w1(th, th, th->m40[3]);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 1;
        break;
    }
    case 4: {
        r2_2_1 = sub->params[0].xyz;
        __asm__("" :  : "r"(r2_2_1)); /* DEBT(ORDER): materialize the vector base before indexing by bone */
        p30 = r2_2_1;
        f = p30[bone];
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
        if (flag1) {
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
    case 6: {
        r2_7_1 = Ch_GetNbElem(chr) - 1;
        __asm__("" : "+r"(r2_7_1)); /* DEBT(ORDER): finish subtracting one before the bounds check */
        max_bone = r2_7_1;
        tmp0 = (s16)pc[2];
        if (tmp0 < r2_7_1) {
            r2_7_1 = tmp0;
        }
        tmp0 = (s16)pc[1];
        bone = op_irandom_p(r2_7_1 - tmp0) + tmp0;
        if ((int)bone > max_bone) {
            bone = max_bone;
        }
        if (flag1) {
            Ch_ElemGetPos(chr, bone, 0, &th->result.vectors[0]);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 3;
        break;
    }
    case 7: {
        s16 *tbl = (s16 *)((u8 *)pc + (s16)pc[1]);
        s16 idx;
        tmp0 = tbl[0];
        idx = op_irandom_p(tmp0);
        if (idx >= tmp0) {
            idx = tmp0 - 1;
        }
        bone = (u16)tbl[idx + 1];
        if (flag1) {
            Ch_ElemGetPos(chr, bone, 0, &th->result.vectors[0]);
            op_xyz_scale(sub->params[1].xyz, th->result.values[0], 16.0f);
        }
        pc += 2;
        break;
    }
    case 8: {
        int ang;
        float *pC0;
        register u8 b __asm__("$3") = sub->flags.mode; /* DEBT(REG): keep the selector in v1 across the sine table address load */

        ang = *(u32 *)&sub->params[1].xyz[2];
        VU0_FTOI0_INPLACE(ang);
        ang &= 0xFFF;
        {
            float *sin_tbl;
            __asm__ volatile("lui %0, %%hi(eff_sin_t)" : "=r"(sin_tbl)); /* DEBT(FAKE): split eff_sin_t load around mode |= 4 */
            b |= OPUS_SKIP_POSITION_UPDATE;
            __asm__ volatile("addiu %0, %0, %%lo(eff_sin_t)" : "+r"(sin_tbl)); /* DEBT(FAKE): complete eff_sin_t address */
            sub->flags.mode = b;
            f = sin_tbl[ang];
            th->result.vectors[0].x = (f * sub->params[1].xyz[0] * 0.0625f) / 0.001f;
            {
                int tmp_ang = ang + 0x400;
                ang = tmp_ang & 0xFFF;
            }
            {
                int sh = ang << 2;
                f = *(float *)(sh + (uptr)sin_tbl);
            }
        }
        th->result.vectors[0].z = (f * sub->params[1].xyz[0] * 0.0625f) / 0.001f;
        th->result.vectors[0].y = (sub->params[1].xyz[1] * 0.0625f) / 0.001f;
        pC0 = th->mC0[0];
        {
            int oidx = ((s16)pc[2] << 18) >> 16;
            u8 *p0;
            int i1;
            int i2;
            u8 *p1;
            u8 *p2;
            float *fp;

            p0 = g_OpuVEnBoneAxisOrderTable + oidx;
            i1 = oidx + 1;
            r2_7_1 = *p0;
            p1 = i1 + g_OpuVEnBoneAxisOrderTable;
            i2 = oidx + 2;
            p2 = i2 + g_OpuVEnBoneAxisOrderTable;
            fp = &pC0[r2_7_1];
            *fp = th->result.vectors[0].x;
            r2_7_1 = *p1;
            fp = &pC0[r2_7_1];
            *fp = th->result.vectors[0].y;
            {
                register u32 b2 __asm__("$6") = *p2; /* DEBT(REG): load the last axis index into a2 before scaling */
                r2_7_1 = b2 << 2;
            }
            r2_2_1 = (float *)((u8 *)pC0 + r2_7_1);
            __asm__("" : "+r"(r2_2_1)); /* DEBT(ORDER): finish forming the address before loading Z */
            *r2_2_1 = th->result.vectors[0].z;
        }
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
            f *= 0.00390625f;
            opus_chara_root_m_get(th, chr);
            opus_get_bone_matrix(th->m40[0], chr, (s16)pc[2]);
            opus_get_bone_matrix(th->m80[0], chr, (s16)pc[3]);
            op_mul_m(th->mC0[0], th, th->m40[3]);
            op_mul_m(th->mC0[1], th, th->m80[3]);
            {
                /* INLINE_ASM: Lerp weapon bone positions th->mC0[0..1] by f and scale by 16.0f into sub->pos.
                 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions (lqc2/qmtc2.ni/vsub/vmulx/vadd/sqc2).
                 * Consumes: th (mC0[0..1] at +0xC0/+0xD0), f (lerp factor), sub (output at +0x40).
                 * Clobbers: $3 (explicitly written by lui $3, 0x4180), memory. */
                u32 fraction;
                __asm__ volatile("lqc2 $vf24, 0xC0(%1)\n\t"
                                 "lqc2 $vf25, 0xD0(%1)\n\t"
                                 "mfc1 %0, %2\n\t"
                                 "qmtc2.ni %0, $vf26\n\t"
                                 "lui $3, 0x4180\n\t"
                                 "qmtc2.ni $3, $vf27\n\t"
                                 "vsub.xyz $vf31, $vf25, $vf24\n\t"
                                 "vmulx.xyz $vf31, $vf31, $vf26x\n\t"
                                 "vadd.xyz $vf31, $vf31, $vf24\n\t"
                                 "vmulx.xyz $vf31, $vf31, $vf27x\n\t"
                                 "sqc2 $vf31, 0x40(%3)"
                                 : "=&r"(fraction)
                                 : "r"(th), "f"(f), "r"(sub)
                                 : "$3", "memory");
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
    op_xyz_scale(sub->pos, sub->params[1].xyz, 0.0625f);
    return pc;
}

int op_mdc_size_get(Chr *chr, int b, int c);
void *op_malloc(void *, int);
int opus_get_chr_status_index(Chr *, int, int);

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
            int st;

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
            st = opus_get_chr_status_index(chr, 0, 0);
            {
                OpCharacterStatus *entry = &owu_chr_status[st];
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
        *(u32 *)th = 0;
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
            MdcModelEntry *ent;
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
                *(u32 *)th = 0;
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
                __asm__("" : "+r"(m100)); /* DEBT(ORDER): load the index address between matrix stores */
                m100->localMatrix = slot;
                fv = *fp_v1;
                __asm__("" : "+r"(pc) : "f"(fv)); /* DEBT(ORDER): read the index before advancing pc */
                pc += 7;
                fv2 = fv;
                __asm__("" : "+f"(fv2)); /* DEBT(ORDER): advance pc before converting the index */
                entryIndex = (int)fv2;
            }
            ent = &mdc->entries[entryIndex];
            op_mul_m(slot, slot, ent->mat);
            op_mul_m(mC0, loc, slot);
            op_mul_m(mC0, th->m2C0[0], mC0);
            op_md_chara_path3(mdcModel(ent), m100);
            break;
        }
    }
    return pc;
}

u16 *opu_situation(ScriptThread *th, u16 *pc)
{
    u_long128 buf[64];
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        ((void (*)(Chr *, s16))Ch_DrawSetSituation)(owu_chr_hd[sub->characterId], (s16)pc[1]);
        pc += 2;
        break;
    case 0x1000:
        opus_copy_1k_save((u_long128 *)th, buf);
        Ch_DrawMainSituation((s16)pc[1]);
        pc += 2;
        opus_copy_1k_restore((u_long128 *)th, buf);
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

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, assembly control flow. */
u16 *opu_matrix_bone(ScriptThread *s2, u16 *s3)
{
    ScriptSub *s4 = s2->sub;
    Chr *s5 = owu_chr_hd[s4->characterId];
    int s0;
    void *m40, *m80, *mC0;

    switch ((s16)s2->flags & 0xF000) {
    case 0x0000:
        opu_code_name_print(s2, s3);
        s0 = (s16)s3[1];
        break;
    case 0x1000:
        opu_code_name_print(s2, s3);
        s0 = (int)*(float *)((u8 *)s4 + ((u8 *)s3)[2]);
        break;
    default:
        return s3;
    }
    opus_chara_root_m_get(s2, s5);
    m40 = (u8 *)s2 + 0x40;
    opus_get_bone_matrix(m40, s5, s0);
    m80 = (u8 *)s2 + 0x80;
    op_mul_m(s2, s2, m40);
    mC0 = (u8 *)s2 + 0xC0;
    op_unit_m_scale(m80, 999.99993896484375f);
    op_xyz_scale((float *)mC0, (float *)((u8 *)s4 + 0x90), 999.99993896484375f);
    op_rt_m(m80, m80, (u8 *)s4 + 0x30, mC0);
    op_mul_m(s2, s2, m80);
    __asm__ volatile(
        "move $2, %0\n\t"
        "addiu $3, $0, 3\n"
        "1:\n\t"
        "lqc2 $vf31, 0($2)\n\t"
        "vmul.xyz $vf30, $vf31, $vf31\n\t"
        "vaddy.x $vf30, $vf30, $vf30y\n\t"
        "vaddz.x $vf30, $vf30, $vf30z\n\t"
        "vsqrt Q, $vf30x\n\t"
        "vwaitq\n\t"
        "vaddq.x $vf30, $vf0, Q\n\t"
        "vdiv Q, $vf0w, $vf30x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf29, $vf31, Q\n\t"
        "sqc2 $vf29, 0($2)\n\t"
        ".set noreorder\n\t"
        "addi $3, $3, -1\n\t"
        "bnez $3, 1b\n\t"
        "addiu $2, $2, 16\n\t"
        "nop\n\t"
        ".set reorder"
        : : "r"(s2) : "$2", "$3", "memory");
    s3 += 2;
    op_mul_m((u8 *)s4 + 0xC0, (u8 *)s2 + 0x280, s2);
    return s3;
}

float MsGetChrGround(int a);
enum {
    MDC_BREAK_BASE = 0x1B00000,
    MDC_BREAK_STRIDE = 0x100000,
    MDC_BREAK_SLOTS = 3,
    MDC_BREAK_MODEL = MDC_BREAK_BASE + MDC_BREAK_SLOTS * MDC_BREAK_STRIDE
};
void MsEffectWaitFlag(int a);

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


void opus_get_bone_matrix(void *dst, Chr *chr, int bone)
{
    Vec4 sp;
    u8 *d = dst;

    if (bone & 0x8000) {
        Ch_ElemGetBaseMatrix(chr, Ch_OptposGetElement(chr, bone & 0xFF, &sp), d);
        op_apply_m_w1(d + 0x30, d, &sp);
    } else {
        Ch_ElemGetBaseMatrix(chr, bone, dst);
        MMI_SQ_ZERO(0x40, d);
    }
}

struct Chr;
extern void _opu_Ch_OptposGet(struct Chr *chr, int index, void *dst) __asm__("Ch_OptposGet");

void opus_get_bone_vertex(Vec4 *v, Chr *chr, int bone)
{
    Vec4 unused; /* DEBT(PADDING): the original frame has 16 more bytes */

    if (bone & 0x8000) {
        _opu_Ch_OptposGet(chr, bone & 0x7FFF, v);
    } else {
        Ch_ElemGetPos(chr, bone, 0, v);
    }
}

void opus_chara_root_m_get(void *dst, Chr *chr)
{
    float *v = Ch_GetOrgMatrix(chr);

    if (v != 0) {
        op_m_copy(dst, v);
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

void opus_rt_m_chara(void *dst, int id, float scale, void *a2, void *a3, int live)
{
    Vec4 v;
    Chr *chr = owu_chr_hd[id];

    if (live != 0 && id < 0x20) {
        MsGetChrScale(id, &v);
    } else {
        v.x = Ch_GetScaleX(chr);
        v.y = Ch_GetScaleY(chr);
        v.z = Ch_GetScaleZ(chr);
    }
    op_xyz_scale((float *)&v, (float *)&v, Ch_GetDataScale(chr) * scale * 0.001f * 0.00390625f);
    op_unit_m_scale2(dst, &v);
    if (a2 != 0) {
        if (a3 != 0) {
            op_rt_m(dst, dst, a2, a3);
            return;
        }
        op_rot_m(dst, dst, a2);
    }
    if (a3 != 0) {
        op_trans_m(dst, dst, a3);
    }
}
