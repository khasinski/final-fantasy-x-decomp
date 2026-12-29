#ifndef FFX_MESH_DRAW_REQUEST_H
#define FFX_MESH_DRAW_REQUEST_H

#include "common.h"
#include "ffx/model_draw_types.h"

struct OmdH;
extern u8 *op1_md_draw(struct OmdH *, OpMdDrawReq *);

/* OpMdDrawReq as plain words; the texture offset (u, v) is one 64-bit word.
 * (Its members are no unions, which leaves the compiler free to reorder the stores.) */
typedef struct {
    s32 flags;
    void *workBuffer;
    u16 alphaBlend, pad0A;
    u32 textureOffsets;
    unsigned long uv;
    u32 color, specular;
    void *matrix, *lightColors, *lightPositions, *localMatrix;
    void *viewMatrix;
    u8 *packet;
    void *positions, *normals;
    u32 drawParams;
    void *secondMatrix;
    u32 unused48;
    u8 baseLevel, lightLevel;
    u8 pad4E[0x22];
} __attribute__((aligned(8))) MeshDrawRequest;

#endif
