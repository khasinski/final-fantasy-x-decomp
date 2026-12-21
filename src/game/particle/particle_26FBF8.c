/* tu_296 0x26fbf8-0x270220: low; unk_26FBF8 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_key.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"

float func_0026FBF8(float a, float b) {
    return a * b;
}

float func_0026FC00(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    if (range != 0) {
        b = particleKeyRandom();
        a = (a + b) * 0.5f;
    }
    return a;
}

void pppSRandUpFV(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;

    if (D_006A3BC4 == 0) {
        if (base->frameTime == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_0026FC00(k->range);
            v[1] = func_0026FC00(k->range);
            v[2] = func_0026FC00(k->range);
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
        dst[0] += func_0026FBF8(k->delta[0], v[0]);
        dst[1] += func_0026FBF8(k->delta[1], v[1]);
        dst[2] += func_0026FBF8(k->delta[2], v[2]);
    }
}

float func_0026FD70(float a, float b) {
    return a * b;
}

float func_0026FD78(u8 range) {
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

void pppSRandDownFV(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;

    if (D_006A3BC4 == 0) {
        if (base->frameTime == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_0026FD78(k->range);
            v[1] = func_0026FD78(k->range);
            v[2] = func_0026FD78(k->range);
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
        dst[0] += func_0026FD70(k->delta[0], v[0]);
        dst[1] += func_0026FD70(k->delta[1], v[1]);
        dst[2] += func_0026FD70(k->delta[2], v[2]);
    }
}

s8 func_0026FEE8(s8 a, float s) {
    return a * s - a;
}

float func_0026FF18(u8 range) {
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


void pppSRandCV(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_0026FF18(k->range);
            v[1] = func_0026FF18(k->range);
            v[2] = func_0026FF18(k->range);
            v[3] = func_0026FF18(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.bytes;
            }
            dst[0] += func_0026FEE8(k->delta[0], v[0]);
            dst[1] += func_0026FEE8(k->delta[1], v[1]);
            dst[2] += func_0026FEE8(k->delta[2], v[2]);
            dst[3] += func_0026FEE8(k->delta[3], v[3]);
        }
    }
}

s8 func_00270080(s8 a, float s) {
    return a * s;
}

float func_002700A8(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    if (range != 0) {
        b = particleKeyRandom();
        a = (a + b) * 0.5f;
    }
    return a;
}

void pppSRandUpCV(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_002700A8(k->range);
            v[1] = func_002700A8(k->range);
            v[2] = func_002700A8(k->range);
            v[3] = func_002700A8(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.bytes;
            }
            dst[0] += func_00270080(k->delta[0], v[0]);
            dst[1] += func_00270080(k->delta[1], v[1]);
            dst[2] += func_00270080(k->delta[2], v[2]);
            dst[3] += func_00270080(k->delta[3], v[3]);
        }
    }
}
