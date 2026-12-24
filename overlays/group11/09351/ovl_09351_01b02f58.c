#include "model_particle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct Ovl09351Cfg {
    s32 unk00;
    s32 count;
} Ovl09351Cfg;

extern Ovl09351Cfg g_targets;
extern ParticleScene9351 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(s32, float *, float *);
extern s32 effect_motion_seq_update(P8Motion *);

static __inline__ void wrap_ang_9351(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void hellfire_targets_lift_task(P8Task *task) {
    float mat[16];
    float v0[4];
    float v1[4];
    ParticleScene9351 *work = g_scene_work;
    ParticleTarget *elem = work->targets;
    s32 allDone = 1;
    s32 i;
    float dist;

    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    for (i = 0; i < g_targets.count; i++, elem++) {
        if (effect_motion_seq_update(&elem->motion) == 0) {
            allDone = 0;
        }
        if (elem->finished == 0) {
            allDone = 0;
        }
        if (elem->delay > 0) {
            elem->delay--;
            continue;
        }
        if (elem->remaining > 0) {
            float t = (float)elem->remaining / 60.0f;
            elem->remaining--;
            dist = elem->endRadius * (1.0f - t) + elem->startRadius * t;
            elem->velocity[1] += elem->acceleration[1];
            elem->position[1] += elem->velocity[1];
            wrap_ang_9351(&elem->angle, elem->angularVelocity);
        } else {
            dist = elem->endRadius;
        }

        if (elem->mode == 1) {
            if (elem->slowRotation == 0) {
                wrap_ang_9351(&elem->rotation[0], op_random_p(0.015707964f) + 0.015707964f);
                wrap_ang_9351(&elem->rotation[1], op_random(0.015707964f) + 0.09424778f);
            } else {
                wrap_ang_9351(&elem->rotation[0], 0.003141593f);
                wrap_ang_9351(&elem->rotation[1], 0.015707964f);
            }
        } else {
            wrap_ang_9351(&elem->rotation[0], 0.31415927f);
            wrap_ang_9351(&elem->rotation[1], 0.31415927f);
            wrap_ang_9351(&elem->rotation[2], 0.31415927f);
        }

        v0[2] = -dist;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, elem->angle);
        {
            sceVu0ApplyMatrix(v1, mat, v0);
            effect_target_make_scale_rot_mtx(i, elem->matrix, elem->rotation);
            sceVu0ScaleVectorXYZ(&elem->matrix[0], &elem->matrix[0], elem->scale[0]);
            sceVu0ScaleVectorXYZ(&elem->matrix[4], &elem->matrix[4], elem->scale[1]);
            sceVu0ScaleVectorXYZ(&elem->matrix[8], &elem->matrix[8], elem->scale[2]);

            if (elem->mode == 1) {
                float *dst = &elem->matrix[12];
                VU0_ADD_XYZ_SRC_FIRST(dst, work->ground, v1);
            } else {
                elem->matrix[12] = elem->position[0];
                elem->matrix[14] = elem->position[2];
            }
            elem->matrix[13] = elem->position[1];
        }
    }

    if (allDone == 1) {
        work->finished = 1;
    }
}
