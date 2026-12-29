/* tu_152 0x195378-0x197cd8: medium; rcbgGuide (config/tu_map.tsv) */
/* The guide map drawn over the field. Its model comes from the map data or is built from the triangles of the map's
 * ID data; each frame it draws grid, model, actor markers and the player's arrow, and fades in and out. On some maps
 * it shows only the cells of a 64 x 64 grid, kept in the save data, that the player has been near. The first part
 * holds functions of the background models: build, scale, alpha and draw. */
#include "ffx/model_draw.h"
#include "ffx/guide_actor.h"
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/disc_ptr.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/rc_vu0.h"

/* Bits of g_GuideFlags. Bit 3 has a setter but nothing in this file reads it. */
enum { GUIDE_VISIBLE = 1, GUIDE_DRAW_MODEL = 0x100 };

void rcbgModelSetTestReg(int a);

void rcbgModelCreateOnePrimH(S2Vt *model, int type, int count, int vertices, int normals) {
    RcModelPartDesc part;
    RcModelDesc desc;

    part.type = type;
    desc.num_vtx = vertices;
    desc.num_parts = 1;
    desc.num_nrm = normals;
    part.count = count;
    desc.parts = &part;
    part.textureNo = 0;
    rcbgModelCreate(model, &desc);
}

void rcbgModelCreateMesh(S2Vt *o, s32 cells, float size)
{
    float fv[4];
    s32 iv[4];
    float half;
    float sc;
    float inv;
    RcQuad *p;
    RcModelHdr *omd;
    s16 *vtx;
    float *bbox;
    s32 y;
    s32 x;

    half = size * 0.5f;
    rcbgModelCreateOnePrimH(o, OMD_GT4, cells * cells, (cells + 1) * (cells + 1), 0);
    p = (RcQuad *)rcbgModelGetPrim(o, 0);
    for (y = 0; y < cells; y++) {
        for (x = 0; x < cells; x++) {
            s32 v0 = y * (cells + 1) + x;
            s32 v1 = (y + 1) * (cells + 1) + x;

            p->color[0] = 0x80;
            p->color[1] = 0x80;
            p->color[2] = 0x80;
            p->color[3] = 0x80;
            p->color[4] = 0x80;
            p->color[5] = 0x80;
            p->color[6] = 0x80;
            p->color[7] = 0x80;
            p->color[8] = 0x80;
            p->color[9] = 0x80;
            p->color[10] = 0x80;
            p->color[11] = 0x80;
            p->color[12] = 0x80;
            p->color[13] = 0x80;
            p->color[14] = 0x80;
            p->color[15] = 0x80;
            p->v[0] = v0;
            p->v[1] = v0 + 1;
            p->v[2] = v1;
            p->v[3] = v1 + 1;
            p->uv[0][0] = 0;
            p->uv[0][1] = 0;
            p->uv[1][0] = 0x1000;
            p->uv[1][1] = 0;
            p->uv[2][0] = 0;
            p->uv[2][1] = 0x1000;
            p->uv[3][0] = 0x1000;
            p->uv[3][1] = 0x1000;
            p++;
        }
    }

    bbox = o->bounds.min;
    bbox[0] = bbox[2] = -half;
    bbox[4] = bbox[6] = half;
    bbox[1] = bbox[5] = 0.0f;
    sc = rcBBoxGetShortConvertScale(&o->bounds);

    inv = 1.0f / sc;
    omd = o->data;
    vtx = (s16 *)((u8 *)omd + omd->verticesOffset);
    fv[1] = fv[3] = 0.0f;
    for (y = 0; y <= cells; y++) {
        for (x = 0; x <= cells; x++) {
            float *fvp = fv;
            fv[0] = (size * (float)x / (float)cells - half) * inv;
            fv[2] = -((size * (float)y / (float)cells - half) * inv);
            vu0_ftoi0_vf31(iv, fvp);
            vtx[0] = iv[0];
            vtx[1] = iv[1];
            vtx[2] = iv[2];
            vtx += 3;
        }
    }
    rcbgModelSetScale(o, sc);
}

void rcbgModelCreateFromOMD(S2Vt *model, void *omd) {
    model->data = omd;
}

void rcbgModelSetScale(void *p, float scale) {
    S2Vt *o = p;

    scale = scale * 10.0f;
    rcMat4fSetScale(o->localMatrix, scale, scale, scale);
}

float rcbgModelGetScale(void *p) {
    S2Vt *o = p;

    return o->localMatrix[0] / 10.0f;
}

void rcbgModelResetTex0(void *p, u64 tex0) {
    S2Vt *o = p;

    op_md_tex0_reset(o->data, tex0);
}

void rcbgModelSetAlpha(S2Vt *model, s32 alpha) {
    RcModelHdr *hdr = model->data;
    int value = alpha & 0xFF;
    int remaining = hdr->primitiveCount;
    RcModelPartHdr *part = (RcModelPartHdr *)(hdr + 1);

    if (remaining > 0) {
        do {
            u8 *color = (u8 *)(part + 1);
            int i;
            for (i = 0; i < part->count; i++) {
                color[3] = value;
                color[7] = value;
                color[11] = value;
                if (part->type >= 4) {
                    color[15] = value;
                }
                color += g_rcbgPrimSizeTable[part->type];
            }
            remaining -= part->count;
            part = (RcModelPartHdr *)color;
        } while (remaining > 0);
    }
}

void rcbgModelProcStub(S2Vt *model)
{
}

void rcbgModelDraw(S2Vt *o)
{
    float m[16];
    float v[4][4];
    float inv;
    int ki;

    if ((o->flags & 4) == 0) {
        sceVu0MulMatrix(m, o->worldMatrix, o->localMatrix);
        rcbgSetWorldMatrix(m);
        rcbgUpdateMatrix();
    }
    if (o->flags & 1) {
        float *p90 = o->bounds.min;
        int ki;
        float *v0p;
        float *v1p;
        float *pA0;
        float sc = rcbgModelGetScale(o);
        v0p = v[0];
        inv = 1.0f / sc;
        RC_VEC3_SCALE_F(v0p, p90, inv, ki);
        v1p = v[1];
        pA0 = o->bounds.max;
        VU0_SCALE_XYZ_VF31(v1p, pA0, ki);
        v[2][0] = v[0][0];
        v[2][1] = v[0][1];
        v[2][2] = v[1][2];
        v[3][0] = v[1][0];
        v[3][1] = v[1][1];
        v[3][2] = v[0][2];
        v[3][3] = v[2][3] = v[0][3] = v[1][3] = 1.0f;
        if (rcbgClipVertex(g_RcbgClipWorldMatrix, v0p, 4) != 0) {
            return;
        }
    }
    rcbgModelSetTestReg((o->flags & 2) ? 1 : 2);
    op1_md_draw((OmdH *)o->data, &o->drawState.request);
    rcbgRestoreReg();
}

RcModelPartHdr *rcbgModelGetPrimHeader(S2Vt *o, int part) {
    RcModelHdr *hdr = o->data;
    RcModelPartHdr *p = (RcModelPartHdr *)((u8 *)hdr + hdr->partsOffset);
    int i;

    for (i = 0; i < part; i++) {
        p = (RcModelPartHdr *)((u8 *)p + (g_rcbgPrimSizeTable[p->type] * p->count + sizeof(*p)));
    }
    return p;
}

u8 *rcbgModelGetPrim(S2Vt *o, int part) {
    return (u8 *)(rcbgModelGetPrimHeader(o, part) + 1);
}

u8 *rcbgModelGetNormalsEnd(S2Vt *o) {
    RcModelHdr *s = o->data;
    int size = s->normalCount * 6;

    if ((size & 0xF) != 0) {
        size = (size & ~0xF) + 0x10;
    }
    return DISC_PTR(u8, s->normalsOffset) + size;
}

void rcbgModelSetTestReg(int a) {
    u64 regs[4];

    regs[1] = g_RcbgModelTestRegInit[1];
    regs[2] = g_RcbgModelTestRegInit[2];
    regs[3] = g_RcbgModelTestRegInit[3];
    regs[0] = (u64)a << 17 | 0x1000F;
    rcbgSetReg(regs);
}

void rcbgModelFToS0(void *dst, Vec4 *src, int count, float scale)
{
    float fv[4];
    int iv[4];
    float inv;
    int i;

    inv = 1.0f / scale;
    for (i = 0; i < count; i++) {
        VU0_SCALE_XYZ_VF31(fv, src, inv);
        vu0_ftoi0_vf31(iv, fv);
        ((s16 *)dst)[0] = iv[0];
        ((s16 *)dst)[1] = iv[1];
        ((s16 *)dst)[2] = iv[2];
        src++;
        dst = (s16 *)dst + 3;
    }
}

void rcbgModelDump(float *dst, s16 *src, int count, float scale)
{
    int iv[4];
    u_long128 fv;
    int i;

    for (i = 0; i < count; i++) {
        iv[0] = src[0];
        iv[1] = src[1];
        iv[2] = src[2];
        RC_VEC4_ITOF0(&fv, iv);
        VU0_SCALE_XYZ_VF31(dst, &fv, scale);
        src += 3;
        dst += 4;
    }
}

extern char g_RcbgGuideVertexXZFmt[];
void rcbgModelPrintVertexXZ(S2Vt *m) {
    RcModelHdr *d = m->data;
    s16 n = d->vertexCount;
    s16 (*v)[3] = (s16 (*)[3])((u8 *)d + d->verticesOffset);
    int i;

    for (i = 0; i < n; i++) {
        rcPrint(g_RcbgGuideVertexXZFmt, i, (*v)[0], (*v)[2]);
        v++;
    }
}

void *rcbgGuideNew(void) {
    void *p = _rcAlloc(sizeof(struct RcbgGuide), g_RcbgGuideSrcFileName, 0x6F);

    rcbgGuideInit(p);
    return p;
}

void rcbgGuideDelete(void *p) {
    rcbgGuideFini(p);
    _rcFree(p);
}

void rcbgGuideInit(void *p) {
    struct RcbgGuide *o = p;

    memset(o, 0, sizeof(*o));
    o->maxCameraHeight = 350.0f;
    g_GuideFlags |= GUIDE_DRAW_MODEL;
    Guide_FadeOff();
}

void rcbgGuideFini(void *p) {
    struct RcbgGuide *o = p;

    if (o->model != 0) {
        rcbgModelDelete(o->model);
        o->model = 0;
    }
}

void func_00195BE8(void) {
}

/* Uses the model that is passed in; only without one the guide makes its model from an id. */
void rcbgGuideSetModelFromIdMap(struct RcbgGuide *g, void *item) {
    if (g->model != 0) {
        rcbgModelDelete(g->model);
        g->model = 0;
    }
    if (item != 0) {
        g->borrowedModel = item;
        g->src = 0;
        rcbgGuideSetModelSub(g);
    } else {
        rcbgGuideMakeModelFromId(g);
    }
}

void rcbgGuideMakeModelFromId(struct RcbgGuide *g) {
    GuideSrc *src;
    S2Vt *m;
    Vec4 *v;
    GuidePoly *q;
    GuideTri *tri;
    u8 *data;
    float inv;
    float f;
    int total;
    int nv;
    int i;
    int j;

    if (g->model != 0) {
        rcbgModelDelete(g->model);
        g->model = 0;
    }
    g->borrowedModel = 0;
    src = Sg_IdGetPtr();
    g->src = src;
    if (src != 0) {
        total = 0;
        for (i = 0; i < src->ngrp; i++) {
            total += DISC_PTR(GuideGrp, src->grp)[i].ntri;
        }
        if (total >= 512) {
            rcPrint(g_RcbgGuideTooManyPolygonsFmt, total, 512);
            return;
        }
        nv = src->nvtx;
        m = rcbgModelNew();
        rcbgModelCreateOnePrimH(m, OMD_G3, total, nv, 0);
        v = _rcAlloc(nv * sizeof(Vec4), g_RcbgGuideSrcFileName, 229);
        inv = 1.0f / src->scale;
        for (i = 0; i < nv; i++) {
            v[i].x = DISC_PTR(GuideVtx, src->vtx)[i].x * inv;
            v[i].y = 0.0f;
            v[i].z = DISC_PTR(GuideVtx, src->vtx)[i].z * inv;
        }
        rcBBoxSet(&m->bounds, v, nv);
        data = (u8 *)m->data + m->data->verticesOffset;
        f = rcBBoxGetShortConvertScale(&m->bounds);
        rcbgModelFToS0(data, v, nv, f);
        rcbgModelSetScale(m, f);
        q = (GuidePoly *)rcbgModelGetPrim(m, 0);
        for (i = 0; i < src->ngrp; i++) {
            tri = DISC_PTR(GuideTri, DISC_PTR(GuideGrp, src->grp)[i].tri);
            for (j = 0; j < DISC_PTR(GuideGrp, src->grp)[i].ntri; j++) {
                q->col[0][0] = q->col[0][1] = q->col[0][2] = 0xFF;
                q->col[0][3] = 0x80;
                q->col[1][0] = q->col[1][1] = q->col[1][2] = 0xFF;
                q->col[1][3] = 0x80;
                q->col[2][0] = q->col[2][1] = q->col[2][2] = 0xFF;
                q->col[2][3] = 0x80;
                q->v[0] = tri[j].v[0];
                q->v[1] = tri[j].v[1];
                q->v[2] = tri[j].v[2];
                q->pad = 0;
                q++;
            }
        }
        m->flags |= 6;
        if (v != 0) {
            _rcFree(v);
        }
        g->model = m;
        rcbgGuideSetModelSub(g);
    }
}

void rcBBoxGetCenter(float *a, float *out);
void rcbgGuideSetWalkFog(struct RcbgGuide *g);
void rcbgGuideSetModelSub(struct RcbgGuide *g) {
    S2Vt *model = Guide_MeshObject(g);
    float *bounds = model->bounds.min;
    float width, depth, extent;

    model->drawState.request.matrix = g->matrix;
    rcbgModelSetAlpha(model, 0x80);
    rcBBoxGetCenter(bounds, g->center);
    width = bounds[4] - bounds[0];
    g->width = width;
    depth = bounds[6] - bounds[2];
    g->depth = depth;
    extent = depth < width ? width : depth;
    g->extent = extent;
    rcbgGuideSetWalkFog(g);
}

typedef struct {
    s16 a[5];
} GuideTbl5;

extern GuideTbl5 g_RcbgGuideWalkFogMapIds;

void rcbgGuideSetWalkFog(struct RcbgGuide *g) {
    GuideTbl5 tbl = g_RcbgGuideWalkFogMapIds;
    int idx = -1;
    int id = AtelGetNowEventJumpMapNo();
    int i;
    S2Vt *m;

    for (i = 0; tbl.a[i] != 0; i++) {
        if (id == tbl.a[i]) {
            idx = i;
            break;
        }
    }
    if (idx >= 0) {
        m = Guide_MeshObject(g);
        if (m != 0) {
            m->flags &= 0xFFFFFFFDL;
        }
        g->walkBits = (u8 *)MsGetSaveWalkMap() + (idx << 9);
    }
}

int yiSegIntersect2(float *p0, float *p1, float *q0, float *q1, float *out)
{
    int ret = 0;
    float dx1 = p1[0] - p0[0];
    float dy1 = p1[1] - p0[1];
    float dx2 = q1[0] - q0[0];
    float dy2 = q1[1] - q0[1];
    float det = dx2 * dy1 - dy2 * dx1;
    float t;
    float s;

    if (det > 1e-5f || det < -1e-5f) {
        t = (dx1 * (q0[1] - p0[1]) - dy1 * (q0[0] - p0[0])) / det;
        if (t >= 0.0f && t <= 1.0f) {
            float dx3 = p0[0] - q0[0];
            float dy3 = p0[1] - q0[1];
            det = dy2 * dx1 - dx2 * dy1;
            s = (dx2 * dy3 - dy2 * dx3) / det;
            if (s >= 0.0f && s <= 1.0f) {
                float u = 1.0f - s;
                ret = 1;
                out[0] = p0[0] * u + p1[0] * s;
                out[1] = p0[1] * u + p1[1] * s;
            }
        }
    }
    return ret;
}

extern float g_RcbgGuideColorTable[];
extern float acosf(float a);
extern void rcPrimTri(float *col, float cx, float cy, float r, float rot);
void rcPrimCircleLine(float *col, float cx, float cy, float r);

void rcbgGuideDrawPlayer(struct RcbgGuide *obj, float *p0, float *p1, float *rect, float f12_unused, float alpha)
{
    float c0[4];
    float c1[4];
    float c2[4];
    float c3[4];
    float hit[4];
    float dir[4];
    float col[4];
    float ang;
    float t;
    float *base;

    c0[0] = rect[0];
    c0[1] = rect[1];
    c0[2] = 0.0f;
    c0[3] = 0.0f;
    c1[0] = rect[2];
    c1[1] = rect[1];
    c1[2] = 0.0f;
    c1[3] = 0.0f;
    c2[0] = rect[0];
    c2[1] = rect[3];
    c2[2] = 0.0f;
    c2[3] = 0.0f;
    c3[0] = rect[2];
    c3[1] = rect[3];
    c3[2] = 0.0f;
    c3[3] = 0.0f;

    {
        int r;
        if (yiSegIntersect2(p0, p1, c0, c1, hit)) {
            r = 1;
        } else if (yiSegIntersect2(p0, p1, c2, c3, hit)) {
            r = 1;
        } else if (yiSegIntersect2(p0, p1, c0, c2, hit)) {
            r = 1;
        } else {
            r = (yiSegIntersect2(p0, p1, c1, c3, hit) != 0);
        }
        if (!r) {
            VU0_COPY_VEC_VF31(hit, p1);
        }
    }

    dir[0] = p1[0] - p0[0];
    dir[1] = p1[1] - p0[1];
    dir[2] = dir[3] = 0.0f;
    rcVec3fNormalize((Vec4 *)dir);
    ang = acosf(dir[0]);
    if (dir[1] > 0.0f) {
        ang = 6.2831854820251465f - ang;
    }

    t = (float)(obj->frame & 0xF) / 15.0f;
    base = g_RcbgGuideColorTable;
    col[0] = (base[4] - 204.0f) * t + 204.0f;
    col[1] = (base[5] - 96.0f) * t + 96.0f;
    col[2] = (base[6] - 32.0f) * t + 32.0f;
    col[3] = alpha * 128.0f;
    rcPrimTri(col, hit[0], hit[1], 6.0f, ang);

    t *= 10.0f;
    VU0_COPY_VEC_VF31(col, (u8 *)base + 0x50);
    col[3] *= alpha;
    rcPrimCircleLine(col, hit[0], hit[1], t);
}

extern s32 g_RcbgGuideFadeState;
extern s32 g_RcbgGuideHoldLimit;
extern s32 g_RcbgGuideHoldCounter;
extern s32 g_RcbgGuideFadeFrames;
extern s32 g_RcbgGuideFadeCounter;
extern s32 g_RcbgGuideFadeAlpha;

void Guide_FadeStep(int hold)
{
    if (hold != 0) {
        switch (g_RcbgGuideFadeState) {
        case 0:
            g_RcbgGuideHoldCounter++;
            if (g_RcbgGuideHoldCounter >= g_RcbgGuideHoldLimit) {
                g_RcbgGuideHoldCounter = 0;
                g_RcbgGuideFadeState = 1;
            }
            break;
        case 1:
            if (g_RcbgGuideFadeCounter < g_RcbgGuideFadeFrames) {
                g_RcbgGuideFadeCounter++;
                if (g_RcbgGuideFadeCounter < g_RcbgGuideFadeFrames) {
                    break;
                }
            }
            g_RcbgGuideFadeState = 2;
            break;
        case 2:
            break;
        case 3:
            g_RcbgGuideFadeState = 1;
            break;
        }
    } else {
        switch (g_RcbgGuideFadeState) {
        case 0:
            break;
        case 1:
            g_RcbgGuideFadeState = 3;
            break;
        case 2:
            g_RcbgGuideHoldCounter++;
            if (g_RcbgGuideHoldCounter > g_RcbgGuideHoldLimit) {
                g_RcbgGuideHoldCounter = 0;
                g_RcbgGuideFadeState = 3;
            }
            break;
        case 3:
            if (g_RcbgGuideFadeCounter > 0) {
                g_RcbgGuideFadeCounter--;
                if (g_RcbgGuideFadeCounter > 0) {
                    break;
                }
            }
            g_RcbgGuideFadeState = 0;
            break;
        }
    }
    g_RcbgGuideFadeAlpha = (g_RcbgGuideFadeCounter << 7) / g_RcbgGuideFadeFrames;
}

void Guide_FadeOff(void) {
    g_RcbgGuideFadeState = 0;
    g_RcbgGuideHoldCounter = 0;
    g_RcbgGuideFadeCounter = 0;
    g_RcbgGuideFadeAlpha = 0;
}

void rcbgGuideUpdate(struct RcbgGuide *sub) {
    rcbgGuideUpdateEx(sub, 1);
}

extern float g_RcbgGuideMarkerColors[];
void MsRotMatrixY(float *dst, float *src, float angle);
void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);
void rcPrimBatu(float *col, float cx, float cy, float radius);
void rcbgSetViewMatrix(void *out, float *eye, float *target, void *up, float angle);
void rcbgGuideGetScreen(void *, float *, float *);
float rcbgSetProjectionMatrixSub(void *out, int unused, float fov, float *out_f, float ox, float oy);
void rcPrimBox(float cx, float cy, float w, float h, float *col);
void rcPrimLine(float x0, float y0, float x1, float y1, float *col);
void rcbgGuideUpdateWalk(struct RcbgGuide *, void *, float *);
void Guide_RevealFog(struct RcbgGuide *, float, float);
/* GS SCISSOR_1 register value (the libgraph SCE_GS_SET_SCISSOR form). */
#define G640_SCISSOR(a, b, c, d) ((u64)(a) | ((u64)(b) << 16) | ((u64)(c) << 32) | ((u64)(d) << 48))

void rcbgGuideUpdateEx(struct RcbgGuide *sub, int hold)
{
    /* GS register lists (value, register); the compiler emits both initialisers and the pooled
     * constant for (float)gh into this unit's .rodata (config/c_rodata.json). */
    u64 gs0[8] = { 0, GS_REG_TEST_1, 0, GS_REG_ZBUF_1, 0, GS_REG_ALPHA_1, 0, -1 };
    u64 gs1[4] = { 0, GS_REG_SCISSOR_1, 0, -1 };
    float mvp[16];
    float proj[16];
    float view[16];
    float up[4];
    float tgt[4];
    float v[4];
    float cur[4];
    float rect[4];
    float pos[4];
    float col[4];
    GuideMapActorInfo info;
    float mt[16];
    float ms[16];
    float mr[16];
    float sv[4];
    float ps[4];
    float pe[4];
    float scale;
    S2Vt *m;
    int flag;
    int idx;
    int i;
    int n;
    int flags;
    int x0, ye, y0, xe, x1, y1;
    int gx, gy;
    float alpha;
    float zoom;
    float rot;
    float w, h;
    float cx, cy, bx, fy0;
    int gw, gh, ox, oy;
    float fy1, fx1;
    float fx, fy;
    float dir;
    float blink;
    float ca;
    RcbgScene *pool;
    RcDrawSetup *setup;

    m = Guide_MeshObject(sub);
    if (m == 0) {
        return;
    }
    if (!(g_GuideFlags & GUIDE_VISIBLE)) {
        Guide_FadeOff();
        return;
    }
    Guide_FadeStep(hold);
    if (g_RcbgGuideFadeAlpha == 0) {
        return;
    }
    alpha = (float)g_RcbgGuideFadeAlpha * (1.0f / 128.0f);
    setup = &m->drawState.setup;
    setup->alphaMode = 0x48;
    setup->color[0] = 0x20;
    setup->color[1] = 0x20;
    setup->color[2] = 0x40;
    setup->color[3] = (g_RcbgGuideFadeAlpha * 0x60) / 128;
    m->drawState.request.flags &= ~MODEL_REQ_MODEL_ZBUF;
    pool = RCBG_SCENE();
    zoom = pool->worldScale;
    rot = AtelGetGuideMapAngEx(pool->curItem);
    rcbgGuideGetScreen(sub, &scale, pos);
    up[0] = 0.0f;
    up[2] = 1.0f;
    up[1] = 0.0f;
    up[3] = 0.0f;
    RC_VEC4_COPY(v, sub->center);
    RC_VEC4_COPY(tgt, sub->center);
    v[1] -= sub->extent * 4.0f / scale;
    if (v[1] < -sub->maxCameraHeight) {
        v[1] = -sub->maxCameraHeight;
        n = AtelGetGideMapActorNumber();
        for (i = 0; i < n; i++) {
            if (AtelGetGideMapActorInfo(i, &info) && (info.flags & 0x800)) {
                tgt[0] = info.x;
                tgt[2] = info.z;
                tgt[1] = 0.0f;
                tgt[3] = 1.0f;
                RC_VEC4_SCALE_VF31(tgt, 1.0f / zoom);
                VU0_SQC2_NR(31, 0, tgt);
                break;
            }
        }
    }
    rcbgSetViewMatrix(view, v, tgt, up, 0.0f);
    rcbgSetProjectionMatrixSub(proj, 0, 45.0f, 0, pos[0], pos[1]);
    RC_VEC3_SCALE(sv, tgt, 10.0f);
    gw = 32;
    gh = 34;
    sceVu0UnitMatrix(mt);
    rcMat4fSetTranslate(mt, -sv[0], -sv[1], -sv[2]);
    sceVu0UnitMatrix(ms);
    rcMat4fSetTranslateVec3f(ms, sv);
    sceVu0UnitMatrix(mr);
    MsRotMatrixY(mr, mr, rot);
    sceVu0MulMatrix(m->worldMatrix, mr, mt);
    sceVu0MulMatrix(m->worldMatrix, ms, m->worldMatrix);
    sceVu0MulMatrix(sub->matrix, m->worldMatrix, m->localMatrix);
    sceVu0MulMatrix(sub->matrix, view, sub->matrix);
    sceVu0MulMatrix(sub->matrix, proj, sub->matrix);
    sceVu0MulMatrix(mvp, view, m->worldMatrix);
    sceVu0MulMatrix(mvp, proj, mvp);
    gs0[0] = 0x30000;
    gs0[2] = 0x131000108;
    gs0[4] = 0x44;
    rcbgSetReg(gs0);

    w = scale * 256.0f;
    cx = pos[0];
    cy = pos[1];
    bx = cx + 2048.0f;
    h = w * 0.8125f;
    x0 = (int)(cx - w * 0.5f + 256.0f);
    y0 = (int)(cy - h * 0.5f + 208.0f);
    cy += 2048.0f;
    x1 = x0 + (int)w;
    y1 = y0 + (int)h;
    xe = x1 - 1;
    ye = y1 - 1;
    fy0 = (float)(y0 + 0x730);
    rect[0] = (float)(x0 + 0x700);
    rect[1] = fy0;
    rect[2] = (float)(xe + 0x700);
    rect[3] = (float)(ye + 0x730);
    gs1[0] = G640_SCISSOR(x0, xe, y0, ye);
    rcbgSetReg(gs1);
    col[0] = 0.0f;
    col[1] = 30.0f;
    col[2] = 20.0f;
    ca = alpha * 80.0f;
    col[3] = ca;
    rcPrimBox(bx, cy, w, h, col);
    {
        /* The result is unused; the compiler deleted the division and kept its divide-by-zero trap. */
        int dead = x0 / 0x600;
    }
    col[0] = 60.0f;
    col[1] = 100.0f;
    col[2] = 80.0f;
    ca = alpha * 48.0f;
    col[3] = ca;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, mvp, v);
    sceVu0DivVectorXYZ(v, v, v[3]);
    ox = x0 - 256;
    oy = y0 - 208;
    fy1 = (float)(y1 + 0x730);
    gx = ((int)(v[0] + 0.5f - 2048.0f) - ox) % gw;
    gy = ((int)(v[1] + 0.5f - 2048.0f) - oy) % gh;
    n = (int)(w / (float)gw + 1.0f);
    fx = (float)(x0 + gx + 0x700);
    for (i = 0; i < n; i++) {
        rcPrimLine(fx, fy0, fx, fy1, col);
        fx += (float)gw;
    }
    n = (int)(h / (float)gh + 1.0f);
    fx = (float)(x0 + 0x700);
    fy = (float)(y0 + gy + 0x730);
    fx1 = (float)(x1 + 0x700);
    for (i = 0; i < n; i++) {
        rcPrimLine(fx, fy, fx1, fy, col);
        fy += (float)gh;
    }
    if (sub->walkBits != 0) {
        gs0[4] = 0x48;
        rcbgSetReg(&gs0[4]);
        rcbgGuideUpdateWalk(sub, mvp, rect);
        gs0[4] = 0x44;
    }
    if (g_GuideFlags & GUIDE_DRAW_MODEL) {
        rcbgModelDraw(m);
    }
    idx = -1;
    rcbgSetReg(gs0);
    flag = 0;
    n = sub->frame % 30;
    if (n >= 16) {
        n = 30 - n;
    }
    blink = (float)n * 128.0f / 15.0f * alpha;
    n = AtelGetGideMapActorNumber();
    for (i = 0; i < n; i++) {
        int kind;
        int k2;
        if (!AtelGetGideMapActorInfo(i, &info)) {
            continue;
        }
        flags = info.flags;
        if (flags == 0) {
            continue;
        }
        if (flags & 0x2000) {
            flag = 1;
            continue;
        }
        k2 = (flags & 0xF0) >> 4;
        dir = info.dir + rot;
        v[0] = info.x;
        kind = flags & 0xF;
        v[2] = info.z;
        v[3] = 1.0f;
        v[1] = 0.0f;
        sceVu0ApplyMatrix(v, mvp, v);
        sceVu0DivVectorXYZ(v, v, v[3]);
        if (flags & 0x800) {
            idx = i;
            RC_VEC4_COPY(cur, v);
            continue;
        }
        RC_VEC4_COPY(col, &g_RcbgGuideColorTable[kind * 4]);
        if (flags & 0x1000) {
            col[3] = blink;
        } else {
            col[3] = col[3] * alpha;
        }
        switch (flags & 0xF0300) {
        case 0x100:
            rcPrimBox(v[0], v[1], 6.0f, 7.0f, col);
            break;
        case 0x200:
            rcPrimTri(col, v[0], v[1], 6.0f, dir);
            break;
        case 0x10000: {
            int type = AtelGetActorType(info.id);
            if (type == 2 || type == 5) {
                AtelGetActorStartPos(info.id, &ps[0], &ps[1], &ps[2]);
                AtelGetActorEndPos(info.id, &pe[0], &pe[1], &pe[2]);
                pe[3] = 1.0f;
                ps[3] = 1.0f;
                sceVu0ApplyMatrix(ps, mvp, ps);
                sceVu0DivVectorXYZ(ps, ps, ps[3]);
                sceVu0ApplyMatrix(pe, mvp, pe);
                sceVu0DivVectorXYZ(pe, pe, pe[3]);
                rcPrimLine(ps[0], ps[1], pe[0], pe[1], col);
            }
            break;
        }
        case 0x20000:
            rcPrimBatu(col, v[0], v[1], 8.0f);
            break;
        }
        if (flags & 0x400) {
            rcPrimCircleLine(&g_RcbgGuideColorTable[k2 * 4], v[0], v[1], 10.0f);
        }
    }
    if (flag) {
        gs1[0] = G640_SCISSOR(0, 511, 0, 415);
        rcbgSetReg(gs1);
        for (i = 0; i < n; i++) {
            if (AtelGetGideMapActorInfo(i, &info) && (info.flags & 0x2000)) {
                v[0] = info.x;
                v[2] = info.z;
                v[3] = 1.0f;
                v[1] = 0.0f;
                sceVu0ApplyMatrix(v, mvp, v);
                sceVu0DivVectorXYZ(v, v, v[3]);
                rcbgGuideDrawPlayer(sub, cur, v, rect, rot, alpha);
            }
        }
        gs1[0] = G640_SCISSOR(x0, xe, y0, ye);
        rcbgSetReg(gs1);
    }
    if (idx != -1 && AtelGetGideMapActorInfo(idx, &info)) {
        float *c = g_RcbgGuideMarkerColors;
        dir = info.dir + rot;
        RC_VEC4_COPY(col, c);
        col[3] *= alpha;
        rcPrimTri(col, cur[0], cur[1], 6.0f, dir);
        RC_VEC4_COPY(col, c + 8);
        col[3] *= alpha;
        rcPrimCircleLine(col, cur[0], cur[1], 10.0f);
        if (sub->walkBits != 0) {
            Guide_RevealFog(sub, info.x, info.z);
        }
    }
    gs1[0] = G640_SCISSOR(0, 511, 0, 415);
    rcbgSetReg(gs1);
    rcbgRestoreReg();
    sub->frame++;
}


void rcbgGuideUpdateWalk(struct RcbgGuide *guide, void *mtx, float *pos)
{
    R2Pkt pkt;
    float va[4];
    float vb[4];
    float vc[4];
    float vd[4];
    int vi[4];
    S2Vt *m;
    R2Qw *q;
    R2Qw *next;
    float hi;
    float lo;
    int i;
    int j;
    int in;
    u8 *bits;
    int mask;
    int byte;
    u32 col;
    float neg = -40.0f;
    float step = 40.0f;

    m = Guide_MeshObject(guide);
    va[0] = (m->bounds.min[0] - 2.0f) * 10.0f;
    va[1] = 0.0f;
    va[2] = (m->bounds.max[2] + 2.0f) * 10.0f;
    va[3] = 1.0f;
    rcPacketDataInit(&pkt);
    rcPacketDataOpenAdr(&pkt, g_SgPacketPtr);
    q = pkt.cur;
    q->d.lo = 3 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q++;
    q->d.lo = 0x30000;
    q->d.hi = GS_REG_TEST_1;
    q++;
    q->d.hi = 1;
    q->d.lo = 0;
    q++;
    q->d.lo = 0x31000108;
    q->d.hi = GS_REG_ZBUF_1;
    q++;
    next = q + 1;
    lo = pos[1] + neg;
    hi = pos[3] - neg;
    for (i = 0; i < 0x40; i++) {
        RC_VEC4_COPY(vb, va);
        RC_VEC4_COPY(vc, va);
        vb[2] = vb[2] + neg * (float)i;
        vc[2] = vb[2] + neg;
        sceVu0ApplyMatrix(vd, mtx, vc);
        sceVu0DivVectorXYZ(vd, vd, vd[3]);
        if (hi < vd[1]) {
            continue;
        }
        sceVu0ApplyMatrix(vd, mtx, vb);
        sceVu0DivVectorXYZ(vd, vd, vd[3]);
        if (vd[1] < lo) {
            continue;
        }
        bits = guide->walkBits + i * 8;
        mask = 1;
        byte = *bits++;
        q->d.lo = 0x40 | ((u64)0x40224000 << 32);
        q->d.hi = 0x5555;
        q = next;
        for (j = 0; j < 0x40; j++) {
            col = (byte & mask) ? 0 : 0xFFFFFFFF;
            sceVu0ApplyMatrix(vd, mtx, vb);
            sceVu0DivVectorXYZ(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            sceVu0ApplyMatrix(vd, mtx, vc);
            sceVu0DivVectorXYZ(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            vb[0] += step;
            vc[0] += step;
            sceVu0ApplyMatrix(vd, mtx, vb);
            sceVu0DivVectorXYZ(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            sceVu0ApplyMatrix(vd, mtx, vc);
            sceVu0DivVectorXYZ(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            mask <<= 1;
            if (mask == 0x100) {
                byte = *bits++;
                mask = 1;
            }
        }
        next = q + 1;
    }
    q->d.lo = 2 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q = next;
    q->d.lo = 0x50000;
    q->d.hi = GS_REG_TEST_1;
    q++;
    q->d.lo = 0x31000108 | ((u64)1 << 32);
    q->d.hi = GS_REG_ZBUF_1;
    q++;
    pkt.cur = q;
    rcPacketDataCloseAdr(&pkt);
    rcPacketDataDraw(&pkt);
}

typedef struct GuideOff13 {
    s8 b[13];
} GuideOff13;

extern GuideOff13 g_RcbgGuideRevealFogOfsX;
extern GuideOff13 g_GuideRevealCellOffsetsZ;

void Guide_RevealFog(struct RcbgGuide *guide, float fx, float fz) {
    GuideOff13 ox = g_RcbgGuideRevealFogOfsX;
    GuideOff13 oz = g_GuideRevealCellOffsetsZ;
    float v[4];
    S2Vt *m = Guide_MeshObject(guide);
    int gx, gz, i;

    v[0] = m->bounds.min[0] * 10.0f;
    v[1] = 0.0f;
    v[2] = m->bounds.max[2] * 10.0f;
    v[3] = 1.0f;
    gx = (int)((fx - v[0]) / 40.0f);
    gz = (int)((v[2] - fz) / 40.0f);
    for (i = 0; i < 13; i++) {
        int x = gx + ox.b[i];
        int z;
        int idx;
        x = (x < 0) ? 0 : (x > 63 ? 63 : x);
        z = gz + oz.b[i];
        z = (z < 0) ? 0 : (z > 63 ? 63 : z);
        idx = x + (z << 6);
        guide->walkBits[idx >> 3] |= 1 << (idx & 7);
    }
}

void rcbgGuideGetScreen(void *unused, float *scale, float *pos) {
    *scale = g_GuideSize * (1.0f / 256.0f);
    pos[0] = g_GuidePosX - 256.0f;
    pos[1] = g_GuidePosY - 208.0f;
}

void rcbgGuideSetTarget(struct RcbgGuide *sub, int place) {
    g_GuideTarget = place;
    switch (place) {
    case 0:
        rcbgGuideSetSize(sub, 0x80);
        rcbgGuideSetPos(sub, 0x50, 0x40);
        break;
    case 1:
        rcbgGuideSetSize(sub, 0x80);
        rcbgGuideSetPos(sub, 0x1B0, 0x40);
        break;
    case 2:
        rcbgGuideSetSize(sub, 0x80);
        rcbgGuideSetPos(sub, 0x50, 0x160);
        break;
    case 3:
        rcbgGuideSetSize(sub, 0x80);
        rcbgGuideSetPos(sub, 0x1B0, 0x160);
        break;
    case 4:
        rcbgGuideSetSize(sub, 0x100);
        rcbgGuideSetPos(sub, 0x100, 0xD0);
        break;
    }
}

void rcbgGuideSetSize(struct RcbgGuide *sub, int size) {
    g_GuideSize = size;
}

void rcbgGuideSetPos(struct RcbgGuide *sub, int x, int y) {
    g_GuidePosX = x;
    g_GuidePosY = y;
}

void rcbgGuideSetFlag3(struct RcbgGuide *sub, int on) {
    if (on != 0) {
        g_GuideFlags |= 8;
    } else {
        g_GuideFlags &= ~8U;
    }
}

void rcbgGuideSetDispProg(struct RcbgGuide *sub, int on) {
    if (on != 0) {
        g_GuideFlags |= GUIDE_VISIBLE;
    } else {
        g_GuideFlags &= ~(u32)GUIDE_VISIBLE;
    }
}

void rcbgGuideSetFlag8(struct RcbgGuide *sub, int on) {
    if (on != 0) {
        g_GuideFlags |= GUIDE_DRAW_MODEL;
    } else {
        g_GuideFlags &= ~(u32)GUIDE_DRAW_MODEL;
    }
}

void rcbgGuideSetFlags(struct RcbgGuide *sub, int flags) {
    g_GuideFlags |= flags;
}

void rcbgGuideClearFlags(struct RcbgGuide *sub, int flags) {
    g_GuideFlags &= ~flags;
}

int Guide_HasMeshObject(struct RcbgGuide *sub) {
    return Guide_MeshObject(sub) != 0;
}

S2Vt *Guide_MeshObject(struct RcbgGuide *sub) {
    S2Vt *model = sub->borrowedModel;

    if (model == 0) {
        model = sub->model;
    }
    return model;
}

void rcbgGuideSetLimit(struct RcbgGuide *sub, float height) {
    sub->maxCameraHeight = height;
}

float rcbgGuideGetLimit(struct RcbgGuide *sub) {
    return sub->maxCameraHeight;
}

int rcbgGuideGetFlags(void) {
    return g_GuideFlags;
}

int rcbgGuideGetTarget(void) {
    return g_GuideTarget;
}

#ifndef FFX_PARTIAL_EE
/* rcbgGuideSetTarget preset 3 places the half-size guide at bottom right. */
int g_GuideFlags PAL_DATA("rcbg_guide_flags") = 0x10d;
int g_GuideTarget PAL_DATA("rcbg_guide_target") = 3;
int g_GuideSize PAL_DATA("rcbg_guide_size") = 0x80;
int g_GuidePosX PAL_DATA("rcbg_guide_x") = 0x1b0;
int g_GuidePosY PAL_DATA("rcbg_guide_y") = 0x160;

/* Guide_FadeStep counts the hold and fade intervals independently. */
s32 g_RcbgGuideHoldLimit PAL_DATA("rcbg_guide_hold") = 2;
s32 g_RcbgGuideFadeFrames PAL_DATA("rcbg_guide_fade") = 6;

/* The low two nibbles of the actor flags select RGBA vectors for the
 * symbol and its ring. g_RcbgGuideMarkerColors starts at vector 3. */
float g_RcbgGuideColorTable[16 * 4] PAL_DATA("rcbg_guide_colors") = {
     64,  64,  64, 128,
    192,  80,  80, 128,
     64, 192,  64, 128,
    192, 192,  64, 128,
     64,  64, 192, 128,
    192,  64, 192, 128,
     64, 192, 192, 128,
    192, 192, 192, 128,
    128, 128, 128, 128,
    255, 128, 128, 128,
    128, 255, 128, 128,
    255, 255, 128, 128,
    128, 128, 255, 128,
    255, 128, 255, 128,
    128, 255, 255, 128,
    192, 192, 192, 128,
};
#endif
