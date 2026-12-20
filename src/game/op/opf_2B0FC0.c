/* tu_325 0x2b0fc0-0x2b1720: medium; ~opf (config/tu_map.tsv) */
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

#include "vu0.h"


u16 *func_002B0FC0(ScriptThread *thread, u16 *pc)
{
    float *base;
    u16 *ret;
    base = thread->sub->params[0].xyz;
    __asm__ volatile("lui      $3, 0x3d80\n\t"
                     "qmtc2.ni $3, $vf26\n\t"
                     "lqc2     $vf21, 0x10(%1)\n\t"
                     "vmulx.xyzw $vf21, $vf21, $vf26x\n\t"
                     "sqc2     $vf21, 0x60(%1)\n\t"
                     "move     %0, %2"
                     : "=&r"(ret)
                     : "r"(base), "r"(pc)
                     : "$3", "memory");
    return ret;
}

extern float eff_sin_t[];
void op_unit_m(void *m);
void func_002B5348(void *dst, void *m, void *rot, void *pos);
void func_002B5880(void *dst, void *m, void *src);
void func_002B5978(float *dst, float *src, float s);

static inline u32 opfAngleBits(const ScriptSub *sub)
{
    union { float angle; u32 bits; } value;
    value.angle = sub->params[1].xyz[2];
    return value.bits;
}

static inline u16 *opfOrbit(ScriptThread *th, u16 *pc, int relativeHeight)
{
    ScriptSub *sub = th->sub;
    register ScriptSub *origin __asm__("$2") = opus_no_get(&th->pool, sub, sub->motion.id[0]); /* DEBT(REG): Keep the resolved origin in v0 until the sine lookup. */
    u32 ang;
    float *sineTable;
    register float radius __asm__("$f1"); /* DEBT(REG): Multiply the cosine by the radius in f1. */
    float height;
    float scale;
    float originX;
    float wave;
    float component;
    ScriptSub *center;
    u32 quarterTurn;

    ang = opfAngleBits(sub);
    VU0_FTOI0_INPLACE(ang);
    sineTable = eff_sin_t;
    ang &= 0xFFF;
    {
        float *sample = &sineTable[ang];
        radius = sub->params[1].xyz[0];
        scale = 0.0625f;
        __asm__("" :  : "r"(sample)); /* DEBT(ORDER): Materialize the scale before loading the sine. */
        wave = *sample;
    }
    __asm__("" : "+r"(origin)); /* DEBT(ORDER): Keep the origin live through the sine load. */
    center = origin;
    originX = center->pos[0];
    __asm__(""); /* DEBT(ORDER): Fetch the origin X before advancing the angle. */
    quarterTurn = ang + 0x400;
    component = wave * radius;
    ang = quarterTurn & 0xFFF;
    {
        u32 off = ang << 2;
        float *sample;
        __asm__(""); /* DEBT(ORDER): Compute the cosine offset before loading the height. */
        height = sub->params[1].xyz[1];
        __asm__(""); /* DEBT(ORDER): Load height before forming the cosine address. */
        sample = (float *)((u8 *)sineTable + off);
        origin = (ScriptSub *)pc;
        __asm__ volatile("" : "+r"(origin)); /* DEBT(ORDER): Set the return register before the first position store. */
        sub->pos[0] = component * scale + originX;
        wave = *sample;
        if (relativeHeight) {
            sub->pos[2] = wave * radius * scale + center->pos[2];
            sub->pos[1] = center->pos[1] + height * scale;
        } else {
            height *= scale;
            component = center->pos[2];
            radius = wave * radius;
            sub->pos[1] = height;
            sub->pos[2] = radius * scale + component;
        }
        return (u16 *)origin;
    }
}

u16 *func_002B0FE8(ScriptThread *th, u16 *pc)
{
    return opfOrbit(th, pc, 1);
}

u16 *func_002B10B0(ScriptThread *th, u16 *pc)
{
    return opfOrbit(th, pc, 0);
}

u16 *func_002B1170(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *s1;
    ScriptSub *s2;
    u32 ang;
    float *sin_tbl;
    float *p3;
    register u32 off __asm__("$3"); /* DEBT(REG): Reuse v1 for both sine table offsets. */
    register float f0 __asm__("$f0"); /* DEBT(REG): Accumulate the position and squared distance in f0. */
    float f1;
    float f2;
    register float f3 __asm__("$f3"); /* DEBT(REG): Retain the first Z coordinate in f3 until subtraction. */
    register float sc __asm__("$f4"); /* DEBT(REG): Keep the scale in f4 through the distance check. */
    register float r __asm__("$f5"); /* DEBT(REG): Preserve the radius in f5 for the final comparison. */
    u32 bits;
    register float d __asm__("$f20"); /* DEBT(REG): Transfer the VU distance to the saved f20 register. */

    s1 = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    s2 = opus_no_get(&th->pool, sub, sub->motion.id[1]);
    ang = opfAngleBits(sub);
    VU0_FTOI0(ang, ang);
    sin_tbl = eff_sin_t;
    ang &= 0xFFF;
    off = ang << 2;
    r = sub->params[1].xyz[0];
    __asm__(""); /* DEBT(ORDER): Load the radius before computing the sine address. */
    p3 = (float *)((u8 *)sin_tbl + off);
    sc = 0.0625f;
    f0 = *p3;
    ang += 0x400;
    f1 = s1->pos[0];
    ang &= 0xFFF;
    f0 *= r;
    off = ang << 2;
    p3 = (float *)((u8 *)sin_tbl + off);
    f2 = sub->params[1].xyz[1];
    f0 *= sc;
    f2 *= sc;
    f0 += f1;
    sub->pos[0] = f0;
    f0 = *p3;
    f1 = s1->pos[2];
    f0 *= r;
    f0 *= sc;
    f0 += f1;
    sub->pos[2] = f0;
    f1 = s1->pos[1];
    f1 += f2;
    sub->pos[1] = f1;
    f2 = s2->pos[2];
    f3 = s1->pos[2];
    __asm__(""); /* DEBT(ORDER): Read both Z coordinates before either X coordinate. */
    f0 = s2->pos[0];
    f1 = s1->pos[0];
    __asm__(""); /* DEBT(ORDER): Finish all loads before subtracting the coordinates. */
    f2 -= f3;
    f0 -= f1;
    f2 *= f2;
    f0 *= f0;
    f0 += f2;
    VU0_SQRT(bits, f0);
    __asm__ volatile("mtc1 %1, %0" : "=f"(d) : "r"(bits));
    f1 = sub->params[0].xyz[0];
    r *= sc;
    f1 *= sc;
    f0 = d + f1;
    if (r < f0) {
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

u16 *func_002B12D8(ScriptThread *th, u16 *pc)
{
    return opfCircle(th, pc, 0);
}

u16 *func_002B1390(ScriptThread *th, u16 *pc)
{
    return opfCircle(th, pc, 1);
}

u16 *opf_sph(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float *point = th->m40[0];
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    u_long128 q;
    u32 z;

    op_unit_m(th);
    func_002B5348(th, th, sub->params[0].xyz, origin->pos);
    func_002B5978(point, sub->params[1].xyz, 0.0625f);
    func_002B5880(point, th, point);
    q = *(u_long128 *)point;
    /* EE GCC cannot truncate a quadword to u64 in C. Store XY without touching W. */
    __asm__ volatile("sd %1, %2(%0)" : : "r"(sub), "r"(q), "i"(offsetof(ScriptSub, pos)) : "memory");
    __asm__ volatile("pextuw %0, $0, %1" : "=&r"(z) : "r"(q));
    __builtin_memcpy(&sub->pos[2], &z, sizeof(z));
    return pc;
}

static inline u_long128 opfLerp(float *factor, float *start, float *end)
{
    u_long128 q;
    u32 scaleBits = 0x3B800000; /* 1/256 */
    __asm__ volatile("lqc2 $vf20, 0(%0)" : : "r"(factor) : "memory");
    __asm__ volatile("lqc2 $vf22, 0(%0)" : : "r"(start) : "memory");
    __asm__ volatile("lqc2 $vf23, 0(%0)" : : "r"(end) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf31" : : "r"(scaleBits));
    __asm__ volatile("vsub.xyz $vf30, $vf23, $vf22");
    __asm__ volatile("vmulx.xyz $vf30, $vf30, $vf20x");
    __asm__ volatile("vmulx.xyz $vf30, $vf30, $vf31x");
    __asm__ volatile("vadd.xyz $vf30, $vf30, $vf22");
    __asm__ volatile("qmfc2.ni %0, $vf30" : "=r"(q));
    return q;
}

/* Store xyz only. The fourth lane belongs to the script. */
static inline void opfStorePosition(float *dst, u_long128 q)
{
    u32 z;
    __asm__ volatile("sd %1, 0(%0)" : : "r"(dst), "r"(q) : "memory");
    __asm__ volatile("pextuw %0, $0, %1" : "=r"(z) : "r"(q));
    __builtin_memcpy(&dst[2], &z, sizeof(z));
}

u16 *func_002B1500(ScriptThread *th, u16 *pc)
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
    q = opfLerp(factor, start, end);
    opfStorePosition(dst, q);
    return pc;
}

u16 *func_002B15B0(ScriptThread *th, u16 *pc)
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
    q = opfLerp(factor, th->result.values[0], end);
    opfStorePosition(dst, q);
    return pc;
}

extern char D_00575AC0[];
void func_00120108(char *fmt, ...);
void func_002EA328(int status) __attribute__((noreturn));

void opf_spl_gw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *base = opus_no_get(&th->pool, sub, sub->motion.spline.source);
    OpuSplBuf *sp = base->work.spline;

    if (sp == 0) {
        func_00120108(D_00575AC0);
        func_002EA328(1);
    }
    op_spline_xyz(th->result.values[0], *OPUS_FLOAT_AT(sub, sub->motion.spline.factorOffset) * (1.0f / 256.0f), sp->path.values, sp->table, sp->count);
    if (sp->local != 0) {
        func_002B5978(sub->pos, th->result.values[0], 16.0f);
    } else {
        func_002B5978(sub->pos, th->result.values[0], 1.0f);
    }
}
