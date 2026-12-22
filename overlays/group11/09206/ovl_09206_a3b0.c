#include "effect_camera.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
float curve_blend_5pt(float a, float b, float c, float d, float e, float t);
float float_table_sample_smooth(float t, float *p, s32 n, int stride);
void mtx_rot_zxy(void *m, float *rot);
float angle_table_sample_smooth(float t, float *p, s32 n, int stride);

void effect_camera_track_step_orbit(EffectTrack *tr, float *dst)
{
    float m[4][4];
    float rot[4];
    float vec[4];
    Vec3 *p = (Vec3 *)tr->src;
    float z;

    if (--tr->total != 0) {
        tr->pos += tr->step;
        rot[0] = angle_table_sample_smooth(tr->pos, &p->x, tr->count, 3);
        rot[1] = angle_table_sample_smooth(tr->pos, &p->y, tr->count, 3);
        z = float_table_sample_smooth(tr->pos, &p->z, tr->count, 3);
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
    mtx_rot_zxy(m, rot);
    sceVu0ApplyMatrix(vec, m, vec);

    VU0_ADD_XYZ_SRC_FIRST(dst, tr->ref, vec);
}

void effect_camera_track_step_orbit_eased(EffectTrack *tr, float *dst)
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
        t = curve_blend_5pt(c[0], c[1], c[2], c[3], c[4], tr->pos);
        rot[0] = angle_table_sample_smooth(t, &p->x, tr->count, 3);
        rot[1] = angle_table_sample_smooth(t, &p->y, tr->count, 3);
        z = float_table_sample_smooth(t, &p->z, tr->count, 3);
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
    mtx_rot_zxy(m, rot);
    sceVu0ApplyMatrix(vec, m, vec);

    VU0_ADD_XYZ_SRC_FIRST(dst, tr->ref, vec);
}
