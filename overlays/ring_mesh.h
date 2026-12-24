#ifndef FFX_RING_MESH_H
#define FFX_RING_MESH_H

#include "ffx/types.h"

typedef union {
    u64 tex0;
    s32 words[2];
} P2Texture;

typedef struct P2Prim {
    u32 rgba[4];       /* 0x00 */
    s16 vertex[4];        /* 0x10 */
    s16 uv[4][2];      /* 0x18 */
    s16 normal[4];       /* 0x28 */
} P2Prim;

typedef struct P2PrimHdr {
    u8 flags;
    s8 type;           /* 0x1 */
    u16 count;         /* 0x2 */
    u8 pad4[4];
    u64 tex;           /* 0x8 */
} P2PrimHdr;

typedef struct P2Mesh {
    int flags;         /* 0x00 */
    int primitiveOffset; /* 0x04 */
    int vertexOffset;       /* 0x08 */
    int normalOffset;       /* 0x0C */
    u16 primitiveCount; /* 0x10 */
    s16 vertexCount;    /* 0x12 */
    s16 normalCount;    /* 0x14 */
    u8 pad16[0xA];
    P2PrimHdr hdr;     /* 0x20 */
    P2Prim prim[32 * 32];
    P2PrimHdr end;
    Vec4 vertices[33 * 33];
    Vec4 normals[33 * 33];
} P2Mesh;

/* The last lane of a parameter vector is a float here and a packed word elsewhere
 * (opp_2AF1D0.c reads it as u32). */
typedef struct P2WaveParam {
    float xyz[3];
    union {
        float w;
        u32 word;
    } lane3;
} __attribute__((aligned(16))) P2WaveParam;

typedef struct P2Wave {
    u8 pad00[0x30];
    /* The ring uses X/Y for radius and radial step. Model lighting uses
     * W of each parameter vector, as in ScriptSub. */
    P2WaveParam params[2];
} P2Wave;

typedef struct P2Ring {
    u8 pad00[0x30];
    float a;           /* 0x30 */
    float da;          /* 0x34 */
    float dda;         /* 0x38 */
    float scale;       /* 0x3C */
    float r;           /* 0x40 */
    float dr;          /* 0x44 */
    float ddr;         /* 0x48 */
    float step;        /* 0x4C */
} P2Ring;

#endif
