#ifndef FFX_DUAL_TEXTURE_MESH_H
#define FFX_DUAL_TEXTURE_MESH_H

#include "common.h"

typedef struct DualTextureMesh DualTextureMesh;
typedef union {
    u_long128 quad;
    s32 rgba[4];
} MeshColor;

void func_01B00D40(void *context, DualTextureMesh *mesh, float model[][4],
                   float texture[][4], float texture2[][4], unsigned long tex0,
                   unsigned long tex1, const MeshColor *color0, const MeshColor *color1,
                   float u0, float v0, float u1, float v1);

#endif
