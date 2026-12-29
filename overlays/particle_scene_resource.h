#ifndef FFX_PARTICLE_SCENE_410_H
#define FFX_PARTICLE_SCENE_410_H

#include "common.h"

/* The 09222 and 09464 initializers reload the OEF2 archive from the
 * overlay base between particle, animation and sound setup calls. */
typedef struct {
    u8 pad00[0x410];
    struct Oef2Hdr *resource;
} ParticleScene410;

#endif
