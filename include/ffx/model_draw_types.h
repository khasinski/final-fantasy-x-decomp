#ifndef FFX_MODEL_DRAW_TYPES_H
#define FFX_MODEL_DRAW_TYPES_H

#include "common.h"
#include "ffx/omd_type.h"

/* OpMdDrawReq.flags */
enum {
    MODEL_REQ_PATH3 = 0x4,           /* send the packets directly over PATH3, without an ordering table */
    MODEL_REQ_MODEL_ZBUF = 0x8,      /* take ZBUF from g_OpMdGsEnvPacket, not from g_GsEnvInitPacket */
    MODEL_REQ_CULL_BACK = 0x10,      /* drop the triangles that show their back */
    MODEL_REQ_UNLIT = 0x20,          /* leave out the lighting of the normals */
    MODEL_REQ_POINT_LIGHTS = 0x40,   /* light every vertex with four point lights */
    MODEL_REQ_ORDERED = 0x80,        /* link every packet into the ordering table at its own depth */
    MODEL_REQ_FOG_SCALE = 0x100,     /* fog: the first of two curves for the colour scale */
    MODEL_REQ_FOG_VALUE = 0x200,     /* fog: the first of two curves for the fog value */
    MODEL_REQ_FOG = MODEL_REQ_FOG_SCALE | MODEL_REQ_FOG_VALUE,
    MODEL_REQ_FLOAT_VERTICES = 0x400, /* the vertices are floats, not s16; also a flag of the model */
    MODEL_REQ_CLIP = 0x2000          /* clip the primitives at the borders of the view */
};

/* The GS TEX0 base pointers start at bit 0 (TBP0) and bit 37 (CBP).
 * The renderer adds these offsets to the two words separately. */
typedef union ModelTextureOffsets {
    u32 packed;
    struct { u16 texture, palette; } base;
} ModelTextureOffsets;

/* Vertex and normal tables to draw instead of the model's own; a null pair selects those of the model.
 * The rows are T6_LtPt, or expanded Vec4 for encounter fragments. */
typedef struct __attribute__((aligned(8))) ModelGeometry {
    void *points;
    void *normals;
} ModelGeometry;

/* Selects the tables of the model: both pointers are 0. The original clears the pair with one 64-bit store, which is as wide as
 * the two pointers on the EE only. */
#define MODEL_GEOMETRY_CLEAR(geometry) \
    (EE_ONLY(*(unsigned long *)(geometry) = 0) HOST_ONLY(__builtin_memset((geometry), 0, sizeof(ModelGeometry))))

/* Model draw parameters shared by particle callbacks and the OP renderer. */
typedef struct OpMdDrawReq {
    s32 flags;
    u8 *workBuffer;
    u16 alphaBlend; /* the low bytes of both halves of the GS ALPHA register: mode, FIX. 0 = as the model says */
    u8 unused0A;
    u8 pad0B;
    ModelTextureOffsets textureOffsets;
    union {
        unsigned long packed;
        struct { s32 u, v; } offset; /* 16.16 texture coordinates */
    } uv;
    union {
        u32 packed;
        u8 channel[4];
    } color;
    u32 specular;
    void *matrix;
    struct Vec4 *lightColors;
    struct Vec4 *lightPositions;
    void *localMatrix;
    void *viewMatrix;
    u8 *packet;
    ModelGeometry geometry;
    u32 drawParams; /* ordering table index and depth bias of an Opus slot; the renderers do not read it */
    void *secondMatrix;
    u32 unused48;
    u8 baseLevel;
    u8 lightLevel;
    u8 pad4E[2];
    s16 left, right, top, bottom;
    u8 pad58[0x10];
} OpMdDrawReq;

/* The script and character renderers reserve a whole number of quadwords. */
typedef struct OpMdDrawBlock {
    OpMdDrawReq request;
    u8 pad68[8];
} OpMdDrawBlock;

#endif
