/* tu_297 0x270220-0x270bb8: low; unk_270220 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_key.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"

s8 pppSRandDownCV_Scale(s8 a, float s) {
    return a * s;
}

float pppSRandDownCV_Draw(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    a = -a;
    if (range != 0) {
        b = particleKeyRandom();
        a = (a - b) * 0.5f;
    }
    return a;
}

void pppSRandDownCV(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandDownCV_Draw(k->range);
            v[1] = pppSRandDownCV_Draw(k->range);
            v[2] = pppSRandDownCV_Draw(k->range);
            v[3] = pppSRandDownCV_Draw(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = g_KeLensDummy.bytes;
            }
            dst[0] += pppSRandDownCV_Scale(k->delta[0], v[0]);
            dst[1] += pppSRandDownCV_Scale(k->delta[1], v[1]);
            dst[2] += pppSRandDownCV_Scale(k->delta[2], v[2]);
            dst[3] += pppSRandDownCV_Scale(k->delta[3], v[3]);
        }
    }
}

s8 pppSRandHCV_ScaleMinusSelf(s16 a, float s) {
    return a * s - a;
}

float pppSRandHCV_Draw(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    if (range != 0) {
        b = particleKeyRandom();
        a += b;
    } else {
        a += a;
    }
    return a;
}

void pppSRandHCV(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandHCV_Draw(k->range);
            v[1] = pppSRandHCV_Draw(k->range);
            v[2] = pppSRandHCV_Draw(k->range);
            v[3] = pppSRandHCV_Draw(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = g_KeLensDummy.halves;
            }
            dst[0] += pppSRandHCV_ScaleMinusSelf(k->delta[0], v[0]);
            dst[1] += pppSRandHCV_ScaleMinusSelf(k->delta[1], v[1]);
            dst[2] += pppSRandHCV_ScaleMinusSelf(k->delta[2], v[2]);
            dst[3] += pppSRandHCV_ScaleMinusSelf(k->delta[3], v[3]);
        }
    }
}

s8 pppSRandUpHCV_Scale(s16 a, float s) {
    return a * s;
}

float pppSRandUpHCV_Draw(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    if (range != 0) {
        b = particleKeyRandom();
        a = (a + b) * 0.5f;
    }
    return a;
}

void pppSRandUpHCV(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandUpHCV_Draw(k->range);
            v[1] = pppSRandUpHCV_Draw(k->range);
            v[2] = pppSRandUpHCV_Draw(k->range);
            v[3] = pppSRandUpHCV_Draw(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = g_KeLensDummy.halves;
            }
            dst[0] += pppSRandUpHCV_Scale(k->delta[0], v[0]);
            dst[1] += pppSRandUpHCV_Scale(k->delta[1], v[1]);
            dst[2] += pppSRandUpHCV_Scale(k->delta[2], v[2]);
            dst[3] += pppSRandUpHCV_Scale(k->delta[3], v[3]);
        }
    }
}

s8 pppSRandDownHCV_Scale(s16 a, float s) {
    return a * s;
}

float pppSRandDownHCV_Draw(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    a = -a;
    if (range != 0) {
        b = particleKeyRandom();
        a = (a - b) * 0.5f;
    }
    return a;
}

void pppSRandDownHCV(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandDownHCV_Draw(k->range);
            v[1] = pppSRandDownHCV_Draw(k->range);
            v[2] = pppSRandDownHCV_Draw(k->range);
            v[3] = pppSRandDownHCV_Draw(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = g_KeLensDummy.halves;
            }
            dst[0] += pppSRandDownHCV_Scale(k->delta[0], v[0]);
            dst[1] += pppSRandDownHCV_Scale(k->delta[1], v[1]);
            dst[2] += pppSRandDownHCV_Scale(k->delta[2], v[2]);
            dst[3] += pppSRandDownHCV_Scale(k->delta[3], v[3]);
        }
    }
}

typedef struct ConeForceKey {
    s32 frameTime;
    u8 pad4[0xC];
    ConeDirection direction;
    float radius, spread;
    float strength, rate, acceleration;
} ConeForceKey;

typedef struct ConeForceWork {
    ConeForce force;
    float rate, acceleration;
} ConeForceWork;

void pppEiWindFunCon(ScriptWork *base, T6_PrEnt *ctx)
{
    ConeForceWork *w = SLOT_WORK(ConeForceWork, base, ctx, 0);

    w->force.radius = 0.0f;
    w->force.spread = 0.0f;
    w->force.strength = w->rate = w->acceleration = w->force.radius;
}

void pppEiWindFun(ScriptWork *base, ConeForceKey *k, T6_PrEnt *ctx)
{
    ConeForceWork *w = SLOT_WORK(ConeForceWork, base, ctx, 0);

    if (g_pppUpdatePaused == 0) {
        w->rate += w->acceleration;
        w->force.strength += w->rate;
    }
    if (k->frameTime == base->frameTime) {
        float r2, r;
        int bits;

        w->force.direction = k->direction;
        w->force.radius = k->radius;
        w->force.spread = k->spread;
        r2 = w->force.radius * w->force.radius + w->force.spread * w->force.spread;
        __asm__ volatile("qmtc2.ni %0, $vf2" : : "r"(r2));
        __asm__ volatile("vsqrt Q, $vf2x");
        __asm__ volatile("vwaitq");
        __asm__ volatile("vaddq.x $vf2, $vf0, Q");
        __asm__ volatile("qmfc2.ni %0, $vf2" : "=r"(bits));
        __asm__ volatile("mtc1 %1, %0" : "=f"(r) : "r"(bits) : "memory");
        w->force.minDot = w->force.radius / r;
        if (g_pppUpdatePaused == 0) {
            w->force.strength += k->strength;
            w->rate += k->rate;
            w->acceleration += k->acceleration;
        }
    }
}

extern float sceVu0InnerProduct(void *, void *);

typedef struct ConeForceEvent {
    s32 frameTime;
    ScriptWorkRef cone;
    ScriptWorkRef origin;
    float divisor;
} ConeForceEvent;

void pppEiWfacc(ScriptWork *base, ConeForceEvent *param, T6_PrEnt *ctx)
{
    float vec[4] __attribute__((aligned(16)));
    float *p0 = SLOT_WORK(float, base, ctx, 0);
    ConeForce *cone;
    float *origin;
    float dist;
    float dot;

    if (param->cone.classIndex != SCRIPT_CLASS_NONE) {
        cone = scriptWorkRef(&param->cone);
    } else {
        cone = &g_KeLensDummy.cone;
    }
    if (param->origin.classIndex != SCRIPT_CLASS_NONE) {
        origin = scriptWorkRef(&param->origin);
    } else {
        origin = g_KeLensDummy.vector;
    }
    vec[0] = p0[0] - origin[0];
    vec[1] = p0[1] - origin[1];
    vec[2] = p0[2] - origin[2];
    __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                     "vadd.xyz $vf8, $vf0, $vf10\n"
                     "vmul.xyz $vf10, $vf10, $vf10\n"
                     "vmove.xyz $vf9, $vf10\n"
                     "vaddx.y  $vf9, $vf9, $vf9x\n"
                     "vaddy.z  $vf9, $vf9, $vf9y\n"
                     "vsqrt    Q, $vf9z\n"
                     "vwaitq\n"
                     "vaddq.x  $vf10, $vf0, Q\n"
                     "qmfc2.ni %0, $vf10\n"
                     "vdiv     Q, $vf0w, $vf10x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf8, Q\n"
                     "sqc2     $vf9, 0(%1)"
                     : "=&r"(dist)
                     : "r"(vec)
                     : "memory");
    if (dist < cone->radius) {
        dot = sceVu0InnerProduct(&cone->direction.vector, vec);
        if (dot > cone->minDot) {
            float t1 = (dot - cone->minDot) / (1.0f - cone->minDot);
            float t2 = (cone->radius - dist) / cone->radius;
            float *dst = SLOT_WORK(float, base, ctx, 1);
            float f = ((cone->strength * t1) * t2) / param->divisor;
            dst[0] += vec[0] * f;
            dst[1] += vec[1] * f;
            dst[2] += vec[2] * f;
        }
    }
}
