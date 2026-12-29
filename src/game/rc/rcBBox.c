/* tu_145 0x18ef98-0x18fce0: medium; rcBBox (config/tu_map.tsv) */
/* Basic helpers of the rc module: vector and matrix math, a bounding box of points, and memory functions that call
 * the user heap with file name and line. The box gives the scale for storing a model's vertices as 16-bit numbers,
 * used by the minimap in rcbgGuide.c. The dump functions for textures, RSD and OMD models have no effect, because
 * their print function is empty. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

int rcLog2(int n) {
    int i;

    for (i = 1; i < 16; i++) {
        if ((1 << i) >= n) {
            break;
        }
    }
    return i;
}

void rcVec3fMul(float *d, float *a, float *b) {
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

void rcVec3fApplyMatrix(float *out, float *in, float *m) {
    out[0] = in[0] * m[0] + in[1] * m[4] + in[2] * m[8] + m[12];
    out[1] = in[0] * m[1] + in[1] * m[5] + in[2] * m[9] + m[13];
    out[2] = in[0] * m[2] + in[1] * m[6] + in[2] * m[10] + m[14];
}

float rcVec3fDot(Vec4 *a, Vec4 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float rcVec3fLength(Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void rcVec3fNormalize(Vec4 *v)
{
    float len = rcVec3fLength(v);
    float inv;

    if (len > 0) {
        inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    } else {
        v->x = v->y = v->z = v->w = 0;
    }
}

void rcVec3fLerp(Vec4 *dst, Vec4 *a, Vec4 *b, float t)
{
    dst->x = a->x + (b->x - a->x) * t;
    dst->y = a->y + (b->y - a->y) * t;
    dst->z = a->z + (b->z - a->z) * t;
}

void rcMat4fSetTranslate(float *matrix, float x, float y, float z) {
    matrix[12] = x;
    matrix[13] = y;
    matrix[14] = z;
}

void rcMat4fSetTranslateVec3f(void *o, float *v) {
    rcMat4fSetTranslate(o, v[0], v[1], v[2]);
}

void rcMat4fSetScale(float *m, float x, float y, float z) {
    sceVu0UnitMatrix(m);
    m[0] = x;
    m[5] = y;
    m[10] = z;
}

void rcMat4fSetScaleVec3f(void *o, float *v) {
    rcMat4fSetScale(o, v[0], v[1], v[2]);
}

void *rcBBoxNew(void) {
    void *p = _rcAlloc(0x20, g_RcBBoxSrcFileName, 0x15);

    rcBBoxInit(p);
    return p;
}

void rcBBoxDelete(void *p) {
    _rcFree(p);
}

void rcBBoxInit(RcBBox *o) {
    float a = g_RcBBoxMinInit;
    float b = g_RcBBoxMaxInit;

    o->min[0] = a;
    o->min[1] = a;
    o->min[2] = a;
    o->min[3] = 1.0f;
    o->max[0] = b;
    o->max[1] = b;
    o->max[2] = b;
    o->max[3] = 1.0f;
}

void rcBBoxSet(RcBBox *box, Vec4 *points, int n)
{
    float (*v)[4] = (float (*)[4])points;
    int i;
    int j;

    rcBBoxInit(box);
    for (i = 0; i < n; i++) {
        for (j = 0; j < 3; j++) {
            if (box->min[j] > v[i][j]) {
                box->min[j] = v[i][j];
            }
            if (box->max[j] < v[i][j]) {
                box->max[j] = v[i][j];
            }
        }
    }
}

void rcBBoxGetCenter(float *a, float *out) {
    float *b = a + 4;
    int i;

    for (i = 0; i < 3; i++) {
        out[i] = (a[i] + b[i]) * 0.5f;
    }
}

static __inline__ double rcbbox_fabs(double x) {
    return x < 0.0 ? -x : x;
}

float rcBBoxGetShortConvertScale(RcBBox *box) {
    float *minp = (float *)box;
    float *maxp = minp + 4;
    float maxv = 0.0f;
    int i;

    for (i = 0; i < 3; i++) {
        if ((double)maxv < rcbbox_fabs(minp[i])) {
            maxv = rcbbox_fabs(minp[i]);
        }
        if ((double)maxv < rcbbox_fabs(maxp[i])) {
            maxv = rcbbox_fabs(maxp[i]);
        }
    }
    return maxv / 4000.0f;
}

void rcPrint(char *fmt, ...) {
}

void rcDumpTex0(u64 tex0) {
    rcPrint(g_RcDumpTex0TextureFmt, (int)(tex0 & 0x3FFF), (int)(tex0 >> 14 & 0x3F), (int)(tex0 >> 20 & 0x3F),
                  (int)(tex0 >> 26 & 0xF), (int)(tex0 >> 30 & 0xF), (int)(tex0 >> 34 & 1), (int)(tex0 >> 35 & 3));
    rcPrint(g_RcDumpTex0ClutFmt, (int)(tex0 >> 37 & 0x3FFF), (int)(tex0 >> 51 & 0xF), (int)(tex0 >> 55 & 1),
                  (int)(tex0 >> 56 & 0x1F), (int)(tex0 >> 61 & 7));
}

void rcdtRsdDump(Rsd *rsd) {
    int i;
    RsdPoly *p;

    rcPrint(g_RcdtRsdDumpBeginMsg);
    rcPrint(g_RcdtRsdDumpVertexCountFmt, rsd->nvert);
    for (i = 0; i < rsd->nvert; i++) {
        rcPrint(g_RcdtRsdDumpVectorFmt, i, rsd->vert[i][0], rsd->vert[i][1], rsd->vert[i][2]);
    }
    rcPrint(g_RcdtRsdDumpNormalCountFmt, rsd->nnorm);
    for (i = 0; i < rsd->nnorm; i++) {
        rcPrint(g_RcdtRsdDumpVectorFmt, i, rsd->norm[i][0], rsd->norm[i][1], rsd->norm[i][2]);
    }
    rcPrint(g_RcdtRsdDumpPolygonCountFmt, rsd->npoly);
    p = rsd->poly;
    for (i = 0; i < rsd->npoly; i++, p++) {
        rcPrint(g_RcdtRsdDumpPolygonFmt, i, p->type, p->v[0], p->v[1], p->v[2], p->v[3], p->w24);
    }
    rcPrint(g_RcdtRsdDumpEndMsg);
}

void rcbgOmdDump(OmdH *h) {
    OmdPrimSize size = g_RcbgOmdPrimSizes; /* an initialised local array in the original; its initializer is in the existing rodata */
    OmdPrimName type = g_RcbgOmdPrimTypeNames; /* same */
    OmdPrimH *p = h->prim;
    u8 *data;

    rcPrint(g_RcbgOmdDumpHeaderMsg);
    rcPrint(g_RcbgOmdDumpFlagFmt, h->flag);
    rcPrint(g_RcbgOmdDumpAddrsFmt, h->pa, h->va, h->na);
    rcPrint(g_RcbgOmdDumpCountsFmt, h->pc, h->vc, h->nc);
    rcPrint(g_RcbgOmdDumpAlphaFmt, h->blend.bytes.alpha, h->blend.bytes.alphafix);
    rcPrint(g_RcbgOmdDumpReservedFmt, h->res[0], h->res[1]);
    rcPrint(g_RcbgOmdDumpVnaFmt, h->vna);
    while (p->flag != -1) {
        rcPrint(g_RcbgOmdDumpPrimHeaderMsg);
        rcPrint(g_RcbgOmdDumpPrimTypeFmt, p->flag, type.name[p->ptype]);
        rcPrint(g_RcbgOmdDumpPrimCountFmt, p->pc);
        rcPrint(g_RcbgOmdDumpPrimTexFmt, p->tno, p->timposx);
        rcPrint(g_RcbgOmdDumpReservedFmt, p->res[0], p->res[1]);
        rcPrint(g_RcbgOmdDumpPrimTex0Fmt, p->tex0.words[0], p->tex0.words[1]);
        data = (u8 *)(p + 1); /* primitive data follows the header */
        p = (OmdPrimH *)(data + size.size[p->ptype] * p->pc);
    }
    rcPrint(g_RcbgOmdDumpEndMsg);
}

void func_0018FB10(void) {
}

void func_0018FB18(void) {
}

void rcBBoxDumpFileOpen(char *name) {
    if (g_RcBBoxDumpFile == 0) {
        g_RcBBoxDumpFile = fopen(name, g_RcFopenModeWriteText);
    }
}

void rcBBoxDumpFileClose(void) {
    if (g_RcBBoxDumpFile != 0) {
        fclose(g_RcBBoxDumpFile);
        g_RcBBoxDumpFile = 0;
    }
}

void *_rcAlloc(int size, const char *file, int line) {
    return user_malloc(size, MEM_OWNER_YANA, file, line);
}

void *_rcCalloc(int n, int size, const char *file, int line) {
    int total = n * size;
    void *p = user_malloc(total, MEM_OWNER_YANA, file, line);

    memset(p, 0, total);
    return p;
}

void _rcFree(void *p) {
    user_free(p, MEM_OWNER_YANA);
}

void *_rcRealloc(void *p, int size, const char *file, int line)
{
    void *q;
    int old;
    int n;

    if (p != 0) {
        old = Sg_MemGetSize(p);
        if (size != old) {
            n = size < old ? size : old;
            q = user_malloc(size, MEM_OWNER_YANA, file, line);
            memcpy(q, p, n);
            user_free(p, MEM_OWNER_YANA);
            return q;
        }
        q = p;
    } else {
        q = _rcAlloc(size, file, line);
    }
    return q;
}
