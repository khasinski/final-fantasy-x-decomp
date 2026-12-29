#ifndef FFX_MODEL_DRAW_H
#define FFX_MODEL_DRAW_H

#include "ffx/types.h"
#include "ffx/mdc_model.h"

/* VIF UNPACK at offset 0x0C uploads five quadwords. Both model paths
 * also load the final three vectors directly into vf27..vf29. */
typedef struct ModelClipData {
    u32 vif[4];
    Vec4 scale;
    u32 parameters[4];
    Vec4 bounds[3];
    u8 packetData[0x1D0];
} __attribute__((aligned(16))) ModelClipData;

extern ModelClipData g_OpClipBounds;

/* The development unit has 128 MiB. The model tests reuse the normal
 * indexing workspace for PATH3 packets after building the index. */
enum { OP_DEV_MODEL_BASE = 0x06800000 }; /* converted map model or normal index */
#define OP_DEV_MODEL_WORK ((void *)0x06C00000)

/* The model and shape paths count input and emitted primitives separately. */
typedef struct {
    s32 submittedQuads, submittedTriangles, submittedShapes;
    s32 drawnQuads, drawnTriangles, drawnShapes;
} OpDrawStats;

extern OpDrawStats g_OpDrawStats;

enum {
    OP_MAIN_BUCKETS = 0x103C,
    OP_MODEL_BUCKETS = 0x1000,
    MD_BUCKET_DEPTH = 0x3000 /* width of a model depth bucket in 28.4 */
};

/* Draw requests consume four rows. Light setup clears an absent row in one store. */
typedef union ModelLightTable {
    Vec4 vectors[4];
    V2Vec4 rows[4];
} ModelLightTable;

extern ModelLightTable g_pppLightPositions;
extern ModelLightTable g_pppLightColors;

u8 *op1_mdc_draw(MdcHdr *mdc, OpMdDrawReq *req, void *model, void *local, void *camera);
void opps_md_parallel4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args);
void opps_md_point4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args);
void opps_mdc_parallel4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args);
int opps_mdc_point4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args);
void *opps_md_init_notc(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, s32 id);
void *opps_mdc_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, s32 id);
void *opps_mdc_init_notc(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, int id);
/* Type 0x10 groups carry an extra quadword before the triangle array. */
enum { MDC_TRIANGLE_GROUP = 0x10 };

typedef struct MdcTriangle {
    s16 vertex[3];
    u16 pad06;
    u32 uv[3];                 /* pairs of 4.12 coordinates */
    u16 normal[3];
    u16 pad1A;
} MdcTriangle;

typedef struct MdcTriangleGroup {
    u8 flags;
    s8 type;
    s16 count;
    u32 color;
    s32 tex0[2];
    u8 pad10[0x10];
    MdcTriangle triangles[0];
} MdcTriangleGroup;

/* MDC stores the first group inline, independent of the OMD pa offset. */
static inline MdcTriangleGroup *mdcTriangleGroups(OmdH *model)
{
    return (MdcTriangleGroup *)model->prim;
}

/* Scratch space holds a fixed-size list per vertex. The output packs
 * just the count and distinct normal indices after a quadword header. */
typedef struct MdcVertexNormals {
    s16 count;
    s16 indices[31];
} MdcVertexNormals;

typedef struct MdcNormalIndex {
    u16 normalCount;
    u16 reserved[7];
    u16 lists[0];
} MdcNormalIndex;

s32 op_md_size_get(void *model);
sptr op_md_vn_index(OmdH *model, MdcNormalIndex *out, MdcVertexNormals *work);

typedef struct MdcBreakParams {
    u16 completionFlags;
    s16 h02;
    s16 radialSpeed, radialSpeedRange;
    s16 radialAccel, radialAccelRange;
    s16 verticalSpeed, verticalSpeedRange;
    s16 verticalAccel, verticalAccelRange;
    s16 h14;
    s16 spinRange[3];
    s16 lifetime, lifetimeRange;
} MdcBreakParams;

/* The last two lanes of each UV vector carry draw and lifetime data. */
typedef struct MdcBreakPiece {
    float vertices[3][4];
    float uv0[2];
    s32 tex0[2];
    float uv1[2];
    s32 framesLeft;
    u32 pad4C;
    float uv2[2];
    u32 color;
    u32 pad5C;
    float centroid[4];
    float direction[3];
    float distance;
    float radialSpeed, radialAccel;
    u8 pad88[8];
    float rotation[4];
    float spin[4];
    float xB0, verticalOffset, verticalSpeed, verticalAccel;
} MdcBreakPiece;

typedef struct MdcBreakWork {
    s32 w00;
    s32 count;
    MdcHdr *model;
    MdcBreakParams *params;
    u_long128 center;
    float ground;
    u8 pad24[0xC];
    MdcBreakPiece pieces[0];
} MdcBreakWork;

void opus_mdc_break_make_VitaSafe(MdcHdr *mdc, MdcBreakWork *out, MdcBreakParams *prm, void *m, u_long128 *center, float ground);
void opus_mdc_break_calc_draw(MdcBreakWork *work, ScriptSub *sub, void *local, void *camera, int paused);
void op_md_draw_map_test(OmdH *model, void *matrix, void *packet);
void opu_md_etc_draw(void *model, void *matrix, void *local, void *transform, void *packet);
struct Oef2Texture;
void op_md_ref_nolight(OmdH *model, OpMdDrawReq *req, const struct Oef2Texture *envTex, float param);
u8 *op_md_path3(OmdH *model, OpMdDrawReq *req);
u8 *op_md_chara_path3(OmdH *model, OpMdDrawReq *req);
u8 *op_md_draw_zbuf(OmdH *model, OpMdDrawReq *req, s32 zVal, u32 alphaReg);
u8 *op1_md_draw(OmdH *model, OpMdDrawReq *req);

#endif
