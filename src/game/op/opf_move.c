/* tu_325 0x2b0fc0-0x2b1720: medium; ~opf (config/tu_map.tsv) */
/* Position updates of the effect scripts. The interpreter in opus_294CD8.c and the vector commands in opu_29DC40.c
 * call one of these ten functions, chosen by a number in the script slot. It sets the position of the slot from its
 * own vector, on a circle around another slot or a point, on a sphere around another slot, between two positions, or
 * along a spline. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/opus_operand.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_light.h"
#include "opf_vu0.h"

/* The script operands are in units of 1/16, angles in 4096 steps for one turn; eff_sin_t has the sine of each step. */
#define ANGLE_MASK 0xFFF
#define ANGLE_QUARTER 0x400

/* The position is params[1] / 16. */
u16 *opf_normal(ScriptThread *thread, u16 *pc)
{
    u16 *ret;

    OPF_POS_FROM_PARAM(ret, thread->sub, pc);
    return ret;
}

#if defined(__R5900__) && !defined(FFX_PARTIAL_EE)
/* Effect scripts wrap their 12-bit angle once per revolution. */
float eff_sin_t[4096] PAL_DATA("op_sine") = {
#include "../../../build/pal_sine_effect.inc"
};
#else
extern float eff_sin_t[];
#endif
void op_rt_m(void *dst, void *m, void *rot, void *pos);
void op_apply_m_w1(void *dst, void *m, void *src);

/* Sets x and z to the point of the circle around origin: params[1] = radius, height, angle. */
static inline void opfCircleXz(ScriptSub *sub, ScriptSub *origin)
{
    float radius;
    float sine;
    u32 angle;

    OPF_LOAD_FTOI0(angle, sub->params[1].xyz[2]);
    angle &= ANGLE_MASK;
    radius = sub->params[1].xyz[0];
    sine = eff_sin_t[angle];
    sub->pos[0] = sine * radius * 0.0625f + origin->pos[0];
    angle = (angle + ANGLE_QUARTER) & ANGLE_MASK;
    sine = eff_sin_t[angle];
    sub->pos[2] = sine * radius * 0.0625f + origin->pos[2];
}

/* On a horizontal circle around another slot, height relative to it */
u16 *opf_cir(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);

    opfCircleXz(sub, origin);
    sub->pos[1] = origin->pos[1] + sub->params[1].xyz[1] * 0.0625f;
    return pc;
}

/* The same with an absolute height */
u16 *opf_cir_y(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);

    opfCircleXz(sub, origin);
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
    u32 angle;

    OPF_LOAD_FTOI0(angle, sub->params[1].xyz[2]);
    angle &= ANGLE_MASK;
    radius = sub->params[1].xyz[0];
    t = eff_sin_t[angle];
    sub->pos[0] = t * radius * 0.0625f + origin->pos[0];
    angle = (angle + ANGLE_QUARTER) & ANGLE_MASK;
    t = eff_sin_t[angle];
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

/* On a circle around the point params[1]. The motion operands name the floats of the slot that hold angle, radius and height (0: none).
 * xy: an upright circle, else a horizontal one. */
static inline u16 *opfCircle(ScriptThread *th, u16 *pc, int xy)
{
    ScriptSub *sub = th->sub;
    float angle = *OPUS_FLOAT_AT(sub, sub->motion.circle.angleOffset);
    float radius = *OPUS_FLOAT_AT(sub, sub->motion.circle.radiusOffset);
    float height = (sub->motion.circle.heightOffset != 0) ? *OPUS_FLOAT_AT(sub, sub->motion.circle.heightOffset) : 0.0f;
    int step = (int)angle & ANGLE_MASK;
    int sineAxis = xy ? 1 : 0;
    int cosineAxis = xy ? 0 : 2;
    int heightAxis = xy ? 2 : 1;
    float sineBase = sub->params[1].xyz[sineAxis];
    float cosineBase = sub->params[1].xyz[cosineAxis];
    float heightBase = sub->params[1].xyz[heightAxis];
    float sine;

    sine = eff_sin_t[step];
    sub->pos[sineAxis] = (sine * radius + sineBase) * 0.0625f;
    sine = eff_sin_t[(step + ANGLE_QUARTER) & ANGLE_MASK];
    sub->pos[cosineAxis] = (sine * radius + cosineBase) * 0.0625f;
    sub->pos[heightAxis] = (heightBase + height) * 0.0625f;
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

/* On a sphere around another slot: the point params[1], turned by the angles params[0]. */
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

/* Between two slots, params[1].x / 256 of the way. */
u16 *opf_rel(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *first = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    ScriptSub *second = opus_no_get(&th->pool, sub, sub->motion.id[1]);

    VU0_LERP3_256(sub->pos, first->pos, second->pos, sub->params[1].xyz);
    return pc;
}

/* Between the point (interpolationStartX, params[1].y, params[1].z) and another slot. */
u16 *opf_rel2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *target = opus_no_get(&th->pool, sub, sub->motion.id[0]);

    th->result.vectors[0].x = sub->interpolationStartX;
    th->result.vectors[0].y = sub->params[1].xyz[1];
    th->result.vectors[0].z = sub->params[1].xyz[2];
    VU0_LERP3_256(sub->pos, th->result.values[0], target->pos, sub->params[1].xyz);
    return pc;
}

extern char g_OpfSplNoTableMsg[];

/* On the spline of another slot; a float of this slot says how far, 256 for the whole way. A slot without a spline is a fatal error. */
void opf_spl_gw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *source = opus_no_get(&th->pool, sub, sub->motion.spline.source);
    OpuSplBuf *spline = source->work.spline;

    if (spline == 0) {
        OpDebugPrintf(g_OpfSplNoTableMsg);
        func_002EA328(1);
    }
    op_spline_xyz(th->result.values[0], *OPUS_FLOAT_AT(sub, sub->motion.spline.factorOffset) * (1.0f / 256.0f), spline->path.values, spline->table, spline->count);
    if (spline->local != 0) {
        op_xyz_scale(sub->pos, th->result.values[0], 16.0f);
    } else {
        op_xyz_scale(sub->pos, th->result.values[0], 1.0f);
    }
}
