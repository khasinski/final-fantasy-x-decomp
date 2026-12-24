/* tu_325 0x2b0fc0-0x2b1720: medium; ~opf (config/tu_map.tsv) */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

#include "opf_vu0.h"


u16 *opf_normal(ScriptThread *thread, u16 *pc)
{
    u16 *ret;

    OPF_POS_FROM_PARAM(ret, thread->sub, pc);
    return ret;
}

extern float eff_sin_t[];
void op_rt_m(void *dst, void *m, void *rot, void *pos);
void op_apply_m_w1(void *dst, void *m, void *src);
void op_xyz_scale(float *dst, float *src, float s);

/* Position on a horizontal circle around another slot: params[1] = radius, height, angle */
u16 *opf_cir(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    float radius;
    float t;
    u32 ang;

    OPF_LOAD_FTOI0(ang, sub->params[1].xyz[2]);
    ang &= 0xFFF;
    radius = sub->params[1].xyz[0];
    t = eff_sin_t[ang];
    sub->pos[0] = t * radius * 0.0625f + origin->pos[0];
    ang = (ang + 0x400) & 0xFFF;
    t = eff_sin_t[ang];
    sub->pos[2] = t * radius * 0.0625f + origin->pos[2];
    sub->pos[1] = origin->pos[1] + sub->params[1].xyz[1] * 0.0625f;
    return pc;
}

/* The same with an absolute height */
u16 *opf_cir_y(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    float radius;
    float t;
    u32 ang;

    OPF_LOAD_FTOI0(ang, sub->params[1].xyz[2]);
    ang &= 0xFFF;
    radius = sub->params[1].xyz[0];
    t = eff_sin_t[ang];
    sub->pos[0] = t * radius * 0.0625f + origin->pos[0];
    ang = (ang + 0x400) & 0xFFF;
    t = eff_sin_t[ang];
    sub->pos[2] = t * radius * 0.0625f + origin->pos[2];
    sub->pos[1] = sub->params[1].xyz[1] * 0.0625f;
    return pc;
}

/* As opf_cir, and the flag 0x2000 while the radius is at least the horizontal distance between the two slots plus params[0].x */
u16 *opf_cir2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    ScriptSub *other = opus_no_get(&th->pool, sub, sub->motion.id[1]);
    float radius;
    float distance;
    float dx;
    float dz;
    float t;
    u32 ang;

    OPF_LOAD_FTOI0(ang, sub->params[1].xyz[2]);
    ang &= 0xFFF;
    radius = sub->params[1].xyz[0];
    t = eff_sin_t[ang];
    sub->pos[0] = t * radius * 0.0625f + origin->pos[0];
    ang = (ang + 0x400) & 0xFFF;
    t = eff_sin_t[ang];
    sub->pos[2] = t * radius * 0.0625f + origin->pos[2];
    sub->pos[1] = origin->pos[1] + sub->params[1].xyz[1] * 0.0625f;
    dx = other->pos[0] - origin->pos[0];
    dz = other->pos[2] - origin->pos[2];
    OPF_SQRT(distance, dx * dx + dz * dz);
    t = distance + sub->params[0].xyz[0] * 0.0625f;
    if (radius * 0.0625f < t) {
        sub->flags.events &= 0xDFFF;
    } else {
        sub->flags.events |= 0x2000;
    }
    return pc;
}


static inline u16 *opfCircle(ScriptThread *th, u16 *pc, int xy)
{
    ScriptSub *s = th->sub;
    float angle = *OPUS_FLOAT_AT(s, s->motion.circle.angleOffset);
    float radius = *OPUS_FLOAT_AT(s, s->motion.circle.radiusOffset);
    float height = (s->motion.circle.heightOffset != 0) ? *OPUS_FLOAT_AT(s, s->motion.circle.heightOffset) : 0.0f;
    int ang = (int)angle & 0xFFF;
    int sineAxis = xy ? 1 : 0;
    int cosineAxis = xy ? 0 : 2;
    int heightAxis = xy ? 2 : 1;
    float sineBase = s->params[1].xyz[sineAxis];
    float scale = 0.0625f;
    float cosineBase = s->params[1].xyz[cosineAxis];
    float heightBase = s->params[1].xyz[heightAxis];
    float t;

    t = eff_sin_t[ang];
    s->pos[sineAxis] = (t * radius + sineBase) * scale;
    t = eff_sin_t[(ang + 0x400) & 0xFFF];
    s->pos[cosineAxis] = (t * radius + cosineBase) * scale;
    s->pos[heightAxis] = (heightBase + height) * scale;
    return pc;
}

u16 *opf_cir_gw(ScriptThread *th, u16 *pc)
{
    return opfCircle(th, pc, 0);
}

u16 *opf_cirz_gw(ScriptThread *th, u16 *pc)
{
    return opfCircle(th, pc, 1);
}

u16 *opf_sph(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float *point = th->workMatrix.values[0];
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    u_long128 q;
    u32 z;

    op_unit_m(th);
    op_rt_m(th, th, sub->params[0].xyz, origin->pos);
    op_xyz_scale(point, sub->params[1].xyz, 0.0625f);
    op_apply_m_w1(point, th, point);
    q = *(u_long128 *)point;
    OPF_STORE_XY(sub, offsetof(ScriptSub, pos), q);
    OPF_GET_Z_APART(z, q);
    __builtin_memcpy(&sub->pos[2], &z, sizeof(z));
    return pc;
}

/* Store xyz only. The fourth lane belongs to the script. */
static inline void opfStorePosition(float *dst, u_long128 q)
{
    u32 z;
    OPF_STORE_XY(dst, 0, q);
    OPF_GET_Z(z, q);
    __builtin_memcpy(&dst[2], &z, sizeof(z));
}

u16 *opf_rel(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpusPool *pool = &th->pool;
    ScriptSub *first;
    ScriptSub *second;
    float *factor;
    register float *dst __asm__("$5"); /* DEBT(REG): Use a1 for the output across the VU interpolation. */
    float *start;
    register float *end __asm__("$4"); /* DEBT(REG): Pass the second endpoint to the VU load via a0. */
    u_long128 q;

    {
        s16 idx1 = sub->motion.id[0];
        ScriptSub *owner = sub;
        first = opus_no_get(pool, owner, idx1);
    }
    {
        int idx2 = sub->motion.id[1];
        ScriptSub *owner;
        owner = sub;
        second = opus_no_get(pool, owner, idx2);
    }
    dst = sub->pos;
    start = first->pos;
    end = second->pos;
    factor = sub->params[1].xyz;
    __asm__("" :  : "r"(factor)); /* DEBT(ORDER): Form both addresses before loading the scale. */
    q = opf_lerp(factor, start, end);
    opfStorePosition(dst, q);
    return pc;
}

u16 *opf_rel2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *target = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    float x = sub->interpolationStartX;
    register float *dst __asm__("$6"); /* DEBT(REG): Keep the destination in a2 while staging the start point. */
    register float *end __asm__("$5"); /* DEBT(REG): Use a1 for the end position during the VU loads. */
    register float *factor __asm__("$4"); /* DEBT(REG): Use a0 for the interpolation factor. */
    u_long128 q;

    dst = sub->pos;
    end = target->pos;
    factor = sub->params[1].xyz;
    __asm__("" :  : "r"(factor)); /* DEBT(ORDER): Prepare the factor and endpoint before staging XYZ. */
    th->result.vectors[0].x = x;
    th->result.vectors[0].y = sub->params[1].xyz[1];
    th->result.vectors[0].z = sub->params[1].xyz[2];
    __asm__(""); /* DEBT(ORDER): Publish all three components before the VU load. */
    q = opf_lerp(factor, th->result.values[0], end);
    opfStorePosition(dst, q);
    return pc;
}

extern char g_OpfSplNoTableMsg[];
void DebugPrintf(char *fmt, ...);
void func_002EA328(int status) __attribute__((noreturn));

void opf_spl_gw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *base = opus_no_get(&th->pool, sub, sub->motion.spline.source);
    OpuSplBuf *sp = base->work.spline;

    if (sp == 0) {
        DebugPrintf(g_OpfSplNoTableMsg);
        func_002EA328(1);
    }
    op_spline_xyz(th->result.values[0], *OPUS_FLOAT_AT(sub, sub->motion.spline.factorOffset) * (1.0f / 256.0f), sp->path.values, sp->table, sp->count);
    if (sp->local != 0) {
        op_xyz_scale(sub->pos, th->result.values[0], 16.0f);
    } else {
        op_xyz_scale(sub->pos, th->result.values[0], 1.0f);
    }
}
