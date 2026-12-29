#include "shared/script/opus/arcs.h"
#include "shared/draw/mesh/screen_dome_mesh.h"
#include "ffx/model_draw_types.h"

double sqrt(double x);
void op_unit_m_scale(void *m, float s);
u8 *op1_md_draw(void *a, struct OpMdDrawReq *req);

/* Views of the resident types without their unions: ee-gcc orders the loads and stores of a union member differently.
 * The renderer writes both geometry pointers with a single packed store. */
typedef struct DomeSub {
    u8 pad00[0x30];
    float distance;             /* 0x30: of the centre of the sphere from the picture */
    float curvature;             /* 0x34: 0 = the flat picture, 256 = a part of the sphere */
    float unused38;
    float scale;                /* 0x3C */
    u8 pad40[0x50];
    float position[4];          /* 0x90 */
    u8 padA0[0x22];
    u16 alphaBlend;                 /* 0xC2 */
    u32 drawParams;             /* 0xC4 */
    u32 color;                  /* 0xC8 */
} DomeSub;

typedef struct DomeReq {
    u32 flags;
    void *workBuffer;
    u16 alphaBlend;
    u16 pad0A;
    u32 textureOffsets;
    unsigned long uv;
    u32 color;
    u32 specular;
    void *matrix;
    void *lightColors;
    void *lightPositions;
    void *localMatrix;
    void *viewMatrix;
    u8 *packet;
    unsigned long geometry;
    u32 drawParams;             /* 0x40: OpMdDrawReq.drawParams */
    void *secondMatrix;
} DomeReq;

typedef struct DomePool {
    u8 pad00[0x28];
    u8 *workBuffer;             /* IdList.workBuffer */
    u8 pad2C[0x28];
    u8 *packetCursor;
} DomePool;

typedef struct DomeThread {
    float unused00[2][4][4];
    float modelMatrix[4][4];    /* 0x080 */
    float drawMatrix[4][4];     /* 0x0C0 */
    DomeReq request;            /* 0x100 */
    u8 pad148[0x178];
    float screenMatrix[4][4];   /* 0x2C0 */
    DomePool pool;              /* 0x300 */
} DomeThread;

#if defined(__R5900__)
typedef char DomeLayout[
    sizeof(DomeReq) == 0x48 &&
    offsetof(DomeReq, alphaBlend) == offsetof(OpMdDrawReq, alphaBlend) &&
    offsetof(DomeReq, uv) == offsetof(OpMdDrawReq, uv) &&
    offsetof(DomeReq, color) == offsetof(OpMdDrawReq, color) &&
    offsetof(DomeReq, packet) == offsetof(OpMdDrawReq, packet) &&
    offsetof(DomeReq, geometry) == offsetof(OpMdDrawReq, geometry) &&
    offsetof(DomeReq, secondMatrix) == offsetof(OpMdDrawReq, secondMatrix) &&
    offsetof(DomeSub, distance) == offsetof(ScriptSub, params[0]) &&
    offsetof(DomeSub, position) == offsetof(ScriptSub, pos) &&
    offsetof(DomeSub, alphaBlend) == offsetof(ScriptSub, data.draw.mode.alphaBlend) &&
    offsetof(DomeSub, color) == offsetof(ScriptSub, data.draw.color) &&
    offsetof(DomeThread, modelMatrix) == offsetof(ScriptThread, modelMatrix) &&
    offsetof(DomeThread, request) == offsetof(ScriptThread, scratch.draw) &&
    offsetof(DomeThread, screenMatrix) == offsetof(ScriptThread, screenMatrix) &&
    offsetof(DomeThread, pool) == offsetof(ScriptThread, pool) &&
    offsetof(DomePool, packetCursor) == offsetof(OpusPool, packetCursor) ? 1 : -1];
#endif

/* Draws the picture of the screen bent over a part of a sphere. */
void opus_screen_dome_draw(ScriptThread *thread, ScriptSub *slot)
{
    void *vtx_end;
    DomeThread *th = (DomeThread *)thread;
    DomeSub *sub = (DomeSub *)slot;
    DomePool *pool = &th->pool;
    u8 *buffer = pool->workBuffer;
    P3Mesh *model = (P3Mesh *)buffer;
    P3MeshPrim *prim = &model->prim;
    P3MeshQuad *quad = model->quad;
    s16 *vtx = model->vtx;
    DomeReq *req = &th->request;
    int y, x;
    float distance, distance2, scale;

    vtx_end = vtx + 0x4000;
    model->ofs_prim = (u8 *)prim - buffer;
    model->ofs_vtx = (u8 *)vtx - buffer;
    model->nquad = 0x200;
    model->vertexCount = 0x800;
    model->alphaBlend = 0x88;
    model->normalCount = 0;
    model->flags = 0;
    model->ofs_normals = 0;

    prim->flags = 0;
    prim->type = 6;
    prim->tex0 = 0x4000000664A21A00ULL;
    prim->n = model->nquad;

    for (y = 0; y < 16; y++) {
        int v0 = y * 208;
        int v1 = v0 + 208;

        for (x = 0; x < 32; x++, quad++) {
            quad->vi[0] = y * 33 + x;
            quad->vi[1] = y * 33 + x + 1;
            quad->vi[2] = (y + 1) * 33 + x;
            quad->vi[3] = (y + 1) * 33 + x + 1;
            quad->uv[0][0] = x * 128;
            quad->uv[0][1] = v0;
            quad->uv[1][0] = (x + 1) * 128;
            quad->uv[1][1] = v0;
            quad->uv[2][0] = x * 128;
            quad->uv[2][1] = v1;
            quad->uv[3][0] = (x + 1) * 128;
            quad->uv[3][1] = v1;
            quad->col[0] = 0x80808080;
            quad->col[1] = 0x80808080;
            quad->col[2] = 0x80808080;
            quad->col[3] = 0x80808080;
        }
    }
    ((P3MeshPrim *)quad)->type = -1;

    distance = sub->distance;
    distance2 = distance * distance;
    scale = sub->curvature * 0.00390625f;
    for (y = 0; y < 17; y++) {
        float fy = (float)y * 13.0f - 104.0f;
        float fy2 = fy * fy;

        for (x = 0; x < 33; x++, vtx += 3) {
            float fx = (float)x * 8.0f - 128.0f;
            float d = (float)sqrt((double)(fx * fx + fy2 + distance2));
            float k = (d - (d - sub->distance) * scale) / d;

            vtx[0] = (s16)(fx * k * 128.0f);
            vtx[1] = (s16)(fy * k * 128.0f);
            vtx[2] = -(s16)(distance * k * 128.0f);
        }
    }

    req->color = sub->color;
    th->request.flags = MODEL_REQ_ORDERED | MODEL_REQ_CULL_BACK;
    req->textureOffsets = 0;
    req->specular = 0;
    req->uv = 0;
    req->workBuffer = vtx_end;
    req->geometry = 0;
    req->matrix = th->drawMatrix;
    req->alphaBlend = sub->alphaBlend;
    req->secondMatrix = 0;
    req->drawParams = sub->drawParams;

    op_unit_m_scale(th->modelMatrix, sub->scale * (1.0f / 2097152.0f));
    op_trans_m(th->modelMatrix, th->modelMatrix, sub->position);
    op_mul_m(th->modelMatrix, opus_local_get(thread, slot), th->modelMatrix);
    op_mul_m(th->drawMatrix, th->screenMatrix, th->modelMatrix);
    req->packet = pool->packetCursor;
    pool->packetCursor = op1_md_draw(buffer, (struct OpMdDrawReq *)req);
}
