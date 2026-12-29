#ifndef FFX_P8_PARTICLE_SETUP_H
#define FFX_P8_PARTICLE_SETUP_H

#include "shared/battle/effect_types.h"
#include "ffx/oef2.h"

/* Resource type 8 contains the particle configuration. */
struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *base, int type, int index);

static inline P8PppCfg *P8ParticleConfig(void *base, int index)
{
    return op_oef2_a_get(base, OEF2_TABLE_PARTICLES, index);
}

#endif
