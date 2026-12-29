#ifndef FFX_SIMPLE_PARTICLE_H
#define FFX_SIMPLE_PARTICLE_H

#include "shape_particle.h"

/* Particle of simple_particle_pool_alloc (FlightParticle in 09224 is the same record). */
typedef struct {
    ShapeParticle shape;
    int active;
    u16 flags;                  /* bit 0: shape.zOffset is used */
    u8 pad52[0x0E];
} SimpleParticle;

#endif
