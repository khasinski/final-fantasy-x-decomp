#ifndef FFX_TEXTURED_MESH_GEOMETRY_H
#define FFX_TEXTURED_MESH_GEOMETRY_H

#include "ffx/mdc_model.h"

typedef struct {
    u16 vertex[3];
    u16 unused06, uv[3][2];
    u16 normal[3];
    u8 pad1A[2];
} Triangle;

typedef struct {
    u8 flag;
    s8 kind;
    s16 count;
    u32 color, tex0[2];
    u8 alpha[2], pad12[14];
} Group;

typedef struct {
    u32 unused, group_offset, vertex_offset, normal_offset;
    s16 faces, points;
} Submesh;

/* Standalone entry view used by the two 09478 single-part renderers. */
typedef struct {
    Submesh *submesh;
    float (*matrix)[4][4];
    u8 pad[8];
} Entry;

/* Packet offsets are relative to the submesh header, not the MDC entry. */
static __inline__ Submesh *meshPart(const MdcModelEntry *entry)
{
    return (Submesh *)entry->pkt;
}

static __inline__ Group *meshGroups(Submesh *part)
{
    return (Group *)((u8 *)part + part->group_offset);
}

typedef float MeshVector[4] __attribute__((aligned(16)));

static __inline__ MeshVector *meshVertices(Submesh *part)
{
    return (MeshVector *)((u8 *)part + part->vertex_offset);
}

static __inline__ MeshVector *meshNormals(Submesh *part)
{
    return (MeshVector *)((u8 *)part + part->normal_offset);
}

#endif
