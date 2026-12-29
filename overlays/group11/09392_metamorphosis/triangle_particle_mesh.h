#ifndef FFX_TRIANGLE_PARTICLE_MESH_H
#define FFX_TRIANGLE_PARTICLE_MESH_H

#include "common.h"

typedef struct {
    float center[4], offset[4], angles[4], velocity[4], acceleration[4];
    float spin[4], damping[4];
    int pad70, lifetime, remaining, pad7C;
} Particle;
typedef struct {
    int pad, groups, vertices, padC;
    s16 count;
} Mesh;
typedef struct {
    u8 pad;
    s8 type;
    s16 count;
    u32 unused, tex0[2];
} Group;
typedef struct {
    u8 pad[12];
    u16 index[3];
    u16 unused, uv[3][2];
} Triangle;
typedef struct {
    s16 x, y, z;
} Vertex;

#endif
