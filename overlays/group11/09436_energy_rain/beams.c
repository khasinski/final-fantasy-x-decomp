#include "common.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
#include "scene.h"
extern void mtx_scale_xyz(float *, float);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void animated_trail_draw(void *, float *, float *);

void energy_rain_beams_task(void) {
    float mat[16];
    float vec[4];
    EnergyRainWork *w = g_scene_work;
    EnergyRainBeam *it;
    s32 i;

    sceVu0UnitMatrix(mat);
    mtx_scale_xyz(mat, 0.06f);

    it = w->beams;
    for (i = 0; i < 16; it++, i++) {
        if (it->frames > 0) {
            float t;
            s32 j;

            it->frames--;
            t = (float)it->frames / (float)it->duration;
            for (j = 0; j < 3; j++) {
                vec[j] = bezier_eval_cubic(it->points[3][j], it->points[2][j], it->points[1][j], it->points[0][j], t);
            }
            animated_trail_draw(it->trail, mat, vec);
            if (it->frames == 0) {
                P8PObj *hit = &it->hit;
                particle_mgr_start(&g_particle_mgr, hit, 1, (op_random(0.5f) + 1.0f) * 0.3f, 0, 0, 0);
                hit->rot.f[1] = w->backflipRotation.f[1];
                copy_vec(&it->hit.trans, it->points[3]);
                hit->trans.f[1] -= 0.5f;
            }
        } else if (it->fadeOut > 0) {
            it->fadeOut /= 2;
            animated_trail_draw(it->trail, mat, it->points[3]);
        }
    }
}
