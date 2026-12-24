#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
/* Subtract the interpolated position from the spline endpoint. */
#define ENDPOINT_DELTA(end, delta)                                                                 \
    OVL_SUB_XYZ_FROM(delta, end)

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];

extern void mtx_scale_xyz(float *, float);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void animated_trail_draw(void *, float *, float *);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

typedef struct {
    float p00[4];
    float p10[4];
    float p20[4];
    float p30[4];
    float p40[4];
    float p50[4];
    u8 object[0x130];
    u8 render[0x210];
    u8 color[4];
    u8 pad3a4[0x1C];
    int remaining;
    int duration;
    int fade;
    int pad3CC;
} Item1CA0_09493;

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

/* Advance the fading particle by its displacement vector. */
static inline void advance_xyz(float *pos, float *velocity)
{
    VU0_ADD_XYZ_INPLACE(pos, velocity);
}

void energy_rain_uw_beams_task(void)
{
    float mat[16];
    float vec[4];
    u8 *s = g_scene_work;
    Item1CA0_09493 *it;
    s32 i;
    s32 j;
    float t;
    int frames = 16;            /* of the fade */

    sceVu0UnitMatrix(mat);
    mtx_scale_xyz(mat, 0.06f);
    it = (Item1CA0_09493 *)(s + 0x1250);
    for (i = 0; i < 16; it++, i++) {
        if (it->remaining > 0) {
            it->remaining--;
            t = (float)it->remaining / (float)it->duration;
            for (j = 0; j < 3; j++) {
                vec[j] = bezier_eval_cubic(it->p30[j], it->p20[j], it->p10[j], it->p00[j], t);
            }
            animated_trail_draw(it->render, mat, vec);
            if (it->remaining == 0) {
                u8 *obj = it->object;

                particle_mgr_start(g_particle_mgr, obj, 2, 0, 0, 0, (op_random(0.5f) + 1.0f) * 0.3f);
                *(float *)(obj + 0xC4) = *(float *)(s + 0xFB4);
                copy_vec(it->object + 0xD0, it->p30);
                copy_vec(it->p40, it->p30);
                t = 1.0f / (float)it->duration;
                for (j = 0; j < 3; j++) {
                    it->p50[j] = bezier_eval_cubic(it->p30[j], it->p20[j], it->p10[j], it->p00[j], t);
                }
                ENDPOINT_DELTA(it->p30, it->p50);
                it->fade = frames;
            }
        } else if (it->fade > 0) {
            float *pos = it->p40;

            it->fade--;
            it->color[3] = it->fade * 128 / frames;
            advance_xyz(pos, it->p50);
            animated_trail_draw(it->render, mat, pos);
        }
    }
}
