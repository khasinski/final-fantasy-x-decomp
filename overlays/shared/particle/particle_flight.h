#ifndef FFX_PARTICLE_FLIGHT_H
#define FFX_PARTICLE_FLIGHT_H

#include "shared/particle/trail/animated_trail.h"
#include "shared/battle/effect_types.h"

typedef struct Flight Flight;
struct Flight {
    ShapePlayer animation;
    EffectVec pos;
    ShapeColor color;
    float scale;
    AnimatedTrail trail;    /* 0x30 */
    EffectVec target, vel;      /* 0x260 */
    void (*cbMove)(Flight *);
    void (*cbHit)(Flight *);
    float speed, trailScale;
    int delay, index;
    u16 flags;
};

#endif
