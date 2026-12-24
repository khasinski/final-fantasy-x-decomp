/* tu_294 0x26dad8-0x26f218: low; unk_26DAD8 (config/tu_map.tsv) */
/* Particle callbacks that copy a vector from another object, create child objects or add random values. A child is
 * created at a set interval, at the position of the object or at a random point of a sphere around it, moving
 * outward. The random callbacks add a part of the key value to a field: Rand between minus and plus the value, RandUp
 * from zero up, RandDown from zero down. They exist for one float, byte, short or int and for three floats or ints. */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_light.h"
#include "ffx/particle_key.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_entry.h"

extern float eff_sin_t[];

typedef struct VectorSourceEvent {
    s32 frameTime;
    ScriptWorkRef source;
} VectorSourceEvent;

void pppCopyVecFromRef(ScriptWork *base, VectorSourceEvent *k, T6_PrEnt *ctx)
{
    U4VecSrc *w;

    if (g_pppUpdatePaused == 0) {
        w = SLOT_WORK(U4VecSrc, base, ctx, 0);
        if (k->frameTime == base->frameTime) {
            if (k->source.classIndex != SCRIPT_CLASS_NONE) {
                w->src = scriptWorkRef(&k->source);
            } else {
                w->src = g_KeLensDummy.vector;
            }
        }
        w->v[0] = w->src[0];
        w->v[1] = w->src[1];
        w->v[2] = w->src[2];
    }
}

typedef struct ParticleSpawnTimer {
    u8 pad0;
    u8 remaining;
} ParticleSpawnTimer;

void pppSpawnChildAtOriginCon(ScriptWork *base, T6_PrEnt *ctx)
{
    SLOT_WORK(ParticleSpawnTimer, base, ctx, 1)->remaining = 0;
}

typedef struct ParticleCopyPositionKey {
    s32 frameTime;
    ScriptWorkRef destination;
    u8 interval;
} ParticleCopyPositionKey;

void pppSpawnChildAtOrigin(ScriptWork *base, ParticleCopyPositionKey *k, T6_PrEnt *ctx)
{
    R6Vec3 *origin = SLOT_WORK(R6Vec3, base, ctx, 0);
    ParticleSpawnTimer *timer = SLOT_WORK(ParticleSpawnTimer, base, ctx, 1);
    T6_PrCls *spawnClass;
    ScriptWork *child;
    R6Vec3 *dst;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (timer->remaining == 0) {
        if (k->destination.classIndex == SCRIPT_CLASS_NONE) {
            return;
        }
        spawnClass = SCRIPT_WORK_CLASS(&k->destination);
        if (spawnClass == 0) {
            child = 0;
        } else {
            child = pppCreatePObject(ppvMng, spawnClass);
            if (child == 0) {
                return;
            }
            child->user = base;
        }
        dst = SCRIPT_WORK_FIELD(child, &k->destination);
        dst->x = origin->x;
        dst->y = origin->y;
        dst->z = origin->z;
        timer->remaining = k->interval;
    }
    timer->remaining--;
}

void pppSpawnChildRadialCon(ScriptWork *base, T6_PrEnt *ctx)
{
    SLOT_WORK(ParticleSpawnTimer, base, ctx, 1)->remaining = 0;
}

typedef struct ParticleRadialSpawnKey {
    s32 frameTime;
    float radius;
    float speed;
    ScriptWorkRef destination;
    ScriptWorkRef velocity; /* Written on the position child using just the offset. */
    u8 interval;
} ParticleRadialSpawnKey;

#define DC88_SIN(a) (*(float *)((u8 *)eff_sin_t + (((u32)(a) >> 2) & 0x3FFC)))
#define DC88_COS(a) (*(float *)((u8 *)eff_sin_t + (((u32)((a) + 0x4000) >> 2) & 0x3FFC)))

void pppSpawnChildRadial(ScriptWork *base, ParticleRadialSpawnKey *k, T6_PrEnt *ctx)
{
    ParticleSpawnTimer *timer = SLOT_WORK(ParticleSpawnTimer, base, ctx, 1);
    R6Vec3 *origin;
    T6_PrCls *spawnClass;
    ScriptWork *child;
    R6Vec3 *pos;
    R6Vec3 *vel;
    float ra, rc;
    float y, h, x, z;
    int ang;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (timer->remaining == 0) {
        origin = SLOT_WORK(R6Vec3, base, ctx, 0);
        if (k->destination.classIndex == SCRIPT_CLASS_NONE) {
            return;
        }
        spawnClass = SCRIPT_WORK_CLASS(&k->destination);
        if (spawnClass == 0) {
            child = 0;
        } else {
            child = pppCreatePObject(ppvMng, spawnClass);
            if (child == 0) {
                return;
            }
            child->user = base;
        }
        VU0_RAND_UNIT(ra);
        ang = ra * 32768.0f - 16384.0f;
        y = DC88_SIN(ang) * k->radius;
        h = DC88_COS(ang) * k->radius;
        VU0_RAND_UNIT(ra); /* the same variable takes both random numbers */
        rc = ra * 32768.0f;
        ang = rc + rc;
        pos = SCRIPT_WORK_FIELD(child, &k->destination);
        vel = SCRIPT_WORK_FIELD(child, &k->velocity);
        x = DC88_SIN(ang) * h;
        z = h * DC88_COS(ang);
        pos->x = origin->x + x;
        pos->y = origin->y + y;
        pos->z = origin->z + z;
        vel->x = x * k->speed;
        vel->y = y * k->speed;
        vel->z = z * k->speed;
        timer->remaining = k->interval;
    }
    timer->remaining--;
}


typedef struct FxKey1F { s32 frameTime; s32 dst; float delta; u8 range; } FxKey1F;
typedef struct FxKey1B { s32 frameTime; s32 dst; u8 delta; u8 range; } FxKey1B;
typedef struct FxKey1H { s32 frameTime; s32 dst; u16 delta; u8 range; } FxKey1H;
typedef struct FxKey1W { s32 frameTime; s32 dst; u32 delta; u8 range; } FxKey1W;
typedef struct FxKey3I { s32 frameTime; s32 dst; u8 pad8[8]; int delta[3]; u8 pad1C[4]; u8 range; } FxKey3I;

void pppRandFloat(ScriptWork *base, FxKey1F *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a += b;
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.vector;
        }
        *dst += k->delta * *v - k->delta;
    }
}

void pppRandUpFloat(ScriptWork *base, FxKey1F *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a + b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.vector;
        }
        *dst += k->delta * *v;
    }
}

void pppRandDownFloat(ScriptWork *base, FxKey1F *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a - b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.vector;
        }
        *dst += k->delta * *v;
    }
}

void pppRandChar(ScriptWork *base, FxKey1B *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a += b;
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.bytes;
        }
        *dst += (u8)(int)(k->delta * *v - k->delta);
    }
}

void pppRandUpChar(ScriptWork *base, FxKey1B *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a + b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.bytes;
        }
        *dst += (u8)(int)(k->delta * *v);
    }
}

void pppRandDownChar(ScriptWork *base, FxKey1B *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a - b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.bytes;
        }
        *dst += (u8)(int)(k->delta * *v);
    }
}

void pppRandShort(ScriptWork *base, FxKey1H *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a += b;
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.halves;
        }
        *dst += (u16)(int)(k->delta * *v - k->delta);
    }
}

void pppRandUpShort(ScriptWork *base, FxKey1H *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a + b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.halves;
        }
        *dst += (u16)(int)(k->delta * *v);
    }
}

void pppRandDownShort(ScriptWork *base, FxKey1H *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a - b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.halves;
        }
        *dst += (u16)(int)(k->delta * *v);
    }
}

void pppRandInt(ScriptWork *base, FxKey1W *k, T6_PrEnt *ctx)
{
    float *v;
    u32 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a += b;
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.words;
        }
        *dst += (int)(k->delta * *v - k->delta);
    }
}

void pppRandUpInt(ScriptWork *base, FxKey1W *k, T6_PrEnt *ctx)
{
    float *v;
    u32 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a + b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.words;
        }
        *dst += (int)(k->delta * *v);
    }
}

void pppRandDownInt(ScriptWork *base, FxKey1W *k, T6_PrEnt *ctx)
{
    float *v;
    u32 *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a - b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.words;
        }
        *dst += (int)(k->delta * *v);
    }
}

float pppRandFV_ScaleDelta(float a, float b) {
    return a * b - a;
}

void pppRandFV(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a += b;
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.vector;
        }
        dst[0] += pppRandFV_ScaleDelta(k->delta[0], *v);
        dst[1] += pppRandFV_ScaleDelta(k->delta[1], *v);
        dst[2] += pppRandFV_ScaleDelta(k->delta[2], *v);
    }
}

float pppRandUpFV_ScaleDelta(float a, float b) {
    return a * b;
}

void pppRandUpFV(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a + b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.vector;
        }
        dst[0] += pppRandUpFV_ScaleDelta(k->delta[0], *v);
        dst[1] += pppRandUpFV_ScaleDelta(k->delta[1], *v);
        dst[2] += pppRandUpFV_ScaleDelta(k->delta[2], *v);
    }
}

float pppRandDownFV_ScaleDelta(float a, float b) {
    return a * b;
}

void pppRandDownFV(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;
    float a, b;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                b = particleKeyRandom();
                a = (a - b) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.vector;
        }
        dst[0] += pppRandDownFV_ScaleDelta(k->delta[0], *v);
        dst[1] += pppRandDownFV_ScaleDelta(k->delta[1], *v);
        dst[2] += pppRandDownFV_ScaleDelta(k->delta[2], *v);
    }
}

int pppRandIV_ScaleDelta(int a, float s) {
    return a * s - a;
}

void pppRandIV(ScriptWork *base, FxKey3I *k, T6_PrEnt *ctx)
{
    float *v;
    int *dst;
    float a, b;

    if (g_pppUpdatePaused == 0 && k->frameTime == base->frameTime) {
        a = particleKeyRandom();
        if (k->range != 0) {
            b = particleKeyRandom();
            a += b;
        } else {
            a += a;
        }
        v = SLOT_WORK(float, base, ctx, 0);
        *v = a;
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.signedVector;
        }
        dst[0] += pppRandIV_ScaleDelta(k->delta[0], *v);
        dst[1] += pppRandIV_ScaleDelta(k->delta[1], *v);
        dst[2] += pppRandIV_ScaleDelta(k->delta[2], *v);
    }
}

int pppRandUpIV_ScaleDelta(int a, float s) {
    return a * s;
}

void pppRandUpIV(ScriptWork *base, FxKey3I *k, T6_PrEnt *ctx)
{
    float *v;
    int *dst;
    float a, b;

    if (g_pppUpdatePaused == 0 && k->frameTime == base->frameTime) {
        a = particleKeyRandom();
        if (k->range != 0) {
            b = particleKeyRandom();
            a = (a + b) * 0.5f;
        }
        v = SLOT_WORK(float, base, ctx, 0);
        *v = a;
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.signedVector;
        }
        dst[0] += pppRandUpIV_ScaleDelta(k->delta[0], *v);
        dst[1] += pppRandUpIV_ScaleDelta(k->delta[1], *v);
        dst[2] += pppRandUpIV_ScaleDelta(k->delta[2], *v);
    }
}

int pppRandDownIV_ScaleDelta(int a, float s) {
    return a * s;
}

void pppRandDownIV(ScriptWork *base, FxKey3I *k, T6_PrEnt *ctx)
{
    float *v;
    int *dst;
    float a, b;

    if (g_pppUpdatePaused == 0 && k->frameTime == base->frameTime) {
        a = particleKeyRandom();
        a = -a;
        if (k->range != 0) {
            b = particleKeyRandom();
            a = (a - b) * 0.5f;
        }
        v = SLOT_WORK(float, base, ctx, 0);
        *v = a;
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = g_KeLensDummy.signedVector;
        }
        dst[0] += pppRandDownIV_ScaleDelta(k->delta[0], *v);
        dst[1] += pppRandDownIV_ScaleDelta(k->delta[1], *v);
        dst[2] += pppRandDownIV_ScaleDelta(k->delta[2], *v);
    }
}
