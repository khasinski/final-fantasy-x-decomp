#include "common.h"
#include "vector_ops.h"

#include "ovl_resident.h"
#include "scene.h"

extern void effect_target_set_org_mtx(s32, s32);
extern void effect_apply_damage(s32, s32);

static inline float lerp_ang(float a, float b, float t) {
    float r = a * (1.0f - t) + b * t;
    if (r > 3.1415927f) {
        r -= 6.2831855f;
    } else if (r < -3.1415927f) {
        r += 6.2831855f;
    }
    return r;
}

void energy_rain_targets_knockback_task(void) {
    float mat[16];
    EnergyRainTarget *it = g_scene_work->targets;
    s32 i;

    for (i = 0; i < g_targets.count; i++, it++) {
        if (it->frames > 0) {
            it->frames--;
            if (it->jumps == 1) {
                float t;

                it->velocity.f[1] += it->acceleration.f[1];
                it->start.r[3].f[1] += it->velocity.f[1];
                if (it->start.r[3].f[1] > it->ground.f[1]) {
                    it->start.r[3].f[1] = it->ground.f[1];
                }

                t = (float)it->frames / (float)it->duration;
                it->angle.f[0] = lerp_ang(it->spin.f[0], 0.0f, t);
                it->angle.f[1] = lerp_ang(it->spin.f[1], 0.0f, t);
                it->angle.f[2] = lerp_ang(it->spin.f[2], 0.0f, t);

                if (it->turns == 1) {
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixZ(mat, mat, it->angle.f[2]);
                    sceVu0RotMatrixX(mat, mat, it->angle.f[0]);
                    sceVu0RotMatrixY(mat, mat, it->angle.f[1]);
                    sceVu0MulMatrix(&it->matrix, &it->start, mat);
                }
                copy_vec(it->matrix.r[3].f, it->start.r[3].f);
            }
            if (it->frames == 0) {
                effect_target_set_org_mtx(i, 0);
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        }
    }
}
