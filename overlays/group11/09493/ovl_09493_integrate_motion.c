#include "common.h"
#include "vector_ops.h"
#include "ovl_resident.h"
#include "scene.h"

extern P8Targets g_targets;

/* Integrate acceleration into the velocity vector. */
#define ADD_VELOCITY(velocity, acceleration)                                                       \
    VU0_ADD_XYZ_INPLACE(velocity, acceleration)

extern void effect_target_set_org_mtx(s32, void *);
extern s32 effect_target_get_chr_id(s32);
extern void effect_apply_damage(s32, s32);

extern void effect_target_set_pos(int, void *);

static inline float lerp_ang(float a, float b, float t) {
    float r = a * (1.0f - t) + b * t;
    if (r > 3.1415927f) {
        r -= 6.2831855f;
    } else if (r < -3.1415927f) {
        r += 6.2831855f;
    }
    return r;
}

void energy_rain_targets_knockback_task(P8Task *task)
{
    float mat[16];
    EnergyRainWork *w = g_scene_work;
    EnergyRainTarget *target = w->targets;
    int i;

    for (i = 0; i < g_targets.count; i++, target++) {
        float *velocity = target->velocity.f;
        if (target->remaining > 0) {
            target->remaining--;
            if (target->moves == 1) {
                float t;

                ADD_VELOCITY(velocity, target->acceleration.f);
                VU0_ADD_XYZ(target->start.r[3].f, target->start.r[3].f, velocity);

                t = (float)target->remaining / (float)target->duration;
                target->angles.f[0] = lerp_ang(target->endAngles.f[0], 0.0f, t);
                target->angles.f[1] = lerp_ang(target->endAngles.f[1], 0.0f, t);
                target->angles.f[2] = lerp_ang(target->endAngles.f[2], 0.0f, t);

                if (target->rotates == 1) {
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixZ(mat, mat, target->angles.f[2]);
                    sceVu0RotMatrixX(mat, mat, target->angles.f[0]);
                    sceVu0RotMatrixY(mat, mat, target->angles.f[1]);
                    sceVu0MulMatrix(&target->matrix, &target->start, mat);
                }
                copy_vec(&target->matrix.r[3], target->start.r[3].f);
            }
            if (target->remaining == 0) {
                effect_target_set_org_mtx(i, 0);
                effect_target_set_pos(i, &target->matrix.r[3]);
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        }
    }
}
