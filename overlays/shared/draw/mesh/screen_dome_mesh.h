#ifndef FFX_P3_DOME_H
#define FFX_P3_DOME_H

#include "common.h"

/* Generated grid mesh (opus_screen_dome_draw): 32x16 textured quads over 33x17 vertices. */
typedef struct P3MeshPrim {
    u8 flags;
    s8 type;            /* 6 = quad list, -1 = end */
    u16 n;
    u8 pad4[4];
    unsigned long tex0; /* GS TEX0 for the textured quads */
} P3MeshPrim;

typedef struct P3MeshQuad {
    u32 col[4];         /* 0x00 */
    s16 vi[4];              /* 0x10 */
    s16 uv[4][2];           /* 0x18 */
} P3MeshQuad;

typedef struct P3Mesh {
    int flags;              /* 0x00 */
    int ofs_prim;           /* 0x04 */
    int ofs_vtx;            /* 0x08 */
    int ofs_normals;        /* 0x0C */
    u16 nquad;              /* 0x10 */
    s16 vertexCount;        /* 0x12 */
    s16 normalCount;        /* 0x14 */
    u16 alphaBlend;             /* 0x16 */
    u8 pad18[8];
    P3MeshPrim prim;        /* 0x20 */
    P3MeshQuad quad[16 * 32];   /* 0x30 */
    P3MeshPrim end;             /* 0x5030 type -1 ends the primitive list */
    /* opus_screen_dome_draw fills 17 * 33 XYZ triples and sets request.workBuffer
       to vtx + 0x4000, reserving 0x4000 s16 elements (0x8000 bytes) here. */
    s16 vtx[0x4000];            /* 0x5040 */
} P3Mesh;

#if defined(__R5900__)
typedef char P3MeshLayout[
    sizeof(P3MeshPrim) == 0x10 && sizeof(P3MeshQuad) == 0x28 &&
    offsetof(P3Mesh, prim) == 0x20 && offsetof(P3Mesh, quad) == 0x30 &&
    offsetof(P3Mesh, end) == 0x5030 && offsetof(P3Mesh, vtx) == 0x5040 &&
    sizeof(P3Mesh) == 0xD040 ? 1 : -1];
#endif

#endif
