#ifndef FFX_PARTICLE_POSE_H
#define FFX_PARTICLE_POSE_H

#include "common.h"

/* The pose of a P8PObj as plain float arrays. Stores into the unions of P8PObj keep the stores around them in order;
 * retail moves them. */
typedef struct {
    u8 pad00[0xC0];
    float rotation[4], translation[4], offset[4];
    u8 padF0[0x40];
} ParticlePoseView;

#endif
