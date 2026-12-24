#ifndef FFX_MODEL_DRAW_TYPES_H
#define FFX_MODEL_DRAW_TYPES_H

#include "common.h"

/* The GS TEX0 base pointers start at bit 0 (TBP0) and bit 37 (CBP).
 * The renderer adds these offsets to the two words separately. */
typedef union ModelTextureOffsets {
    u32 packed;
    struct { u16 texture, palette; } base;
} ModelTextureOffsets;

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
    /* A null pair selects the model's own vertex and normal tables. */
    union {
        struct {
            struct T6_LtPt *points;
            void *normals;
        } tables;
        /* Encounter fragments supply expanded four-float rows. */
        struct {
            struct Vec4 *points;
            struct Vec4 *normals;
        } vectors;
        unsigned long packed;
    } geometry;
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
