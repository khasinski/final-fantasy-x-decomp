/* tu_300 0x2781c8-0x278c40: medium; unk_2781C8 (config/tu_map.tsv) */
/* Particle callbacks that place point lights in the scene. The light is put at the position of the particle, at every
 * vertex of a model, or at every vertex of a vertex group; two variants also scale the vertices. Color comes from the
 * particle, radius and attenuation from the key. pppFpLoop resets the light count before the field particles run, and
 * pppFpPointLightProc then makes room for more lights and switches off the unused ones. */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

/* DEBT(TYPE): The original caller promotes size to double in a GPR. The callee reads f12. */

void pppFpPointLightCon(void) {
}

void pppFpPointLightCon2(void) {
}

void pppFpPointLight(ScriptWork *base, PointLightKey *k, T6_PrEnt *ctx)
{
    PointLightColor *color = SLOT_WORK(PointLightColor, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    ParticleModelMatrix *cam = g_pppWorldMatrix;
    float size;
    float x;
    float y;
    float z;
    int sc;
    int r;
    int g;
    int b;

    sc = (s16)color->a >> 7;
    r = color->r * sc >> 14;
    g = color->g * sc >> 14;
    b = color->b * sc >> 14;
    x = pos[0] + cam->x;
    y = pos[1] + cam->y;
    z = pos[2] + cam->z;
    if (g_pppFpPointLightNext < g_pppFpPointLightMax) {
        Sg_PLightDefine(g_pppFpPointLightNext, x, y, z, k->radius, r, g, b, k->light);
        size = k->attenuation;
        if (size == 0.0f) {
            size = 2.0f;
        }
        EE_PROTO(void (*)(int, double), Sg_PLightSetAttenuation)(g_pppFpPointLightNext, fptodp(size)); /* called without a prototype: the float goes as a double, here and below */
    }
    g_pppFpPointLightMask |= 1 << k->light;
    g_pppFpPointLightNext++;
}

void pppFpPointLightModelCon(void) {
}

void pppFpPointLightModelCon2(void) {
}

void pppFpPointLightModel(ScriptWork *base, PointLightKey *k, T6_PrEnt *ctx)
{
    PointLightColor *color = SLOT_WORK(PointLightColor, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    ParticleModelMatrix *cam;
    OmdH *shape;
    T6_LtPt *pt;
    float size;
    float x;
    float y;
    float z;
    float px;
    float py;
    float pz;
    int sc;
    int r;
    int g;
    int b;
    int i;

    if (k->modelId != 0xFFFF) {
        cam = g_pppWorldMatrix;
        sc = (s16)color->a >> 7;
        r = color->r * sc >> 14;
        g = color->g * sc >> 14;
        b = color->b * sc >> 14;
        size = k->attenuation;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        shape = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->modelId].shape);
        if (size == 0.0f) {
            size = 2.0f;
        }
        pt = omdVertices(shape);
        for (i = 0; i < shape->vc; i++, pt++) {
            px = pt->x + x;
            py = pt->y + y;
            pz = pt->z + z;
            if (g_pppFpPointLightNext < g_pppFpPointLightMax) {
                Sg_PLightDefine(g_pppFpPointLightNext, px, py, pz, k->radius, r, g, b, k->light);
                EE_PROTO(void (*)(int, double), Sg_PLightSetAttenuation)(g_pppFpPointLightNext, fptodp(size));
            }
            g_pppFpPointLightNext++;
        }
        g_pppFpPointLightMask |= 1 << k->light;
    }
}

void pppFpPointLightModelSclCon(void) {
}

void pppFpPointLightModelSclCon2(void) {
}

void pppFpPointLightModelScl(ScriptWork *base, PointLightKey *k, T6_PrEnt *ctx)
{
    PointLightColor *color = SLOT_WORK(PointLightColor, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    float *scl = SLOT_WORK(float, base, ctx, 3);
    ParticleModelMatrix *cam;
    OmdH *shape;
    T6_LtPt *pt;
    float size;
    float x;
    float y;
    float z;
    float px;
    float py;
    float pz;
    int sc;
    int r;
    int g;
    int b;
    int i;

    if (k->modelId != 0xFFFF) {
        cam = g_pppWorldMatrix;
        sc = (s16)color->a >> 7;
        r = color->r * sc >> 14;
        g = color->g * sc >> 14;
        b = color->b * sc >> 14;
        size = k->attenuation;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        shape = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->modelId].shape);
        if (size == 0.0f) {
            size = 2.0f;
        }
        pt = omdVertices(shape);
        for (i = 0; i < shape->vc; i++, pt++) {
            px = pt->x * scl[0] + x;
            py = pt->y * scl[1] + y;
            pz = pt->z * scl[2] + z;
            if (g_pppFpPointLightNext < g_pppFpPointLightMax) {
                Sg_PLightDefine(g_pppFpPointLightNext, px, py, pz, k->radius, r, g, b, k->light);
                EE_PROTO(void (*)(int, double), Sg_PLightSetAttenuation)(g_pppFpPointLightNext, fptodp(size));
            }
            g_pppFpPointLightNext++;
        }
        g_pppFpPointLightMask |= 1 << k->light;
    }
}

void pppFpPointLightVsfCon(void) {
}

void pppFpPointLightVsfCon2(void) {
}

void pppFpPointLightVsf(ScriptWork *base, PointLightGroupKey *k, T6_PrEnt *ctx)
{
    PointLightColor *color = SLOT_WORK(PointLightColor, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    T6_LtGrp *grp = &g_PppCurrentHeapMgr->grp[k->grp];
    ParticleModelMatrix *cam;
    T6_LtPt *pts;
    T6_LtPt *pt;
    float size;
    float x;
    float y;
    float z;
    float px;
    float py;
    float pz;
    int sc;
    int r;
    int g;
    int b;
    int i;

    if (grp != 0) {
        pts = base->pts;
        if (pts == 0) {
            pts = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts);
        }
        cam = g_pppWorldMatrix;
        sc = (s16)color->a >> 7;
        r = color->r * sc >> 14;
        g = color->g * sc >> 14;
        b = color->b * sc >> 14;
        size = k->attenuation;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        if (size == 0.0f) {
            size = 2.0f;
        }
        for (i = 0; i < grp->n; i++) {
            pt = &pts[DISC_PTR(u16, grp->idx)[i]];
            px = pt->x + x;
            py = pt->y + y;
            pz = pt->z + z;
            if (g_pppFpPointLightNext < g_pppFpPointLightMax) {
                Sg_PLightDefine(g_pppFpPointLightNext, px, py, pz, k->radius, r, g, b, k->light);
                EE_PROTO(void (*)(int, double), Sg_PLightSetAttenuation)(g_pppFpPointLightNext, fptodp(size));
            }
            g_pppFpPointLightNext++;
        }
        g_pppFpPointLightMask |= 1 << k->light;
    }
}

void pppFpPointLightVsfSclCon(void) {
}

void pppFpPointLightVsfSclCon2(void) {
}

void pppFpPointLightVsfScl(ScriptWork *base, PointLightGroupKey *k, T6_PrEnt *ctx)
{
    PointLightColor *color = SLOT_WORK(PointLightColor, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    float *scl = SLOT_WORK(float, base, ctx, 3);
    T6_LtGrp *grp = &g_PppCurrentHeapMgr->grp[k->grp];
    ParticleModelMatrix *cam;
    T6_LtPt *pts;
    T6_LtPt *pt;
    float size;
    float x;
    float y;
    float z;
    float px;
    float py;
    float pz;
    int sc;
    int r;
    int g;
    int b;
    int i;

    if (grp != 0) {
        pts = base->pts;
        if (pts == 0) {
            pts = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts);
        }
        cam = g_pppWorldMatrix;
        sc = (s16)color->a >> 7;
        r = color->r * sc >> 14;
        g = color->g * sc >> 14;
        b = color->b * sc >> 14;
        size = k->attenuation;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        if (size == 0.0f) {
            size = 2.0f;
        }
        for (i = 0; i < grp->n; i++) {
            pt = &pts[DISC_PTR(u16, grp->idx)[i]];
            px = pt->x * scl[0] + x;
            py = pt->y * scl[1] + y;
            pz = pt->z * scl[2] + z;
            if (g_pppFpPointLightNext < g_pppFpPointLightMax) {
                Sg_PLightDefine(g_pppFpPointLightNext, px, py, pz, k->radius, r, g, b, k->light);
                EE_PROTO(void (*)(int, double), Sg_PLightSetAttenuation)(g_pppFpPointLightNext, fptodp(size));
            }
            g_pppFpPointLightNext++;
        }
        g_pppFpPointLightMask |= 1 << k->light;
    }
}
