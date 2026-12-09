#ifndef FFX_TEXTURED_MESH_GEOMETRY_H
#define FFX_TEXTURED_MESH_GEOMETRY_H

#include "common.h"

typedef struct {
    u16 vertex[3];
    u8 pad06[14];
    u16 normal[3];
    u8 pad1A[2];
} Triangle;

typedef struct {
    u8 flag;
    s8 kind;
    s16 count;
    u8 pad04[28];
} Group;

typedef struct {
    u32 unused, group_offset, vertex_offset, normal_offset;
    s16 faces, points;
} Submesh;

typedef struct {
    Submesh *submesh;
    float (*matrix)[4][4];
    u8 pad[8];
} Entry;

typedef struct {
    u32 unused;
    u16 count;
    u8 pad[10];
    Entry entries[0];
} Mesh;

#endif
