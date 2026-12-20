/* tu_295 0x26f218-0x26fbf8: low; unk_26F218 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_light.h"
#include "ffx/particle_key.h"
#include "ffx/particle_prog_ext.h"

s8 func_0026F218(s8 a, float s) {
    return a * s - a;
}

void func_0026F248(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    u8 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            float a = particleKeyRandom();
            if (k->range != 0) {
                a += particleKeyRandom();
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.bytes;
            }
            dst[0] += func_0026F218(k->delta[0], *v);
            dst[1] += func_0026F218(k->delta[1], *v);
            dst[2] += func_0026F218(k->delta[2], *v);
            dst[3] += func_0026F218(k->delta[3], *v);
        }
    }
}

s8 func_0026F380(s8 a, float s) {
    return a * s;
}

void func_0026F3A8(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    u8 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            float a = particleKeyRandom();
            if (k->range != 0) {
                a = (a + particleKeyRandom()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.bytes;
            }
            dst[0] += func_0026F380(k->delta[0], *v);
            dst[1] += func_0026F380(k->delta[1], *v);
            dst[2] += func_0026F380(k->delta[2], *v);
            dst[3] += func_0026F380(k->delta[3], *v);
        }
    }
}

s8 func_0026F4E8(s8 a, float s) {
    return a * s;
}

void func_0026F510(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    u8 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            float a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                a = (a - particleKeyRandom()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.bytes;
            }
            dst[0] += func_0026F4E8(k->delta[0], *v);
            dst[1] += func_0026F4E8(k->delta[1], *v);
            dst[2] += func_0026F4E8(k->delta[2], *v);
            dst[3] += func_0026F4E8(k->delta[3], *v);
        }
    }
}

s16 func_0026F650(s16 a, float s) {
    return a * s - a;
}

void func_0026F680(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    u16 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            float a = particleKeyRandom();
            if (k->range != 0) {
                a += particleKeyRandom();
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.halves;
            }
            dst[0] += func_0026F650(k->delta[0], *v);
            dst[1] += func_0026F650(k->delta[1], *v);
            dst[2] += func_0026F650(k->delta[2], *v);
            dst[3] += func_0026F650(k->delta[3], *v);
        }
    }
}

s16 func_0026F7B8(s16 a, float s) {
    return a * s;
}

void func_0026F7E0(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    u16 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            float a = particleKeyRandom();
            if (k->range != 0) {
                a = (a + particleKeyRandom()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.halves;
            }
            dst[0] += func_0026F7B8(k->delta[0], *v);
            dst[1] += func_0026F7B8(k->delta[1], *v);
            dst[2] += func_0026F7B8(k->delta[2], *v);
            dst[3] += func_0026F7B8(k->delta[3], *v);
        }
    }
}

s16 func_0026F920(s16 a, float s) {
    return a * s;
}

void func_0026F948(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    u16 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            float a = particleKeyRandom();
            a = -a;
            if (k->range != 0) {
                a = (a - particleKeyRandom()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.halves;
            }
            dst[0] += func_0026F920(k->delta[0], *v);
            dst[1] += func_0026F920(k->delta[1], *v);
            dst[2] += func_0026F920(k->delta[2], *v);
            dst[3] += func_0026F920(k->delta[3], *v);
        }
    }
}

float func_0026FA88(float a, float b) {
    return a * b - a;
}

float func_0026FA98(u8 range) {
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


void func_0026FAF0(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;

    if (D_006A3BC4 == 0) {
        if (base->frameTime == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_0026FA98(k->range);
            v[1] = func_0026FA98(k->range);
            v[2] = func_0026FA98(k->range);
        } else if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = particleKeyTarget(base, k->dst);
        } else {
            dst = D_006EA450.vector;
        }
        dst[0] += func_0026FA88(k->delta[0], v[0]);
        dst[1] += func_0026FA88(k->delta[1], v[1]);
        dst[2] += func_0026FA88(k->delta[2], v[2]);
    }
}
