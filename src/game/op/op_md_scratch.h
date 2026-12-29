#ifndef FFX_OP_MD_SCRATCH_H
#define FFX_OP_MD_SCRATCH_H

#include "ffx/types.h"
#include "ffx/model_draw_types.h"
#include "ffx/types_task.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"

/* The asm of op_md_vu0.h and op_light_vu0.h addresses the scratchpad block below by offset. Elsewhere it is used by
 * member: with wider pointers the members move, but the block still ends before scratchpad offset 0x400. */
#if defined(_R5900) || defined(__R5900__)
#define MODEL_EE_LAYOUT 1
#define MODEL_REQUEST_PREFIX 0x50
#else
#define MODEL_EE_LAYOUT 0
#define MODEL_REQUEST_PREFIX __builtin_offsetof(OpMdDrawReq, left)
#endif

typedef union {
    Matrix4 matrix;
    u_long128 row[4];
} ModelScratchMatrix;

/* Shared with the OP_MD_DRAW VU blocks. The counters occupy a single
 * quadword cleared before dispatch. The following GIF tag is read with lq. */
typedef struct ModelRenderScratch {
    u8 reserved[0x180];
    u8 *orderingTable; /* OpChain10 per depth */
    u8 pad184[0x50 - sizeof(u8 *)];
    u64 continuation; /* Korean strip packets after the first omit PRIM */
    u8 pad1D8[8];
    s32 triangles, quads; /* faces drawn, for g_OpDrawStats */
    u8 pad1E8[8];
    GifPacketTag primitiveTag; /* of the current group; the drawers copy it in front of the vertices */
    ModelScratchMatrix clipMatrix;
    ModelScratchMatrix modelMatrix;
    GifPacketTag clipTag; /* the same for the triangle fan of a face that was cut */
    GifPacketTag *activeTag; /* tag in the packet whose number of vertices is still open */
    u8 pad294[0x30 - sizeof(GifPacketTag *)];
    u16 packetBytes, packetQwords; /* size of one face in the packet */
    u8 pad2C4[0x0C];
    /* The one8 path clears the three pointers together with sq. */
    u8 *dmaStart;       /* DMA tag of the packet */
    u8 *primitiveStart; /* GIF tag of the current group */
    u8 *bucket;         /* entry of orderingTable for the whole model */
    u8 pad2DC[4];
    GifPacketTag adTag;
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
    u8 *vertices; /* projected; in the clipping path as they are in the model */
    u8 *clip;     /* vertices in clip space */
    u8 *fog;      /* colour scale and fog value per vertex */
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

#define MODEL_RENDER(spr) ((ModelRenderScratch *)(spr))

/* The reflection pass puts its UV table pointer behind the renderer state. */
typedef struct {
    u8 reserved[0x400];
    Vec4 *envUv;
} ModelReflectionScratch;

typedef char ModelStripSlotCheck[offsetof(ModelRenderScratch, continuation) == 0x1D0 ? 1 : -1];

/* The slot at 0x390 holds the normal buffer, or the screen coordinates in the clipping path. A store through this union
 * may change any object for gcc, so later loads stay behind it. Retail has that order in op_md_path3 and op_md_prim_ot. */
typedef union {
    u8 *normals;
    u8 *screen;
} ModelRowsSlot;
#define MODEL_ROWS(spr) ((ModelRowsSlot *)&MODEL_RENDER(spr)->normals)

/* The draw request overrides both ALPHA bytes together. */
#define MODEL_ALPHA(req) (((const u8 *)&(req)->alphaBlend)[0])
#define MODEL_ALPHA_FIX(req) (((const u8 *)&(req)->alphaBlend)[1])

/* The model renderers build their DMA chain at scratchpad offset 0x100.
 * Four-register draws omit TEST. The extra texture pass replaces the
 * CLAMP value and appends a second TEX0. */
typedef struct {
    u8 reserved[0x100];
    DmaTagPair dma;
    GifPacketTag gif;
    struct {
        u32 words[2];
        u64 reg;
    } tex0;
    struct {
        u32 alpha, fix;
        u64 reg;
    } blend;
} ModelDrawScratch;

/* Separate packed and split TEX0 views keep the word loads independent
 * of the doubleword writes in the environment mapping pass. */
typedef struct {
    u8 reserved[0x120];
    GsAdPacket tex0;
} ModelPackedTex;

typedef struct {
    ModelDrawScratch head;
    u_long128 test, zbuf;
    GsAdPacket clamp;
} ModelFullDraw;

typedef struct {
    ModelDrawScratch head;
    u_long128 zbuf;
    GsAdPacket clamp;
} ModelCompactDraw;

typedef struct {
    ModelDrawScratch head;
    u8 reserved[0x10];
    GsAdPacket clamp, tex0;
} ModelExtraDraw;

typedef char ModelClampSlotCheck[
    offsetof(ModelExtraDraw, clamp) == offsetof(ModelCompactDraw, clamp) &&
    offsetof(ModelExtraDraw, clamp.reg) == 0x158 ? 1 : -1];

#define MODEL_DRAW(spr) ((ModelDrawScratch *)(spr))
#define MODEL_FULL(spr) ((ModelFullDraw *)(spr))
#define MODEL_COMPACT(spr) ((ModelCompactDraw *)(spr))
#define MODEL_EXTRA(spr) ((ModelExtraDraw *)(spr))

/* Extended flat triangles omit the three vertex color words. */
typedef struct {
    u16 v[3], pad;
    u32 uv[3];
    u16 n[3], pad1A;
} OmdFlatTriangle;

#endif
