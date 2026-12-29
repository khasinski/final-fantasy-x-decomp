#include "common.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
#include "scene.h"

/* Subtract the interpolated position from the spline endpoint. */
#define ENDPOINT_DELTA(end, delta)                                                                 \
    OVL_SUB_XYZ_SRC_FIRST(delta, end, delta)

extern void mtx_scale_xyz(void *, float);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void animated_trail_draw(AnimatedTrail *, void *, void *);

/* Advance the fading particle by its displacement vector. */
static inline void advance_xyz(float *pos, float *velocity)
{
    VU0_ADD_XYZ_INPLACE(pos, velocity);
}

void energy_rain_uw_beams_task(void)
{
    float mat[16];
    float vec[4];
    EnergyRainWork *w = g_scene_work;
    EnergyRainBeam *beam;
    s32 i;
    s32 j;
    float t;
    int frames = 16;            /* of the fade */

    sceVu0UnitMatrix(mat);
    mtx_scale_xyz(mat, 0.06f);
    beam = w->beams;
    for (i = 0; i < 16; beam++, i++) {
        if (beam->remaining > 0) {
            beam->remaining--;
            t = (float)beam->remaining / (float)beam->duration;
            for (j = 0; j < 3; j++) {
                vec[j] = bezier_eval_cubic(beam->points[3].f[j], beam->points[2].f[j], beam->points[1].f[j], beam->points[0].f[j], t);
            }
            animated_trail_draw(&beam->trail, mat, vec);
            if (beam->remaining == 0) {
                P8PObj *burst = &beam->burst;

                particle_mgr_start(&g_particle_mgr, burst, 2, (op_random(0.5f) + 1.0f) * 0.3f, 0, 0, 0);
                burst->rot.f[1] = w->swimRotation.f[1];
                copy_vec(&burst->trans, &beam->points[3]);
                copy_vec(&beam->position, &beam->points[3]);
                t = 1.0f / (float)beam->duration;
                for (j = 0; j < 3; j++) {
                    beam->velocity.f[j] = bezier_eval_cubic(beam->points[3].f[j], beam->points[2].f[j], beam->points[1].f[j], beam->points[0].f[j], t);
                }
                ENDPOINT_DELTA(beam->points[3].f, beam->velocity.f);
                beam->fade = frames;
            }
        } else if (beam->fade > 0) {
            float *pos = beam->position.f;

            beam->fade--;
            beam->trail.startColor.rgba[3] = beam->fade * 128 / frames;
            advance_xyz(pos, beam->velocity.f);
            animated_trail_draw(&beam->trail, mat, pos);
        }
    }
}
