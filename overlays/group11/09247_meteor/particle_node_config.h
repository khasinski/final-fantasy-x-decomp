#ifndef FFX_PARTICLE_NODE_CONFIG_H
#define FFX_PARTICLE_NODE_CONFIG_H

#include "ffx/types.h"

/* The part index selects both its script and its initial scale vector. */
typedef struct {
    HeapCfg config;
    float vecs[16][4];
} ParticleNodeConfig;

#endif
