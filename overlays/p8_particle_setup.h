#ifndef FFX_P8_PARTICLE_SETUP_H
#define FFX_P8_PARTICLE_SETUP_H

#include "p8_types.h"

/* Resource type 8 contains the particle configuration. */
struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *base, int type, int index);

static inline P8PppCfg *P8ParticleConfig(void *base, int index)
{
    return op_oef2_a_get(base, 8, index);
}

#endif
