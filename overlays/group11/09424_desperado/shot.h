#ifndef OVL_09424_DESPERADO_H
#define OVL_09424_DESPERADO_H

#include "shared/particle/particle_projectile.h"

/* One of the five shots: the bullet and what it shows where it lands. */
typedef struct {
    ParticleProjectile bullet;
    P8PObj impact;              /* 0x3A0 */
    int delay;                  /* 0x4D0 frames until the shot */
} DesperadoShot;

/* A target is hit as soon as the gun points at it. */
typedef struct {
    int scanDelay;              /* frames until the test begins */
    int damageDelay;            /* frames from the hit to the damage */
    int hit;
} DesperadoTarget;

#endif
