/* tu_300 0x2781c8-0x278c40: medium; unk_2781C8 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

/* DEBT(TYPE): The original caller promotes size to double in a GPR. The callee reads f12. */
extern void _part_PLightSetAttenuation(int, double) __asm__("Sg_PLightSetAttenuation");

void func_002781C8(void) {
}

void func_002781D0(void) {
}

void pppFpPointLight(ScriptWork *base, T6_LtKey *k, T6_PrEnt *ctx)
{
    T6_LtRot *rot = SLOT_WORK(T6_LtRot, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    ParticleModelMatrix *cam = D_006A3930;
    float size;
    float x;
    float y;
    float z;
    int sc;
    int rx;
    int ry;
    int rz;

    sc = (s16)rot->s >> 7;
    rx = rot->x * sc >> 14;
    ry = rot->y * sc >> 14;
    rz = rot->z * sc >> 14;
    x = pos[0] + cam->x;
    y = pos[1] + cam->y;
    z = pos[2] + cam->z;
    if (D_003708BC < D_003708C0) {
        Sg_PLightDefine(D_003708BC, x, y, z, k->f4, rx, ry, rz, k->b8);
        size = k->size;
        if (size == 0.0f) {
            size = 2.0f;
        }
        _part_PLightSetAttenuation(D_003708BC, func_002ED038(size));
    }
    D_003708C4 |= 1 << k->b8;
    D_003708BC++;
}

void func_002782F8(void) {
}

void func_00278300(void) {
}

void pppFpPointLightModel(ScriptWork *base, T6_LtKey *k, T6_PrEnt *ctx)
{
    T6_LtRot *rot = SLOT_WORK(T6_LtRot, base, ctx, 1);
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
    int rx;
    int ry;
    int rz;
    int i;

    if (k->id != 0xFFFF) {
        cam = D_006A3930;
        sc = (s16)rot->s >> 7;
        rx = rot->x * sc >> 14;
        ry = rot->y * sc >> 14;
        rz = rot->z * sc >> 14;
        size = k->size;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        shape = D_006A3924->res[k->id].shape;
        if (size == 0.0f) {
            size = 2.0f;
        }
        pt = omdVertices(shape);
        for (i = 0; i < shape->vc; i++, pt++) {
            px = pt->x + x;
            py = pt->y + y;
            pz = pt->z + z;
            if (D_003708BC < D_003708C0) {
                Sg_PLightDefine(D_003708BC, px, py, pz, k->f4, rx, ry, rz, k->b8);
                _part_PLightSetAttenuation(D_003708BC, func_002ED038(size));
            }
            D_003708BC++;
        }
        D_003708C4 |= 1 << k->b8;
    }
}

void func_00278528(void) {
}

void func_00278530(void) {
}

void pppFpPointLightModelScl(ScriptWork *base, T6_LtKey *k, T6_PrEnt *ctx)
{
    T6_LtRot *rot = SLOT_WORK(T6_LtRot, base, ctx, 1);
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
    int rx;
    int ry;
    int rz;
    int i;

    if (k->id != 0xFFFF) {
        cam = D_006A3930;
        sc = (s16)rot->s >> 7;
        rx = rot->x * sc >> 14;
        ry = rot->y * sc >> 14;
        rz = rot->z * sc >> 14;
        size = k->size;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        shape = D_006A3924->res[k->id].shape;
        if (size == 0.0f) {
            size = 2.0f;
        }
        pt = omdVertices(shape);
        for (i = 0; i < shape->vc; i++, pt++) {
            px = pt->x * scl[0] + x;
            py = pt->y * scl[1] + y;
            pz = pt->z * scl[2] + z;
            if (D_003708BC < D_003708C0) {
                Sg_PLightDefine(D_003708BC, px, py, pz, k->f4, rx, ry, rz, k->b8);
                _part_PLightSetAttenuation(D_003708BC, func_002ED038(size));
            }
            D_003708BC++;
        }
        D_003708C4 |= 1 << k->b8;
    }
}

void func_00278778(void) {
}

void func_00278780(void) {
}

void pppFpPointLightVsf(ScriptWork *base, T6_LtKeyG *k, T6_PrEnt *ctx)
{
    T6_LtRot *rot = SLOT_WORK(T6_LtRot, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    T6_LtGrp *grp = &D_006A3924->grp[k->grp];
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
    int rx;
    int ry;
    int rz;
    int i;

    if (grp != 0) {
        pts = base->pts;
        if (pts == 0) {
            pts = D_006A3924->res[grp->res].pts;
        }
        cam = D_006A3930;
        sc = (s16)rot->s >> 7;
        rx = rot->x * sc >> 14;
        ry = rot->y * sc >> 14;
        rz = rot->z * sc >> 14;
        size = k->size;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        if (size == 0.0f) {
            size = 2.0f;
        }
        for (i = 0; i < grp->n; i++) {
            pt = &pts[grp->idx[i]];
            px = pt->x + x;
            py = pt->y + y;
            pz = pt->z + z;
            if (D_003708BC < D_003708C0) {
                Sg_PLightDefine(D_003708BC, px, py, pz, k->f4, rx, ry, rz, k->b8);
                _part_PLightSetAttenuation(D_003708BC, func_002ED038(size));
            }
            D_003708BC++;
        }
        D_003708C4 |= 1 << k->b8;
    }
}

void func_002789D0(void) {
}

void func_002789D8(void) {
}

void pppFpPointLightVsfScl(ScriptWork *base, T6_LtKeyG *k, T6_PrEnt *ctx)
{
    T6_LtRot *rot = SLOT_WORK(T6_LtRot, base, ctx, 1);
    float *pos = SLOT_WORK(float, base, ctx, 2);
    float *scl = SLOT_WORK(float, base, ctx, 3);
    T6_LtGrp *grp = &D_006A3924->grp[k->grp];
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
    int rx;
    int ry;
    int rz;
    int i;

    if (grp != 0) {
        pts = base->pts;
        if (pts == 0) {
            pts = D_006A3924->res[grp->res].pts;
        }
        cam = D_006A3930;
        sc = (s16)rot->s >> 7;
        rx = rot->x * sc >> 14;
        ry = rot->y * sc >> 14;
        rz = rot->z * sc >> 14;
        size = k->size;
        x = pos[0] + cam->x;
        y = pos[1] + cam->y;
        z = pos[2] + cam->z;
        if (size == 0.0f) {
            size = 2.0f;
        }
        for (i = 0; i < grp->n; i++) {
            pt = &pts[grp->idx[i]];
            px = pt->x * scl[0] + x;
            py = pt->y * scl[1] + y;
            pz = pt->z * scl[2] + z;
            if (D_003708BC < D_003708C0) {
                Sg_PLightDefine(D_003708BC, px, py, pz, k->f4, rx, ry, rz, k->b8);
                _part_PLightSetAttenuation(D_003708BC, func_002ED038(size));
            }
            D_003708BC++;
        }
        D_003708C4 |= 1 << k->b8;
    }
}
