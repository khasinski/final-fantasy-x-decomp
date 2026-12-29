/* tu_154 0x197cf8-0x198860: low; rcbgPSim (config/tu_map.tsv) */
/* Mass-spring simulation of a model: every vertex is a particle and every edge a spring. Groups of vertices can be
 * nailed to up to two movable anchors; damping, gravity and wind are optional. Each step writes the particle
 * positions back into the model. The particle program pppDrawMdlPSim in pppYanagi.c creates and steps it, and
 * ms_turn.c moves the two anchors in a battle. The gravity passed in is replaced by a fixed vector. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

void rcfxParticleDelete(void *particles);

R2ObjA8 *rcbgPSimNew(void) {
    R2ObjA8 *p = _rcAlloc(sizeof(R2ObjA8), g_RcbgPSimSrcFileName, 0x20);

    rcbgPSimInit(p);
    return p;
}

void rcbgPSimDelete(R2ObjA8 *sim) {
    rcbgPSimFini(sim);
    _rcFree(sim);
}

void rcbgPSimInit(void *p) {
    R2ObjA8 *o = p;

    memset(o, 0, sizeof(*o));
    o->id = 0x20004;
    o->destroy = rcbgPSimDelete;
    o->update = rcbgPSimProc;
    o->draw = rcbgPSimDraw;
}

void rcbgPSimFini(void *p) {
    R2ObjA8 *sim = p;
    S2Vt *model = sim->model;
    R2Obj1A44 *particles;

    if (model != 0) {
        rcbgModelDelete(model);
        sim->model = 0;
    }
    particles = sim->particles;
    if (particles != 0) {
        rcfxParticleDelete(particles);
        sim->particles = 0;
    }
}

#include "ffx/rc_vu0.h"

typedef struct {
    u8 b[8];
} PSimStrideTbl;

extern const PSimStrideTbl g_RcbgPSimPrimSizes;

void rcbgModelDump(void *dst, void *src, int n, float scale);

void rcbgPSimCreate(R2ObjA8 *o, S2Vt *model)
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
    part = rcfxParticleNew();
    o->particles = part;
    hdr = model->data;
    rcfxParticleSetCnt(part, hdr->vertexCount);
    pos = o->particles->positions;
    {
        float sc = rcbgModelGetScale(model);
        RcModelHdr *h = model->data;
        rcbgModelDump(pos, (u8 *)h + h->verticesOffset, hdr->vertexCount, sc);
    }
    spring = rcfxSpringNew();
    tbl = g_RcbgPSimPrimSizes;

    p = rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        if (p->type < OMD_G4) {
            n_edges += p->count * 3;
        } else {
            n_edges += p->count * 4;
        }
        p = (RcModelPartHdr *)((u8 *)p + (tbl.b[p->type] * p->count + 0x10));
    }

    edges = (RcfxEdge *)_rcAlloc(n_edges * sizeof(*edges), g_RcbgPSimSrcFileName, 0x7E);
    dst = edges;
    p = rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        u8 *q = (u8 *)(p + 1);
        if (p->type < OMD_G4) {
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

    dup = (s32 *)_rcAlloc(n_edges * 4, g_RcbgPSimSrcFileName, 0xAD);
    memset(dup, 0, n_edges * 4);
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

    rcfxSpringSetCnt(spring, n_unique);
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
            RC_VEC3_SUB_SRC_FIRST(&diff, pa, pb);
            *sp_len = rcVec3fLength(&diff);
            dst++;
            sp_len++;
        }
    }

    if (dup != 0) {
        _rcFree(dup);
    }
    if (edges != 0) {
        _rcFree(edges);
    }
    rcfxParticleAddForce(o->particles, &spring->base);
    rcfxParticleResetForce(o->particles);
}

void rcbgPSimCreateFromOMD(R2ObjA8 *o, sptr omd, float f) {
    S2Vt *t = rcbgModelNew();

    rcbgModelCreateFromOMD(t, (void *)omd);
    rcbgModelSetScale(t, f);
    rcbgPSimCreate(o, t);
}

void rcbgPSimClearOMD(void *a) {
    R2ObjA8 *o = a;

    if (o->model != 0) {
        o->model->data = 0;
    }
}


void rcbgPSimAddNail(R2ObjA8 *object, int which, s32 *indices, int count)
{
    RcfxNail *nail;
    float center[4];
    Vec4 *pos;
    int i;
    float inv;
    int kinv;

    nail = rcfxNailNew();
    pos = object->particles->positions;
    center[0] = center[1] = center[2] = center[3] = 0.0f;
    for (i = 0; i < count; i++) {
        rc_vec3_add_to(center, &pos[indices[i]]);
    }
    inv = 1.0f / (float)count;
    RC_VEC3_SCALE(center, center, inv);

    rcfxNailSetCnt(nail, count);
    {
        Vec4 *dst = nail->local;
        for (i = 0; i < count; i++) {
            rc_vec3_sub_from(&pos[indices[i]], center);
            rc_vec4_copy(&dst[i], &pos[indices[i]]);
        }
    }
    memcpy(nail->indices, indices, count * 4);
    if (which != 0) {
        nail->anchor = object->anchors[1];
    } else {
        nail->anchor = object->anchors[0];
    }
    sceVu0UnitMatrix(nail->anchor);
    {
        float (*m)[4] = nail->anchor;
        m[3][0] = center[0];
        m[3][1] = center[1];
        m[3][2] = center[2];
    }
    rcfxParticleAddForce(object->particles, &nail->base);
}

void rcbgPSimAddDamp(R2ObjA8 *o, float f) {
    RcfxDamp *p = rcfxDampNew();

    p->damping = f;
    rcfxParticleAddForce(o->particles, &p->base);
}

extern char g_RcbgPSimAddGravityFmt[];
extern char g_RcbgPSimGravityChangeFmt[];

void rcbgPSimAddGravity(R2ObjA8 *o, float *g)
{
    RcfxGravity *p;
    Vec4 *dst;

    rcPrint(g_RcbgPSimAddGravityFmt, o, (double)g[0], (double)g[1], (double)g[2]);
    g[0] = 0.0f;
    g[1] = 1.0f;
    g[2] = -0.1f;
    g[3] = 0.0f;
    rcPrint(g_RcbgPSimGravityChangeFmt, (double)g[0], (double)g[1], (double)g[2]);
    p = rcfxGravityNew();
    dst = &p->acceleration;
    VU0_COPY_VEC_VF31(dst, g);
    rcfxParticleAddForce(o->particles, &p->base);
}

void rcbgPSimAddWind(R2ObjA8 *o, const Vec4 *direction, const Vec4 *variation, float windInterval) {
    RcfxWind *p = rcfxWindNew();

    rcfxWindSet(p, direction, variation, windInterval);
    rcfxParticleAddForce(o->particles, &p->base);
}

void rcbgPSimProc(R2ObjA8 *o) {
    S2Vt *part;
    RcModelHdr *d;
    float f;

    if (o->flags & 1) {
        rcfxParticleSetTime(o->particles, o->time);
        o->time += 0.5f;
    }
    part = o->model;
    f = rcbgModelGetScale(part);
    d = part->data;
    rcbgModelFToS0((u8 *)d + d->verticesOffset, o->particles->positions, d->vertexCount, f);
    if (o->model->update != 0) {
        o->model->update(o->model);
    }
}

void rcbgPSimDraw(R2ObjA8 *o) {
    if (o->model->draw != 0) {
        o->model->draw(o->model);
    }
}

void rcbgPSimSetPos(void *p, int which, float *v) {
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
        rcbgPSimSetReady(o);
    }
}

void rcbgPSimGetPos(R2ObjA8 *o, int which, void *dst) {
    if (which == 0) {
        sceVu0CopyVector(dst, o->anchors[0][3]);
    } else {
        sceVu0CopyVector(dst, o->anchors[1][3]);
    }
}

void rcbgPSimSetInitCnt(R2ObjA8 *o, int v) {
    o->pendingAnchors = v;
}

void rcbgPSimSetReady(R2ObjA8 *o) {
    rcfxParticleResetForce(o->particles);
    o->flags |= 1;
}
