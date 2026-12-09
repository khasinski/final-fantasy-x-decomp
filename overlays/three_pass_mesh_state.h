#ifndef FFX_THREE_PASS_MESH_STATE_H
#define FFX_THREE_PASS_MESH_STATE_H

#include "common.h"

typedef float MeshPassVector[4] __attribute__((aligned(16)));

typedef struct {
    MeshPassVector axisRotation;
    MeshPassVector reflectionRotation;
    MeshPassVector angles20;
    MeshPassVector uv[20][96];
    MeshPassVector modelRotation;
    MeshPassVector modelPosition;
} ThreePassMeshState;

typedef struct {
    u8 pad00[0xA00];
    ThreePassMeshState mesh;
} MeshEffect09206;

typedef struct {
    u8 pad00[0x9A0];
    ThreePassMeshState mesh;
} MeshEffect09630;

#endif
