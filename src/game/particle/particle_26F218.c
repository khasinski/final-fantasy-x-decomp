/* tu_295 0x26f218-0x26fbf8: low; unk_26F218 (config/tu_map.tsv) */
/* Random callbacks of particle objects, for vectors of four bytes (CV), four shorts (HCV) and, at the end of the
 * file, three floats. At the time of the key they add a random part of the key values to a field of the object, the
 * float kind also in the first frame of the object. Rand goes from minus to plus the value, RandUp from zero up,
 * RandDown from zero down. Rand uses one factor for the whole vector, SRand one for each component. */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_light.h"
#include "ffx/particle_key.h"
#include "ffx/particle_prog_ext.h"

s8 pppRandCV_ScaleDelta(s8 a, float s) {
    return a * s - a;
}

void pppRandCV(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    u8 *dst;
    float *v;

    if (g_pppUpdatePaused == 0) {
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
                dst = g_KeLensDummy.bytes;
            }
            dst[0] += pppRandCV_ScaleDelta(k->delta[0], *v);
            dst[1] += pppRandCV_ScaleDelta(k->delta[1], *v);
            dst[2] += pppRandCV_ScaleDelta(k->delta[2], *v);
            dst[3] += pppRandCV_ScaleDelta(k->delta[3], *v);
        }
    }
}

s8 pppRandUpCV_ScaleDelta(s8 a, float s) {
    return a * s;
}

void pppRandUpCV(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    u8 *dst;
    float *v;

    if (g_pppUpdatePaused == 0) {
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
                dst = g_KeLensDummy.bytes;
            }
            dst[0] += pppRandUpCV_ScaleDelta(k->delta[0], *v);
            dst[1] += pppRandUpCV_ScaleDelta(k->delta[1], *v);
            dst[2] += pppRandUpCV_ScaleDelta(k->delta[2], *v);
            dst[3] += pppRandUpCV_ScaleDelta(k->delta[3], *v);
        }
    }
}

s8 pppRandDownCV_ScaleDelta(s8 a, float s) {
    return a * s;
}

void pppRandDownCV(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    u8 *dst;
    float *v;

    if (g_pppUpdatePaused == 0) {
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
                dst = g_KeLensDummy.bytes;
            }
            dst[0] += pppRandDownCV_ScaleDelta(k->delta[0], *v);
            dst[1] += pppRandDownCV_ScaleDelta(k->delta[1], *v);
            dst[2] += pppRandDownCV_ScaleDelta(k->delta[2], *v);
            dst[3] += pppRandDownCV_ScaleDelta(k->delta[3], *v);
        }
    }
}

s16 pppRandHCV_ScaleDelta(s16 a, float s) {
    return a * s - a;
}

void pppRandHCV(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    u16 *dst;
    float *v;

    if (g_pppUpdatePaused == 0) {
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
                dst = g_KeLensDummy.halves;
            }
            dst[0] += pppRandHCV_ScaleDelta(k->delta[0], *v);
            dst[1] += pppRandHCV_ScaleDelta(k->delta[1], *v);
            dst[2] += pppRandHCV_ScaleDelta(k->delta[2], *v);
            dst[3] += pppRandHCV_ScaleDelta(k->delta[3], *v);
        }
    }
}

s16 pppRandUpHCV_ScaleDelta(s16 a, float s) {
    return a * s;
}

void pppRandUpHCV(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    u16 *dst;
    float *v;

    if (g_pppUpdatePaused == 0) {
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
                dst = g_KeLensDummy.halves;
            }
            dst[0] += pppRandUpHCV_ScaleDelta(k->delta[0], *v);
            dst[1] += pppRandUpHCV_ScaleDelta(k->delta[1], *v);
            dst[2] += pppRandUpHCV_ScaleDelta(k->delta[2], *v);
            dst[3] += pppRandUpHCV_ScaleDelta(k->delta[3], *v);
        }
    }
}

s16 pppRandDownHCV_ScaleDelta(s16 a, float s) {
    return a * s;
}

void pppRandDownHCV(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    u16 *dst;
    float *v;

    if (g_pppUpdatePaused == 0) {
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
                dst = g_KeLensDummy.halves;
            }
            dst[0] += pppRandDownHCV_ScaleDelta(k->delta[0], *v);
            dst[1] += pppRandDownHCV_ScaleDelta(k->delta[1], *v);
            dst[2] += pppRandDownHCV_ScaleDelta(k->delta[2], *v);
            dst[3] += pppRandDownHCV_ScaleDelta(k->delta[3], *v);
        }
    }
}

float pppSRandFV_ScaleDelta(float a, float b) {
    return a * b - a;
}

float pppSRandFV_Draw(u8 range) {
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


void pppSRandFV(ScriptWork *base, ParticleKeyFloat *k, T6_PrEnt *ctx)
{
    float *v;
    float *dst;

    if (g_pppUpdatePaused == 0) {
        if (base->frameTime == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = pppSRandFV_Draw(k->range);
            v[1] = pppSRandFV_Draw(k->range);
            v[2] = pppSRandFV_Draw(k->range);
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
        dst[0] += pppSRandFV_ScaleDelta(k->delta[0], v[0]);
        dst[1] += pppSRandFV_ScaleDelta(k->delta[1], v[1]);
        dst[2] += pppSRandFV_ScaleDelta(k->delta[2], v[2]);
    }
}
