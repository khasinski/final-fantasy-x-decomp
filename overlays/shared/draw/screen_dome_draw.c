#include "shared/script/opus/lists_draw.h"
#include "shared/draw/mesh/screen_dome_mesh.h"
#include "ffx/model_draw_types.h"

double sqrt(double x);
void op_unit_m_scale(void *m, float s);
u8 *op1_md_draw(void *a, struct OpMdDrawReq *req);

/* The renderer writes both geometry pointers with a single packed store. */
typedef struct DomeReq {
    u32 w0;
    void *p4;
    u16 h8;
    u16 hA;
    u32 wC;
    unsigned long q10;
    u32 w18;
    u32 w1C;
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    u32 w30;
    u8 *packet;
    unsigned long q38;
    u32 w40;
    void *w44;
} DomeReq;

typedef struct DomeTh {
    u8 pad00[0x100];
    DomeReq req;
} DomeTh;

#if defined(__R5900__)
typedef char DomeRequestLayout[
    sizeof(DomeReq) == 0x48 && offsetof(DomeTh, req) == offsetof(P1Th, pad100) &&
    offsetof(DomeReq, h8) == offsetof(OpMdDrawReq, drawId) &&
    offsetof(DomeReq, q10) == offsetof(OpMdDrawReq, uv) &&
    offsetof(DomeReq, w18) == offsetof(OpMdDrawReq, color) &&
    offsetof(DomeReq, packet) == offsetof(OpMdDrawReq, packet) &&
    offsetof(DomeReq, q38) == offsetof(OpMdDrawReq, geometry) &&
    offsetof(DomeReq, w44) == offsetof(OpMdDrawReq, secondMatrix) ? 1 : -1];
#endif

void opus_screen_dome_draw(P1Th *th, P1Sub *sub)
{
    void *vtx_end;
    P1Obj300 *obj300 = &th->obj300;
    u8 *md = obj300->model;
    P3Mesh *model = (P3Mesh *)md;
    P3MeshPrim *ph = &model->prim;
    P3MeshQuad *q = model->quad;
    s16 *vtx = model->vtx;
    DomeReq *req = (DomeReq *)th->pad100;
    int y, x;
    float z0, z0sq, scale;

    vtx_end = vtx + 0x4000;
    model->ofs_prim = (u8 *)ph - md;
    model->ofs_vtx = (u8 *)vtx - md;
    model->nquad = 0x200;
    model->vertexCount = 0x800;
    model->drawId = 0x88;
    model->normalCount = 0;
    model->flags = 0;
    model->ofs_normals = 0;

    ph->flags = 0;
    ph->type = 6;
    ph->tex0 = 0x4000000664A21A00ULL;
    ph->n = model->nquad;

    for (y = 0; y < 16; y++) {
        int v0 = y * 208;
        int v1 = v0 + 208;

        for (x = 0; x < 32; x++, q++) {
            q->vi[0] = y * 33 + x;
            q->vi[1] = y * 33 + x + 1;
            q->vi[2] = (y + 1) * 33 + x;
            q->vi[3] = (y + 1) * 33 + x + 1;
            q->uv[0][0] = x * 128;
            q->uv[0][1] = v0;
            q->uv[1][0] = (x + 1) * 128;
            q->uv[1][1] = v0;
            q->uv[2][0] = x * 128;
            q->uv[2][1] = v1;
            q->uv[3][0] = (x + 1) * 128;
            q->uv[3][1] = v1;
            q->col[0] = 0x80808080;
            q->col[1] = 0x80808080;
            q->col[2] = 0x80808080;
            q->col[3] = 0x80808080;
        }
    }
    ((P3MeshPrim *)q)->type = -1;

    z0 = sub->pos[0];
    z0sq = z0 * z0;
    scale = sub->pos[1] * 0.00390625f;
    for (y = 0; y < 17; y++) {
        float fy = (float)y * 13.0f - 104.0f;
        float fy2 = fy * fy;

        for (x = 0; x < 33; x++, vtx += 3) {
            float fx = (float)x * 8.0f - 128.0f;
            float d = (float)sqrt((double)(fx * fx + fy2 + z0sq));
            float k = (d - (d - sub->pos[0]) * scale) / d;

            vtx[0] = (s16)(fx * k * 128.0f);
            vtx[1] = (s16)(fy * k * 128.0f);
            vtx[2] = -(s16)(z0 * k * 128.0f);
        }
    }

    req->w18 = *(u32 *)&sub->color;
    ((DomeTh *)th)->req.w0 = 0x90;
    req->wC = 0;
    req->w1C = 0;
    req->q10 = 0;
    req->p4 = vtx_end;
    req->q38 = 0;
    req->p20 = th->mC0;
    req->h8 = sub->drawId;
    req->w44 = 0;
    req->w40 = sub->drawParams;

    op_unit_m_scale(th->m80, sub->f3C * (1.0f / 2097152.0f));
    op_trans_m(th->m80, th->m80, sub->rot);
    op_mul_m(th->m80, opus_local_get(th, sub), th->m80);
    op_mul_m(th->mC0, th->m2C0, th->m80);
    req->packet = obj300->packetCursor;
    obj300->packetCursor = op1_md_draw(md, (struct OpMdDrawReq *)req);
}
