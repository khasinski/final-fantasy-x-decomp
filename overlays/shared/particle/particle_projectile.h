#ifndef FFX_PARTICLE_PROJECTILE_H
#define FFX_PARTICLE_PROJECTILE_H

#include "shared/particle/trail/animated_trail.h"
#include "shared/battle/effect_types.h"

typedef struct ParticleProjectile ParticleProjectile;
struct ParticleProjectile {
    P8PObj object;
    AnimatedTrail trail;    /* 0x130 */
    float target[4];        /* 0x360 */
    float velocity[4];
    P8PppMgr *manager;
    void (*onMove)(ParticleProjectile *);
    void (*onHit)(ParticleProjectile *);
    float speed, trailScale;
    int delay, index;
    u16 flags;
};

/* The coin callback also owns the object spawned at impact. */
typedef struct {
    ParticleProjectile flight;
    P8PObj impact;
    float spin[4];
    float impactScale;
} CoinEffect;

#endif
