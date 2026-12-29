#ifndef FFX_PARTICLE_EMIT_TYPES_H
#define FFX_PARTICLE_EMIT_TYPES_H

#include "vu0.h"
#include "shared/color/color_track.h"
#include "shared/draw/blur/zoom_blur.h"

typedef struct {
    float offset[4], angles[4], spin[4], position[4], velocity[4], acceleration[4];
} Particle;

typedef struct {
    Particle particles[18];
    float velocity[4], acceleration[4], matrix[4][4];
    u8 pad720[0x40];
    float position[4];
    float rotation[4];
    float orbitAngle;
    float params784[3];
    u8 pad790[0x10];
    int countdown, phase;
} Emitter;

/* Add the xyz components in place while preserving w. */
#define EMITTER_ADD_VECTOR(a, b)                                                                           \
    VU0_ADD_XYZ_INPLACE(a, b)

#endif
