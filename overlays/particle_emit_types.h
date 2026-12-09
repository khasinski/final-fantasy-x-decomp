#ifndef FFX_PARTICLE_EMIT_TYPES_H
#define FFX_PARTICLE_EMIT_TYPES_H

#include "vu0.h"

typedef struct {
    float offset[4], angles[4], spin[4], position[4], velocity[4], acceleration[4];
} Particle;

typedef struct {
    Particle particles[18];
    float velocity[4], acceleration[4], matrix[4][4];
    u8 pad720[0x40];
    float position[4];
    u8 pad770[0x30];
    int countdown, phase;
} Emitter;

typedef struct {
    u8 pad00[0x80], start[4], end[4];
    int flags;
    u8 pad8C[8];
    int mode;
    u8 opacity, step;
    u8 pad9A[6];
} ColorTrack;

typedef struct {
    u8 pad00[0xF0], color[4], padF4[4];
    int start;
    float scale;
    int end;
    u8 pad104[12];
    int timer;
    u8 pad114[12];
    int phase;
    s16 mode;
} Burst;

/* Add the xyz components in place while preserving w. */
#define EMITTER_ADD_VECTOR(a, b)                                                                           \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1,0(%0)\n\tlqc2 $vf2,0(%1)\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"         \
        :                                                                                          \
        : "r"(a), "r"(b)                                                                           \
        : "memory")

#endif
