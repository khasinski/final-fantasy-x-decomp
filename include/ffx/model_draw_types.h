#ifndef FFX_MODEL_DRAW_TYPES_H
#define FFX_MODEL_DRAW_TYPES_H

#include "common.h"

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
    u16 drawId;
    u8 x0A;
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
    u32 x40;
    void *secondMatrix;
    u32 x48;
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
