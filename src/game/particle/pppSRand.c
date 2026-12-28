/* tu_296 0x26fbf8-0x270220: low; unk_26FBF8 (config/tu_map.tsv) */
/* Random callbacks of particle objects with a separate random factor for each component (SRand), continued from
 * particle_26F218.c. They add a random part of the key values to a field of the object: SRandUp from zero up,
 * SRandDown from zero down, SRand between minus and plus the value. Here are the up and down kinds for three floats
 * and the plain and up kinds for four bytes. */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_key.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"

float pppSRandUpFV_ScaleDelta(float a, float b) {
    return a * b;
}

float pppSRandUpFV_Draw(u8 range) {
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

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandUpFV_Draw(k->range);
            v[1] = pppSRandUpFV_Draw(k->range);
            v[2] = pppSRandUpFV_Draw(k->range);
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
        dst[0] += pppSRandUpFV_ScaleDelta(k->delta[0], v[0]);
        dst[1] += pppSRandUpFV_ScaleDelta(k->delta[1], v[1]);
        dst[2] += pppSRandUpFV_ScaleDelta(k->delta[2], v[2]);
    }
}

float pppSRandDownFV_Scale(float a, float b) {
    return a * b;
}

float pppSRandDownFV_Draw(u8 range) {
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

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandDownFV_Draw(k->range);
            v[1] = pppSRandDownFV_Draw(k->range);
            v[2] = pppSRandDownFV_Draw(k->range);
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
        dst[0] += pppSRandDownFV_Scale(k->delta[0], v[0]);
        dst[1] += pppSRandDownFV_Scale(k->delta[1], v[1]);
        dst[2] += pppSRandDownFV_Scale(k->delta[2], v[2]);
    }
}

s8 pppSRandCV_ScaleMinusSelf(s8 a, float s) {
    return a * s - a;
}

float pppSRandCV_Draw(u8 range) {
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

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandCV_Draw(k->range);
            v[1] = pppSRandCV_Draw(k->range);
            v[2] = pppSRandCV_Draw(k->range);
            v[3] = pppSRandCV_Draw(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = g_KeLensDummy.bytes;
            }
            dst[0] += pppSRandCV_ScaleMinusSelf(k->delta[0], v[0]);
            dst[1] += pppSRandCV_ScaleMinusSelf(k->delta[1], v[1]);
            dst[2] += pppSRandCV_ScaleMinusSelf(k->delta[2], v[2]);
            dst[3] += pppSRandCV_ScaleMinusSelf(k->delta[3], v[3]);
        }
    }
}

s8 pppSRandUpCV_Scale(s8 a, float s) {
    return a * s;
}

float pppSRandUpCV_Draw(u8 range) {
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

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandUpCV_Draw(k->range);
            v[1] = pppSRandUpCV_Draw(k->range);
            v[2] = pppSRandUpCV_Draw(k->range);
            v[3] = pppSRandUpCV_Draw(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = g_KeLensDummy.bytes;
            }
            dst[0] += pppSRandUpCV_Scale(k->delta[0], v[0]);
            dst[1] += pppSRandUpCV_Scale(k->delta[1], v[1]);
            dst[2] += pppSRandUpCV_Scale(k->delta[2], v[2]);
            dst[3] += pppSRandUpCV_Scale(k->delta[3], v[3]);
        }
    }
}
