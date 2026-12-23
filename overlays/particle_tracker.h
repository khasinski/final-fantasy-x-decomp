#ifndef FFX_PARTICLE_TRACKER_H
#define FFX_PARTICLE_TRACKER_H

#include "particle_node_init.h"
#include "p6_overlay.h"

/* Samples begin at +0x40 with three four-float vectors per entry. */
typedef struct ParticlePath {
    u8 pad00[0x18];
    float lastSample;
    u8 pad1C[0x1A];
    u8 lastIndex;               /* 0x36 newest entry of samples */
    u8 pad37[9];
    float samples[0][12];
} ParticlePath;

typedef struct ParticlePathTiming {
    u8 pad00[0x20];
    float samplePeriod;
} ParticlePathTiming;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float position[4];
    ParticleNode *particle;
    float sampleTime;
    s32 flags; /* bit 0: at or beyond the last sample */
    u8 pad3C[4];
} ParticleTracker;

typedef struct {
    ParticleTracker *node;
    ParticleNode *parent;
    ParticleNode *particle;
} ParticleTrackerInit;

/* An absent path leaves both the output vector and atEnd untouched.
 * Sampling a present path overwrites XYZ and preserves W. */
typedef struct {
    ParticleNode *particle;
    float *position;
    float sampleTime;
    int atEnd;
} ParticlePositionQuery;

#endif
