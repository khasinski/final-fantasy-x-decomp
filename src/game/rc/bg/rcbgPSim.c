/* tu_154 0x197cf8-0x198860: low; rcbgPSim (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

void func_001A43F8(void *particles);

R2ObjA8 *func_00197CF8(void) {
    R2ObjA8 *p = _rcAlloc(sizeof(R2ObjA8), D_0056DA88, 0x20);

    rcbgPSimInit(p);
    return p;
}

void func_00197D38(R2ObjA8 *sim) {
    rcbgPSimCreate(sim);
    func_0018FC10(sim);
}

void rcbgPSimInit(void *p) {
    R2ObjA8 *o = p;

    func_002EF0D0(o, 0, sizeof(*o));
    o->id = 0x20004;
    o->destroy = func_00197D38;
    o->update = func_00198690;
    o->draw = func_00198730;
}

void rcbgPSimCreate(void *p) {
    R2ObjA8 *sim = p;
    S2Vt *model = sim->model;
    R2Obj1A44 *particles;

    if (model != 0) {
        rcbgModelDelete(model);
        sim->model = 0;
    }
    particles = sim->particles;
    if (particles != 0) {
        func_001A43F8(particles);
        sim->particles = 0;
    }
}

#include "vu0.h"

typedef struct {
    u8 b[8];
} PSimStrideTbl;

extern const PSimStrideTbl D_0056DA98;

void rcbgModelDump(void *dst, void *src, int n, float scale);

void func_00197E10(R2ObjA8 *o, S2Vt *model)
{
    Vec4 *pos;
    R2Obj1A44 *part;
    RcModelHdr *hdr;
    RcfxSpring *spring;
    PSimStrideTbl tbl;
    RcModelPartHdr *p;
    RcfxEdge *edges;
    RcfxEdge *dst;
    s32 *dup;
    int n_edges = 0;
    int n_unique;
    int i, j;
    float *sp_len;
    Vec4 diff;

    o->model = model;
    part = func_001A43B8();
    o->particles = part;
    hdr = model->data;
    func_001A4508(part, hdr->vertexCount);
    pos = o->particles->positions;
    {
        float sc = func_00195688(model);
        RcModelHdr *h = model->data;
        rcbgModelDump(pos, (u8 *)h + h->verticesOffset, hdr->vertexCount, sc);
    }
    spring = func_001A4A38();
    tbl = D_0056DA98;

    p = rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        if (p->type < 4) {
            n_edges += p->count * 3;
        } else {
            n_edges += p->count * 4;
        }
        p = (RcModelPartHdr *)((u8 *)p + (tbl.b[p->type] * p->count + 0x10));
    }

    edges = (RcfxEdge *)_rcAlloc(n_edges * sizeof(*edges), D_0056DA88, 0x7E);
    dst = edges;
    p = rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        u8 *q = (u8 *)(p + 1);
        if (p->type < 4) {
            for (i = 0; i < p->count; i++) {
                GuidePoly *poly = (GuidePoly *)q;
                dst->a = poly->v[0];
                dst->b = poly->v[1];
                dst++;
                dst->a = poly->v[1];
                dst->b = poly->v[2];
                dst++;
                dst->a = poly->v[2];
                dst->b = poly->v[0];
                dst++;
                q += tbl.b[p->type];
            }
        } else {
            for (i = 0; i < p->count; i++) {
                RcQuad *poly = (RcQuad *)q;
                dst->a = poly->v[0];
                dst->b = poly->v[1];
                dst++;
                dst->a = poly->v[1];
                dst->b = poly->v[3];
                dst++;
                dst->a = poly->v[3];
                dst->b = poly->v[2];
                dst++;
                dst->a = poly->v[2];
                dst->b = poly->v[0];
                dst++;
                q += tbl.b[p->type];
            }
        }
        p = (RcModelPartHdr *)q;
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

    func_001A4B60(spring, n_unique);
    pos = o->particles->positions;
    dst = spring->pairs;
    sp_len = spring->rest;
    for (i = 0; i < n_edges; i++) {
        if (dup[i] == 0) {
            int a = edges[i].a;
            int b = edges[i].b;
            Vec4 *pa = &pos[a];
            Vec4 *pb = &pos[b];
            dst->a = a;
            dst->b = b;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vsub.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%2)"
                             :
                             : "r"(pa), "r"(pb), "r"(&diff)
                             : "memory");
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
    rcfxParticleAddForce(o->particles, &spring->base);
    rcfxParticleResetForce(o->particles);
}

void rcbgPSimCreateFromOMD(R2ObjA8 *o, int n, float f) {
    S2Vt *t = rcbgModelNew();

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


void rcbgPSimAddNail(R2ObjA8 *arg0, int which, s32 *indices, int count)
{
    RcfxNail *nail;
    float center[4];
    u32 pos;
    int i;
    float inv;
    int kinv;

    nail = rcfxNailNew();
    pos = (u32)arg0->particles->positions;
    center[0] = center[1] = center[2] = center[3] = 0.0f;
    for (i = 0; i < count; i++) {
        u32 p = (indices[i] << 4) + pos;
        VU0_ADD_XYZ_VF31_INPLACE(center, p);
    }
    inv = 1.0f / (float)count;
    __asm__ volatile("mfc1 %0, %1" : "=r"(kinv) : "f"(inv));
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(center) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(kinv));
    __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(center) : "memory");

    func_001A4F20(nail, count);
    {
        Vec4 *dst = nail->local;
        for (i = 0; i < count; i++) {
            u32 p = (indices[i] << 4) + pos;
            float *c = center;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vsub.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%0)"
                             :
                             : "r"(p), "r"(c)
                             : "memory");
            {
                VU0_COPY_VEC_VF31(&dst[i], ((indices[i] << 4) + pos));
            }
        }
    }
    func_002EEF1C(nail->indices, indices, count * 4);
    if (which != 0) {
        nail->anchor = arg0->anchors[1];
    } else {
        nail->anchor = arg0->anchors[0];
    }
    func_002DD128(nail->anchor);
    {
        float (*m)[4] = nail->anchor;
        m[3][0] = center[0];
        m[3][1] = center[1];
        m[3][2] = center[2];
    }
    rcfxParticleAddForce(arg0->particles, &nail->base);
}

void rcbgPSimAddDamp(R2ObjA8 *o, float f) {
    RcfxDamp *p = rcfxDampNew();

    p->damping = f;
    rcfxParticleAddForce(o->particles, &p->base);
}

extern char D_0056DAA0[];
extern char D_0056DAD0[];

void rcbgPSimAddGravity(R2ObjA8 *o, float *g)
{
    RcfxGravity *p;
    Vec4 *dst;

    func_0018F5E8(D_0056DAA0, o, (double)g[0], (double)g[1], (double)g[2]);
    g[0] = 0.0f;
    g[1] = 1.0f;
    g[2] = -0.1f;
    g[3] = 0.0f;
    func_0018F5E8(D_0056DAD0, (double)g[0], (double)g[1], (double)g[2]);
    p = rcfxGravityNew();
    dst = &p->acceleration;
    VU0_COPY_VEC_VF31(dst, g);
    rcfxParticleAddForce(o->particles, &p->base);
}

void rcbgPSimAddWind(R2ObjA8 *o, const Vec4 *direction, const Vec4 *variation, float windInterval) {
    RcfxWind *p = rcfxWindNew();

    rcfxWindCalc(p, direction, variation, windInterval);
    rcfxParticleAddForce(o->particles, &p->base);
}

void func_00198690(R2ObjA8 *o) {
    S2Vt *part;
    RcModelHdr *d;
    float f;

    if (o->flags & 1) {
        rcfxParticleSetTime(o->particles, o->time);
        o->time += 0.5f;
    }
    part = o->model;
    f = func_00195688(part);
    d = part->data;
    rcbgModelFToS0((u8 *)d + d->verticesOffset, o->particles->positions, d->vertexCount, f);
    if (o->model->update != 0) {
        o->model->update(o->model);
    }
}

void func_00198730(R2ObjA8 *o) {
    if (o->model->draw != 0) {
        o->model->draw(o->model);
    }
}

void func_00198760(void *p, int which, float *v) {
    R2ObjA8 *o = p;
    int done = 0;

    if (which == 0) {
        o->anchors[0][3][0] = v[0];
        o->anchors[0][3][1] = v[1];
        o->anchors[0][3][2] = v[2];
        if (o->anchorSet[0] == 0) {
            if (o->pendingAnchors != 0) {
                o->pendingAnchors--;
                done = o->pendingAnchors == 0;
            }
            o->anchorSet[0] = 1;
        }
    } else {
        o->anchors[1][3][0] = v[0];
        o->anchors[1][3][1] = v[1];
        o->anchors[1][3][2] = v[2];
        if (o->anchorSet[1] == 0) {
            if (o->pendingAnchors != 0) {
                o->pendingAnchors--;
                done = o->pendingAnchors == 0;
            }
            o->anchorSet[1] = 1;
        }
    }
    if (done) {
        func_00198828(o);
    }
}

void func_00198800(R2ObjA8 *o, int which, void *dst) {
    if (which == 0) {
        func_002DD0B0(dst, o->anchors[0][3]);
    } else {
        func_002DD0B0(dst, o->anchors[1][3]);
    }
}

void func_00198820(R2ObjA8 *o, int v) {
    o->pendingAnchors = v;
}

void func_00198828(R2ObjA8 *o) {
    rcfxParticleResetForce(o->particles);
    o->flags |= 1;
}
