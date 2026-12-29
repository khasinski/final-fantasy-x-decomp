#ifndef FFX_P3_MESH_GEOMETRY_H
#define FFX_P3_MESH_GEOMETRY_H

#include "common.h"

typedef struct {
    u8 flags;
    s8 type;
    s16 count;
    u32 color, tex0lo, tex0hi;
    u8 pad[16];
} P3MeshGroup;
typedef struct {
    u16 vertex[3], spare;
    u32 uv[3];
    u16 normal[3], unused;
} P3MeshFace;

#endif
