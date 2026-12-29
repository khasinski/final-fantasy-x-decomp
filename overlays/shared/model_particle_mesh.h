#ifndef FFX_MODEL_PARTICLE_MESH_H
#define FFX_MODEL_PARTICLE_MESH_H

#include "shared/particle/model_particle_scene.h"

typedef struct MeshModel {
    u8 pad00[0x4];
    u32 polyOff;        /* 0x04 */
    u32 vertOff;        /* 0x08 */
    u8 pad0C[0x4];
    s16 totalPolys;     /* 0x10 */
} MeshModel;

typedef struct MeshModelEntry {
    u8 pad00[0x1C];
    MeshModel *model; /* 0x1C */
} MeshModelEntry;

#endif
