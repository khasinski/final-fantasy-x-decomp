/* tu_154 0x197cf8-0x198860: low; rcbgPSim (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/t2.h"

void *func_00197CF8(void) {
    void *p = _rcAlloc(0xB0, D_0056DA88, 0x20);

    rcbgPSimInit(p);
    return p;
}

void func_00197D38(int a) {
    rcbgPSimCreate((void *)a); /* DEBT(TYPE): header declares an int parameter */
    func_0018FC10((void *)a);
}

void rcbgPSimInit(void *p) {
    R2Vt2 *o = p;

    func_002EF0D0(o, 0, 0xB0);
    o->id = 0x20004;
    o->p4 = func_00197D38;
    o->p8 = func_00198690;
    o->pC = func_00198730;
}

/* DEBT(CAST) */
void rcbgPSimCreate(void *p) {
    s32 temp_4_2;
    void *temp_4;

    temp_4 = (*(void **)((u8 *)(p) + (0x14)));
    if (temp_4 != 0) {
        rcbgModelDelete(temp_4);
        (*(void **)((u8 *)(p) + (0x14))) = 0;
    }
    temp_4_2 = (*(s32 *)((u8 *)(p) + (0x18)));
    if (temp_4_2 != 0) {
        func_001A43F8(temp_4_2);
        (*(s32 *)((u8 *)(p) + (0x18))) = 0;
    }
}

#include "vu0.h"

typedef struct {
    u8 b[8];
} PSimStrideTbl;

extern const PSimStrideTbl D_0056DA98;

typedef struct {
    u8 pad00[0x8];
    s32 vert_off;
    u8 pad0C[0x6];
    s16 num_verts;
} PSimModelHdr;

typedef struct {
    u8 pad00[0x14];
    PSimModelHdr *hdr;
} PSimModel;

typedef struct {
    u8 pad00[0x18];
    Vec4 *pos;
} PSimPart;

typedef struct {
    u8 pad00[0x14];
    PSimModel *model;
    PSimPart *part;
} PSimObj;

typedef struct {
    u8 b00;
    s8 type;
    s16 count;
} PSimPrimHdr;

typedef struct {
    s32 a;
    s32 b;
} PSimEdge;

typedef struct {
    u8 pad00[0x20];
    PSimEdge *idx;
    float *len;
} PSimSpring;

void *func_001A43B8(void);
void func_001A4508(void *o, int n);
void rcbgModelDump(void *dst, void *src, int n, float scale);
void *func_001A4A38(void);
void *rcbgModelGetPrimHeader(void *o, int n);
extern void _psim_spring_alloc(void *s, int n) __asm__("func_001A4B60");

void func_00197E10(void *arg0, void *arg1)
{
    PSimObj *o = (PSimObj *)arg0;
    PSimModel *model = (PSimModel *)arg1;
    PSimPart *part;
    PSimModelHdr *hdr;
    PSimSpring *spring;
    PSimStrideTbl tbl;
    PSimPrimHdr *p;
    PSimEdge *edges;
    PSimEdge *dst;
    s32 *dup;
    int n_edges = 0;
    int n_unique;
    int i, j;
    register Vec4 *pos __asm__("$22"); /* DEBT(FAKE): register pin steers s5/s6 allocation */
    float *sp_len;
    Vec4 diff;

    o->model = model;
    part = (PSimPart *)func_001A43B8();
    o->part = part;
    hdr = model->hdr;
    func_001A4508(part, hdr->num_verts);
    pos = o->part->pos;
    {
        float sc = func_00195688(model);
        PSimModelHdr *h = model->hdr;
        rcbgModelDump(pos, (u8 *)h + h->vert_off, hdr->num_verts, sc);
    }
    spring = (PSimSpring *)func_001A4A38();
    tbl = D_0056DA98;

    p = (PSimPrimHdr *)rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        if (p->type < 4) {
            n_edges += p->count * 3;
        } else {
            n_edges += p->count * 4;
        }
        p = (PSimPrimHdr *)((u8 *)p + (tbl.b[p->type] * p->count + 0x10));
    }

    edges = (PSimEdge *)_rcAlloc(n_edges * 8, D_0056DA88, 0x7E);
    dst = edges;
    p = (PSimPrimHdr *)rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        u8 *q = (u8 *)p + 0x10;
        if (p->type < 4) {
            for (i = 0; i < p->count; i++) {
                dst->a = *(u16 *)(q + 0xC);
                dst->b = *(u16 *)(q + 0xE);
                dst++;
                dst->a = *(u16 *)(q + 0xE);
                dst->b = *(u16 *)(q + 0x10);
                dst++;
                dst->a = *(u16 *)(q + 0x10);
                dst->b = *(u16 *)(q + 0xC);
                dst++;
                q += tbl.b[p->type];
            }
        } else {
            for (i = 0; i < p->count; i++) {
                dst->a = *(u16 *)(q + 0x10);
                dst->b = *(u16 *)(q + 0x12);
                dst++;
                dst->a = *(u16 *)(q + 0x12);
                dst->b = *(u16 *)(q + 0x16);
                dst++;
                dst->a = *(u16 *)(q + 0x16);
                dst->b = *(u16 *)(q + 0x14);
                dst++;
                dst->a = *(u16 *)(q + 0x14);
                dst->b = *(u16 *)(q + 0x10);
                dst++;
                q += tbl.b[p->type];
            }
        }
        p = (PSimPrimHdr *)q;
    }

    dup = (s32 *)_rcAlloc(n_edges * 4, D_0056DA88, 0xAD);
    func_002EF0D0(dup, 0, n_edges * 4);
    for (i = 0; i < n_edges - 1; i++) {
        for (j = i + 1; j < n_edges; j++) {
            if ((edges[j].a == edges[i].a || edges[j].a == edges[i].b) &&
                (edges[j].b == edges[i].a || edges[j].b == edges[i].b)) {
                dup[j] = 1;
                break;
            }
        }
    }

    n_unique = 0;
    for (i = 0; i < n_edges; i++) {
        if (dup[i] == 0) {
            n_unique++;
        }
    }

    _psim_spring_alloc(spring, n_unique);
    pos = o->part->pos;
    dst = spring->idx;
    sp_len = spring->len;
    for (i = 0; i < n_edges; i++) {
        if (dup[i] == 0) {
            register int a __asm__("$3") = edges[i].a;
            register int b __asm__("$5") = edges[i].b;
            register Vec4 *pa __asm__("$4") = &pos[a];
            register Vec4 *pb __asm__("$2") = &pos[b];
            dst->a = a;
            dst->b = b;
            VU0_LQC2_INPUTS(31, pa, pb, pa);
            VU0_LQC2(30, 0, pb);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, &diff);
            *sp_len = rcVec3fLength(&diff);
            dst++;
            sp_len++;
        }
    }

    if (dup != 0) {
        func_0018FC10(dup);
    }
    if (edges != 0) {
        func_0018FC10(edges);
    }
    rcfxParticleAddForce(o->part, spring);
    rcfxParticleResetForce((struct R2Obj1A44 *)o->part);
}

void rcbgPSimCreateFromOMD(void *o, int n, float f) {
    void *t = rcbgModelNew();

    rcbgModelCreateFromOMD(t, n);
    rcbgModelSetScale(t, f);
    func_00197E10(o, t);
}

void func_00198318(void *a) {
    Q3Link *n = a;

    if (n->link14 != 0) {
        n->link14->link14 = 0;
    }
}

#include "vu0.h"

extern void _nail_set_count(void *, int) __asm__("func_001A4F20");

void rcbgPSimAddNail(void *arg0, int which, s32 *indices, int count)
{
    u8 *o = (u8 *)arg0;
    u8 *nail;
    float center[4];
    u32 pos;
    register int i __asm__("$5");
    int j;
    float inv;
    int kinv;

    nail = (u8 *)rcfxNailNew();
    pos = *(u32 *)(*(u8 **)(o + 0x18) + 0x18);
    center[0] = center[1] = center[2] = center[3] = 0.0f;
    for (i = 0; i < count; i++) {
        u32 p = (indices[i] << 4) + pos;
        VU0_LQC2(31, 0, center);
        VU0_LQC2(30, 0, p);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, center);
    }
    inv = 1.0f / (float)count;
    MIPS_MFC1(kinv, inv);
    VU0_LQC2(31, 0, center);
    VU0_QMTC2_NI(30, kinv);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, center);

    _nail_set_count(nail, count);
    {
        R2Vec4 *dst = *(R2Vec4 **)(nail + 0x24);
        for (j = 0; j < count; j++) {
            register u32 p __asm__("$2") = (indices[j] << 4) + pos;
            float *c = center;
            VU0_LQC2(31, 0, p);
            VU0_LQC2(30, 0, c);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, p);
            {
                register u32 p2 __asm__("$3") = (indices[j] << 4) + pos;
                VU0_LQC2(31, 0, p2);
                VU0_SQC2(31, 0, &dst[j]);
            }
        }
    }
    func_002EEF1C(*(void **)(nail + 0x20), indices, count * 4);
    if (which != 0) {
        *(void **)(nail + 0x34) = o + 0x60;
    } else {
        *(void **)(nail + 0x34) = o + 0x20;
    }
    func_002DD128(*(void **)(nail + 0x34));
    {
        float *m = *(float **)(nail + 0x34);
        m[12] = center[0];
        m[13] = center[1];
        m[14] = center[2];
    }
    rcfxParticleAddForce(*(void **)(o + 0x18), nail);
}

void rcbgPSimAddDamp(R2Obj18 *o, float f) {
    R2F1C *p = rcfxDampNew();

    p->f1C = f;
    rcfxParticleAddForce(o->f18, p);
}

extern char D_0056DAA0[];
extern char D_0056DAD0[];

void rcbgPSimAddGravity(R2Obj18 *o, float *g)
{
    void *p;
    register u8 *dst;

    func_0018F5E8(D_0056DAA0, o, (double)g[0], (double)g[1], (double)g[2]);
    g[0] = 0.0f;
    g[1] = 1.0f;
    g[2] = -0.1f;
    g[3] = 0.0f;
    func_0018F5E8(D_0056DAD0, (double)g[0], (double)g[1], (double)g[2]);
    p = rcfxGravityNew();
    dst = (u8 *)p + 0x20;
    __asm__("" : "+r"(dst));
    VU0_LQC2(31, 0, g);
    VU0_SQC2(31, 0, dst);
    rcfxParticleAddForce(o->f18, p);
}

void rcbgPSimAddWind(R2Obj18 *o, const Vec4 *direction, const Vec4 *variation, float strength) {
    void *p = rcfxWindNew();

    rcfxWindCalc(p, direction, variation, strength);
    rcfxParticleAddForce(o->f18, p);
}

void func_00198690(R2ObjA8 *o) {
    V2Part *part;
    V2PartData *d;
    float f;

    if (o->w10 & 1) {
        rcfxParticleSetTime(o->p18, o->fAC);
        o->fAC += 0.5f;
    }
    part = o->p14;
    f = func_00195688(part);
    d = part->data;
    rcbgModelFToS0((u8 *)d + d->off8, o->p18->p18, d->count, f);
    if (o->p14->update != 0) {
        o->p14->update(o->p14);
    }
}

void func_00198730(R2ObjA8 *o) {
    if (o->p14->draw != 0) {
        o->p14->draw(o->p14);
    }
}

void func_00198760(void *p, int which, float *v) {
    R2ObjA8 *o = p;
    int done = 0;

    if (which == 0) {
        o->v50[0] = v[0];
        o->v50[1] = v[1];
        o->v50[2] = v[2];
        if (o->setA0 == 0) {
            if (o->wA8 != 0) {
                o->wA8--;
                done = o->wA8 == 0;
            }
            o->setA0 = 1;
        }
    } else {
        o->v90[0] = v[0];
        o->v90[1] = v[1];
        o->v90[2] = v[2];
        if (o->setA4 == 0) {
            if (o->wA8 != 0) {
                o->wA8--;
                done = o->wA8 == 0;
            }
            o->setA4 = 1;
        }
    }
    if (done) {
        func_00198828(o);
    }
}

void func_00198800(R2ObjA8 *o, int which, void *dst) {
    if (which == 0) {
        func_002DD0B0(dst, o->v50);
    } else {
        func_002DD0B0(dst, o->v90);
    }
}

void func_00198820(R2ObjA8 *o, int v) {
    o->wA8 = v;
}

void func_00198828(R2ObjA8 *o) {
    rcfxParticleResetForce(o->p18);
    o->w10 |= 1;
}
