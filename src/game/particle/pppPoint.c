/* tu_291 0x26b218-0x26bde0: low; unk_26B218 (config/tu_map.tsv) */
/* Particle programs that work with the points of a model. Three of them spawn new particles in bursts on a group of
 * points, in order or at random, and hand over the point in world space, in local space, or only its index; another
 * looks up the world position of such an index. The last ones blend the points of two models into a new list, which
 * then replaces the object's own points. */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_key.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_light.h"

typedef struct P26B218Key {
    int w0;
    u32 id;
    int w8;
    s16 grp;
} P26B218Key;

void pppPointGroupPickWorld(ScriptWork *base, P26B218Key *k, T6_PrEnt *ctx)
{
    T6_LtGrp *grp;
    T6_LtPt *pt;
    R6Vec3 *dst;
    u16 *idxp;
    Vec4 v;

    if (k->id != 0xFFFFFFFF && k->grp >= 0) {
        idxp = SLOT_WORK(u16, base, ctx, 0);
        grp = &g_PppCurrentHeapMgr->grp[k->grp];
        pt = &DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts)[DISC_PTR(u16, grp->idx)[*idxp]];
        dst = SLOT_WORK(R6Vec3, base, ctx, 1);
        v.x = pt->x;
        v.y = pt->y;
        v.z = pt->z;
        v.w = 1.0f;
        sceVu0ApplyMatrix(&v, base->user->matrix, &v);
        dst->x = v.x;
        dst->y = v.y;
        dst->z = v.z;
    }
}

void pppPointSpawnWorldInit(ScriptWork *base, T6_PrEnt *ctx) {
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);

    w->delay = w->index = 0;
}

void pppPointSpawnWorldOne(ScriptWork *base, EvPointSpawn *ev, T6_LtPt *pt)
{
    T6_PrCls *e;
    ScriptWork *m;
    R6Vec3 *dst;
    Vec4 v;

    if (ev->destination.classIndex != SCRIPT_CLASS_NONE) {
        e = SCRIPT_WORK_CLASS(&ev->destination);
        if (e == 0) {
            m = 0;
        } else {
            m = pppCreatePObject(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        v.x = pt->x;
        v.y = pt->y;
        v.z = pt->z;
        v.w = 1.0f;
        sceVu0ApplyMatrix(&v, base->matrix, &v);
        dst = SCRIPT_WORK_FIELD(m, &ev->destination);
        dst->x = v.x;
        dst->y = v.y;
        dst->z = v.z;
    }
}

void pppPointSpawnWorldStep(ScriptWork *base, EvPointSpawn *ev, T6_PrEnt *ctx)
{
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);
    T6_LtGrp *grp;
    T6_LtPt *pts;
    T6_LtPt pt;
    int i;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (ev->groupIndex < 0) {
        return;
    }
    if (w->delay == 0) {
        grp = &g_PppCurrentHeapMgr->grp[ev->groupIndex];
        pts = base->pts;
        if (pts == 0) {
            pts = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts);
        }
        i = ev->burst.count;
        switch (ev->burst.randomOrder) {
        case 0:
            while (i-- != 0) {
                if (w->index >= grp->n) {
                    w->index = 0;
                }
                pt = pts[DISC_PTR(u16, grp->idx)[w->index++]];
                pppPointSpawnWorldOne(base, ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                pt = pts[DISC_PTR(u16, grp->idx)[(int)(particleKeyRandom() * (float)grp->n)]];
                pppPointSpawnWorldOne(base, ev, &pt);
            }
            break;
        }
        w->delay = ev->burst.gate.interval;
    }
    w->delay--;
}

void pppEmptyStep1(void) {
}

void pppEmptyStep2(void) {
}

void pppPointSpawnLocalInit(ScriptWork *base, T6_PrEnt *ctx) {
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);

    w->delay = w->index = 0;
}

void pppPointSpawnLocalOne(ScriptWork *base, EvPointSpawn *ev, const T6_LtPt *point)
{
    ScriptWork *child;
    T6_PrCls *entry;
    R6Vec3 *dst;

    if (ev->destination.classIndex != SCRIPT_CLASS_NONE) {
        entry = SCRIPT_WORK_CLASS(&ev->destination);
        if (entry == 0) {
            child = 0;
        } else {
            child = pppCreatePObject(ppvMng, entry);
            if (child == 0) {
                return;
            }
            child->user = base;
        }
        dst = SCRIPT_WORK_FIELD(child, &ev->destination);
        dst->x = point->x;
        dst->y = point->y;
        dst->z = point->z;
    }
}

void pppPointSpawnLocalStep(ScriptWork *base, EvPointSpawn *ev, T6_PrEnt *ctx)
{
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);
    T6_LtGrp *grp;
    T6_LtPt *pts;
    T6_LtPt pt;
    int i;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (ev->groupIndex < 0) {
        return;
    }
    if (w->delay == 0) {
        grp = &g_PppCurrentHeapMgr->grp[ev->groupIndex];
        pts = base->pts;
        if (pts == 0) {
            pts = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts);
        }
        i = ev->burst.count;
        switch (ev->burst.randomOrder) {
        case 0:
            while (i-- != 0) {
                if (w->index >= grp->n) {
                    w->index = 0;
                }
                pt = pts[DISC_PTR(u16, grp->idx)[w->index++]];
                pppPointSpawnLocalOne(base, ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                pt = pts[DISC_PTR(u16, grp->idx)[(int)(particleKeyRandom() * (float)grp->n)]];
                pppPointSpawnLocalOne(base, ev, &pt);
            }
            break;
        }
        w->delay = ev->burst.gate.interval;
    }
    w->delay--;
}

void pppPointSpawnIndexInit(ScriptWork *base, T6_PrEnt *ctx) {
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);

    w->delay = w->index = 0;
}

void pppPointSpawnIndexOne(ScriptWork *base, EvPointSpawn *ev, u16 pointIndex)
{
    u16 *destination;
    T6_PrCls *e;
    ScriptWork *m;

    if (ev->destination.classIndex != SCRIPT_CLASS_NONE) {
        e = SCRIPT_WORK_CLASS(&ev->destination);
        if (e == 0) {
            m = 0;
        } else {
            m = pppCreatePObject(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        destination = SCRIPT_WORK_FIELD(m, &ev->destination);
        *destination = pointIndex;
    }
}

void pppPointSpawnIndexStep(ScriptWork *base, EvPointSpawn *ev, T6_PrEnt *ctx)
{
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);
    T6_LtGrp *grp;
    int i;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (ev->groupIndex < 0) {
        return;
    }
    if (w->delay == 0) {
        grp = &g_PppCurrentHeapMgr->grp[ev->groupIndex];
        i = ev->burst.count;
        switch (ev->burst.randomOrder) {
        case 0:
            while (i-- != 0) {
                if (w->index >= grp->n) {
                    w->index = 0;
                }
                pppPointSpawnIndexOne(base, ev, w->index++);
            }
            break;
        case 1:
            while (i-- != 0) {
                u16 r = (int)(particleKeyRandom() * (float)grp->n);
                pppPointSpawnIndexOne(base, ev, r);
            }
            break;
        }
        w->delay = ev->burst.gate.interval;
    }
    w->delay--;
}

/* Morph between two s16 point lists: out[i] = a[i] + (b[i] - a[i]) * t, one inline VU0 block per point. */
typedef struct PointMorphKey {
    s32 frameTime;
    u32 resourceA, resourceB;
    float weight, speed, acceleration;
} PointMorphKey;

typedef struct PointMorphWork {
    float weight, speed, acceleration;
    T6_LtPt *points;
} PointMorphWork;

void pppPointMorphStep(ScriptWork *base, PointMorphKey *k, T6_PrEnt *ctx)
{
    PointMorphWork *w = SLOT_WORK(PointMorphWork, base, ctx, 0);
    T6_LtPt *a;
    T6_LtPt *b;
    T6_LtPt *dst;
    T6_LtPt *out;
    int n;
    float t;

    if (g_pppUpdatePaused == 0) {
        w->speed += w->acceleration;
        w->weight += w->speed;
        if (k->frameTime == base->frameTime) {
            w->weight += k->weight;
            w->speed += k->speed;
            w->acceleration += k->acceleration;
        }
    }
    if (k->resourceA == 0xFFFF && k->resourceB == 0xFFFF) {
        return;
    }
    a = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[k->resourceA].pts);
    b = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[k->resourceB].pts);
    n = g_PppCurrentHeapMgr->res[k->resourceA].pointCount;
    t = w->weight;
    dst = w->points;
    if (dst == 0) {
        T6_LtPt *p = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, n << 3);
        w->points = p;
        if (p == 0) {
            return;
        }
        dst = p;
    }
    out = dst;
    vu0_morph_weight(t);
    while (n-- != 0) {
        VU0_MORPH_S16_POINT(out, a, b);
    }
    base->pts = dst;
}


void pppPointMorphReset(ScriptWork *base, T6_PrEnt *ctx)
{
    R6Vec3 *w = SLOT_WORK(R6Vec3, base, ctx, 0);

    w->x = w->y = w->z = 0.0f;
}

void pppPointMorphInit(ScriptWork *base, T6_PrEnt *ctx)
{
    PointMorphWork *w = SLOT_WORK(PointMorphWork, base, ctx, 0);

    w->weight = w->speed = w->acceleration = 0.0f;
    w->points = 0;
}

void pppPointMorphFree(ScriptWork *base, T6_PrEnt *ctx) {
    PointMorphWork *w = SLOT_WORK(PointMorphWork, base, ctx, 0);

    if (w->points != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->points);
        w->points = 0;
    }
}
