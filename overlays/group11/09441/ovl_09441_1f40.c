#include "scene.h"
#include "vu0.h"

#include "ovl_resident.h"

static inline void add_angle(float *dst, float delta) {
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void tornado_targets_lift_task(P8Task *task) {
    float mat[4][4];
    float offset[4];
    float rotated[4];
    SceneWork_09441 *base;
    TargetMotion_09441 *p;
    s32 i;

    if (Sg_GetPause() != 0) {
        return;
    }

    base = g_scene;
    p = base->motion;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 0.0f;

    i = 0;
    if (g_targets.count > 0) {
        float *center = base->center;
        do {
            float r;

        if (p->delay > 0) {
            p->delay -= 1;
        } else {
            if (p->frames > 0) {
                float ratio = (float)(p->frames) / 500.0f;
                r = p->endRadius * (1.0f - ratio) + p->startRadius * ratio;
                p->frames -= 1;

                p->velocity[1] += p->acceleration[1];
                p->position[1] += p->velocity[1];
                p->angularVelocity += p->angularAcceleration;
                if (p->angularVelocity < -0.12566371f) {
                    p->angularVelocity = -0.12566371f;
                }
                add_angle(&p->angle, p->angularVelocity);
            } else {
                r = p->endRadius;
            }

            add_angle(&p->rotation[0], op_random_p(0.015707964f) + 0.015707964f);
            add_angle(&p->rotation[1], -(op_random(0.015707964f) + 0.09424778f));

            offset[2] = -r;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, p->angle);
            sceVu0ApplyMatrix(rotated, mat, offset);
            effect_target_make_scale_rot_mtx(i, p->matrix, p->rotation);
            sceVu0ScaleVectorXYZ(p->matrix[0], p->matrix[0], p->scale[0]);
            sceVu0ScaleVectorXYZ(p->matrix[1], p->matrix[1], p->scale[1]);
            sceVu0ScaleVectorXYZ(p->matrix[2], p->matrix[2], p->scale[2]);

            {
                float *dst = p->matrix[3];
                VU0_ADD_XYZ(dst, center, rotated);
            }
            p->matrix[3][1] = p->position[1];
        }
            p++;
            i++;
        } while (i < g_targets.count);
    }
}
