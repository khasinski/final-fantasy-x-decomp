#include "effect_camera.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
float func_01B089F8(float a, float b, float c, float d, float e, float t);
float func_01B08A60(float t, float *p, s32 n, int stride);
void func_01B08DD8(void *m, float *rot);
float func_01B08F88(float t, float *p, s32 n, int stride);

void func_01B0A3B0(EffectTrack *tr, float *dst)
{
    float m[4][4];
    float rot[4];
    float vec[4];
    Vec3 *p = (Vec3 *)tr->src;
    float z;

    if (--tr->total != 0) {
        tr->pos += tr->step;
        rot[0] = func_01B08F88(tr->pos, &p->x, tr->count, 3);
        rot[1] = func_01B08F88(tr->pos, &p->y, tr->count, 3);
        z = func_01B08A60(tr->pos, &p->z, tr->count, 3);
    } else {
        tr->type = 0;
        p += tr->count - 1;
        rot[0] = p->x;
        rot[1] = p->y;
        z = p->z;
    }

    rot[2] = 0.0f;
    rot[3] = 0.0f;
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = z;
    vec[3] = 1.0f;

    sceVu0UnitMatrix(m);
    func_01B08DD8(m, rot);
    sceVu0ApplyMatrix(vec, m, vec);

    VU0_ADD_XYZ_SRC_FIRST(dst, tr->ref, vec);
}

void func_01B0A4E0(EffectTrack *tr, float *dst)
{
    float m[4][4];
    float rot[4];
    float vec[4];
    Vec3 *p = (Vec3 *)tr->src;
    float z;
    float t;

    if (--tr->total != 0) {
        float *c = tr->arg;
        tr->pos += tr->step;
        t = func_01B089F8(c[0], c[1], c[2], c[3], c[4], tr->pos);
        rot[0] = func_01B08F88(t, &p->x, tr->count, 3);
        rot[1] = func_01B08F88(t, &p->y, tr->count, 3);
        z = func_01B08A60(t, &p->z, tr->count, 3);
    } else {
        tr->type = 0;
        p += tr->count - 1;
        rot[0] = p->x;
        rot[1] = p->y;
        z = p->z;
    }

    rot[2] = 0.0f;
    rot[3] = 0.0f;
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = z;
    vec[3] = 1.0f;

    sceVu0UnitMatrix(m);
    func_01B08DD8(m, rot);
    sceVu0ApplyMatrix(vec, m, vec);

    VU0_ADD_XYZ_SRC_FIRST(dst, tr->ref, vec);
}
