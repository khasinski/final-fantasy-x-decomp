#ifndef FFX_PARTICLE_SCROLL_H
#define FFX_PARTICLE_SCROLL_H

#include "ffx/particle_light.h"

/* In this variant the 0x100 switch precedes the matrix switch.
 * A low byte of 0xff selects the blend mode of the model. */
typedef struct ParticleScrollKey {
    ParticleModelUv motion;
    union {
        u16 value;
        u8 low;
    } alphaBlend;
    u8 flags;
    u8 enable200;
    u8 enable100;
    u8 useMatrix;
    u8 useExtraWork;
    u8 pad27;
} ParticleScrollKey;

typedef struct ParticleScrollWork {
    const ParticleScrollKey *src;
    ParticleUvMotion uv;
} ParticleScrollWork;

extern double fmod(double, double);

/* Loop resets retain the current texture coordinates. */
#define PARTICLE_STOP_SCROLL(w) \
    ((w)->uv.vu = (w)->uv.au = (w)->uv.vv = (w)->uv.av = 0.0f)

/* Set the starting coordinates once. Later keys change only the rates. */
#define PARTICLE_START_SCROLL(w, key) { \
    (w)->uv.u = (key)->motion.delta.u; \
    (w)->src = (key); \
    (w)->uv.v = (key)->motion.delta.v; \
    PARTICLE_STOP_SCROLL(w); \
}

#define ADVANCE_PARTICLE_UV(work, key, base) { \
    if ((key)->triggerTime == (base)->frameTime) { \
        (work)->uv.vu += (key)->delta.vu; \
        (work)->uv.au += (key)->delta.au; \
        (work)->uv.vv += (key)->delta.vv; \
        (work)->uv.av += (key)->delta.av; \
    } \
    (work)->uv.vu += (work)->uv.au; \
    (work)->uv.u += (work)->uv.vu; \
    (work)->uv.vv += (work)->uv.av; \
    (work)->uv.v += (work)->uv.vv; \
    (work)->uv.u = (float)fmod((double)(work)->uv.u, 32768.0); \
    (work)->uv.v = (float)fmod((double)(work)->uv.v, 32768.0); \
}

#endif
