#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"

static inline void add_angle(float *dst, float delta) {
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void tornado_targets_drop_task(P8Task *task) {
    float mat[4][4];
    float offset[4];
    float rotated[4];
    TargetMotion_09441 *p = g_scene->motion;
    s32 i;

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[3] = 0.0f;

    for (i = 0; i < g_targets.count; i++, p++) {
        float ratio;
        float r;

        if (p->delay > 0) {
            p->delay -= 1;
            continue;
        }
        if (p->frames <= 0) {
            continue;
        }
        ratio = (float)(p->frames) / 500.0f;
        r = p->endRadius * (1.0f - ratio) + p->startRadius * ratio;
        p->frames -= 1;

        p->velocity[1] += p->acceleration[1];
        p->position[1] += p->velocity[1];
        p->angularVelocity += p->angularAcceleration;
        if (p->angularVelocity < -0.12566371f) {
            p->angularVelocity = -0.12566371f;
        }

        add_angle(&p->angle, p->angularVelocity);

        if (p->frames == 0) {
            effect_target_set_org_mtx(i, 0);
            effect_target_play_foot_se(i, 1);
        }

        add_angle(&p->rotation[0], 0.31415927f);
        add_angle(&p->rotation[1], -0.31415927f);

        offset[2] = -r;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, p->angle);
        sceVu0ApplyMatrix(rotated, mat, offset);
        effect_target_make_scale_rot_mtx(i, p->matrix, p->rotation);
        sceVu0ScaleVectorXYZ(p->matrix[0], p->matrix[0], p->scale[0]);
        sceVu0ScaleVectorXYZ(p->matrix[1], p->matrix[1], p->scale[1]);
        sceVu0ScaleVectorXYZ(p->matrix[2], p->matrix[2], p->scale[2]);
        p->matrix[3][0] = p->position[0];
        p->matrix[3][1] = p->position[1];
        p->matrix[3][2] = p->position[2];
    }
}
