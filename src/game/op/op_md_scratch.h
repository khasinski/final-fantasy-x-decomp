#ifndef FFX_OP_MD_SCRATCH_H
#define FFX_OP_MD_SCRATCH_H

#include "ffx/types.h"
#include "ffx/model_draw_types.h"
#include "ffx/types_task.h"

/* The asm of op_md_vu0.h and op_light_vu0.h addresses the scratchpad block below by offset. Elsewhere it is used by
 * member: with wider pointers the members move, but the block still ends before scratchpad offset 0x400. */
#if defined(_R5900) || defined(__R5900__)
#define MODEL_EE_LAYOUT 1
#define MODEL_REQUEST_PREFIX 0x50
#else
#define MODEL_EE_LAYOUT 0
#define MODEL_REQUEST_PREFIX __builtin_offsetof(OpMdDrawReq, left)
#endif

typedef struct {
    u64 control, registers;
} ModelGifTag;

typedef union {
    float values[16];
    u_long128 row[4];
} ModelScratchMatrix;

/* Shared with the OP_MD_DRAW VU blocks. The counters occupy a single
 * quadword cleared before dispatch. The following GIF tag is read with lq. */
typedef struct {
    u8 reserved[0x180];
    u8 *orderingTable;
    u8 pad184[0x60 - sizeof(u8 *)];
    s32 triangles, quads;
    u8 pad1E8[8];
    ModelGifTag primitiveTag;
    ModelScratchMatrix clipMatrix;
    ModelScratchMatrix modelMatrix;
    ModelGifTag clipTag;
    ModelGifTag *activeTag;
    u8 pad294[0x30 - sizeof(ModelGifTag *)];
    u16 packetBytes, packetQwords;
    u8 pad2C4[0x0C];
    /* The one8 path clears the three pointers together with sq. */
    u8 *dmaStart;
    u8 *primitiveStart;
    u8 *bucket;
    u8 pad2DC[4];
    ModelGifTag adTag;
    u8 pad2F0[0x10];
    /* Only the first five quadwords of the request are copied. The VU
     * loops reuse the tail for normalized color, UV scroll and specular. */
    union {
        OpMdDrawReq request;
        struct {
            u8 requestPrefix[MODEL_REQUEST_PREFIX];
            Vec4 color;
            s32 uvScroll[4];
            Vec4 specular;
        } shading;
    } state;
#if MODEL_EE_LAYOUT
    u8 pad380[0x10];
#endif
    u8 *normals; /* the clipping path uses this slot for screen coordinates */
    u8 *vertices;
    u8 *clip;
    u8 *fog;
#if MODEL_EE_LAYOUT
    u8 pad3A0[0x30];
    /* VU0 draw loops borrow the full 128-bit EE registers in reverse slot order. */
    u_long128 savedS2, savedS1, savedS0;
#endif
} ModelRenderScratch;

/* The draw macros use consecutive quadword displacements from each base. */
typedef char ModelRenderSlotCheck[
    (offsetof(ModelRenderScratch, state.shading.uvScroll) == offsetof(ModelRenderScratch, state.shading.color) + 16 &&
     offsetof(ModelRenderScratch, state.shading.specular) == offsetof(ModelRenderScratch, state.shading.color) + 32 &&
#if MODEL_EE_LAYOUT
     offsetof(ModelRenderScratch, savedS1) == offsetof(ModelRenderScratch, savedS2) + 16 &&
     offsetof(ModelRenderScratch, savedS0) == offsetof(ModelRenderScratch, savedS2) + 32) ? 1 : -1];
#else
     offsetof(ModelRenderScratch, state.shading.color) % 16 == 0 &&
     offsetof(ModelRenderScratch, triangles) == 0x1E0 && /* cleared as the quadword at this offset */
     sizeof(ModelRenderScratch) <= 0x400) ? 1 : -1];     /* the block behind it holds packets and pointers */
#endif

/* Extended flat triangles omit the three vertex color words. */
typedef struct {
    u16 v[3], pad;
    u32 uv[3];
    u16 n[3], pad1A;
} OmdFlatTriangle;

typedef struct {
    OmdG3 face;
    u8 reserved14[12];
} OmdTriangle20;

#endif
