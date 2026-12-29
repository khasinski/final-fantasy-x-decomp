#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/particle/model_particle_scene.h"

#include "shared/battle/resident_api.h"
#include "vu0.h"
static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern ParticleScene9649 *g_scene_work;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void effect_targets_get_center_pos(float *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void hellfire_rising_embers_update(void) {
    float mat[4][4];
    float center[4];
    float spread[4];
    float radius[4];
    ParticleScene9649 *scene = g_scene_work;
    s32 i;

    radius[0] = 0.0f;
    radius[1] = 0.0f;
    radius[3] = 1.0f;
    effect_targets_get_center_pos(center);
    center[1] = 0.0f;

    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        {
            ShapeAnimation *animation = op_oef2_a_get(&g_effect_oef2_data, 9, 1);
            shape_player_init(&p->animation, animation);
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
        radius[2] = op_random(100.0f) + op_random(50.0f);
        sceVu0ApplyMatrix(spread, mat, radius);
        copy_vec(p->pos, center);
        p->pos[0] += op_random(50.0f);
        p->pos[1] = scene->origin[1] - op_random_p(10.0f) + 30.0f - 50.0f;
        p->pos[2] += op_random(50.0f);
        p->velocity[0] = spread[0] * 0.005f + op_random(0.1f);
        p->velocity[1] = op_random_p(1.0f);
        p->velocity[2] = spread[2] * 0.005f + op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.1f;
        p->delay = 0;
        p->scaleFactor = 0.0f;
        p->scaleFrame = 0;
        p->colorDuration = 0;
        p->scaleDuration = 98;
        p->life = 98;

        p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        {
            ShapeAnimation *animation = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
            shape_player_init(&p->animation, animation);
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, op_random(3.1415927f));
        radius[2] = op_random(100.0f) + op_random(50.0f);
        sceVu0ApplyMatrix(spread, mat, radius);
        copy_vec(p->pos, center);
        p->pos[0] += op_random(50.0f);
        p->pos[1] = scene->origin[1] - op_random_p(10.0f) + 30.0f - 50.0f;
        p->pos[2] += op_random(50.0f);
        p->velocity[0] = spread[0] * 0.01f + op_random(0.3f);
        p->velocity[1] = op_random(0.15f);
        p->velocity[2] = spread[2] * 0.01f + op_random(0.3f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.035f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.4f) + 1.0f) * 0.02f;
        p->life = 80;
        p->colorDuration = 0;
        p->delay = 0;
        p->endColor.rgba[0] = 40;
        p->endColor.rgba[1] = 40;
        p->endColor.rgba[2] = 40;
        p->angularVelocity = op_random(0.62831855f);
    }
}
