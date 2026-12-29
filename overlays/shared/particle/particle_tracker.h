#ifndef FFX_PARTICLE_TRACKER_H
#define FFX_PARTICLE_TRACKER_H

#include "shared/ego/particle/th.h"
#include "shared/ego/effect_scheduler.h"

/* Samples begin at +0x40 with three four-float vectors per entry. */
typedef struct ParticlePath {
    u8 pad00[0x18];
    float lastSample;
    u8 pad1C[0x1A];
    u8 lastIndex;               /* 0x36 newest entry of samples */
    u8 pad37[7];
    u16 flags;                  /* 0x3E KeThBP flags, tested by EgoThCst_get_flag_2000 */
    float samples[0][12];
} ParticlePath;

#if defined(__R5900__)
typedef char ParticlePathLayout[
    sizeof(ParticlePath) == 0x40 && offsetof(ParticlePath, lastIndex) == 0x36 &&
    offsetof(ParticlePath, flags) == 0x3E && offsetof(ParticlePath, samples) == 0x40 ? 1 : -1];
#endif

typedef struct ParticlePathTiming {
    u8 pad00[0x20];
    float stepLength;           /* 0x20 KeThCfg.stepLength */
} ParticlePathTiming;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float position[4];
    EgoThCst *particle;
    float distance;
    s32 flags; /* bit 0: at or beyond the last sample */
    u8 pad3C[4];
} ParticleTracker;

typedef struct {
    ParticleTracker *node;
    EgoThCst *parent;
    EgoThCst *particle;
} ParticleTrackerInit;

/* An absent path leaves both the output vector and atEnd untouched.
 * Sampling a present path overwrites XYZ and preserves W. */
typedef struct {
    EgoThCst *particle;
    float *position;
    float distance;
    int atEnd;
} ParticlePositionQuery;

#endif
