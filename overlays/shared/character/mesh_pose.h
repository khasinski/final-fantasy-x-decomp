#ifndef FFX_MESH_POSE_H
#define FFX_MESH_POSE_H

#include "shared/battle/effect_types.h"

/* Each pose supplies the rotation and translation of the matrix at the same index. */
typedef struct {
    P8Vec rotation;
    P8Vec position;
} MeshPose;

#endif
