#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad000[0xEB4];
    s32 timer;    /* 0xEB4 */
    s32 maxTimer; /* 0xEB8 */
} Work1D80;

extern Work1D80 *g_scene_work;
extern s32 g_mote_bone_ids[5];
extern u8 g_particle_mgr[];

extern void effect_target_get_bone_pos(s32, s32, s32, float *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void metamorphosis2_bone_motes_step(void)
{
    float pos[4];
    Work1D80 *w = g_scene_work;
    s32 alpha;
    s32 count;
    s32 i;
    s32 j;

    if (w->timer <= 0) {
        return;
    }

    w->timer--;
    alpha = (w->timer * 128) / w->maxTimer;
    count = (w->timer * 4) / w->maxTimer;

    for (i = 0; i < 5; i++) {
        effect_target_get_bone_pos(-1, g_mote_bone_ids[i], 0, pos);
        for (j = 0; j < count; j++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            if (p == 0) {
                return;
            }
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 3));
            MMI_COPY_VEC_A3(p->pos, pos);
            p->pos[0] += op_random(2.0f);
            p->pos[1] += op_random(2.0f);
            p->pos[2] += op_random(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = op_random(0.2f);
            p->velocity[1] = -(op_random_p(1.0f) + 0.2f);
            p->velocity[2] = op_random(0.2f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * -0.001f;
            p->acceleration[1] = p->velocity[1] * -0.001f;
            p->acceleration[2] = p->velocity[2] * -0.001f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.7f) + 0.8f) * 0.1f;
            p->life = 32;
            p->colorDuration = 0;
            p->endColor.rgba[3] = alpha;

            p = animated_particle_pool_alloc();
            if (p == 0) {
                return;
            }
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 2));
            MMI_COPY_VEC_A3(p->pos, pos);
            p->pos[0] += op_random(2.0f);
            p->pos[1] += op_random(2.0f);
            p->pos[2] += op_random(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = op_random(0.2f);
            p->velocity[1] = -(op_random_p(1.0f) + 0.2f);
            p->velocity[2] = op_random(0.2f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * -0.001f;
            p->acceleration[1] = p->velocity[1] * -0.001f;
            p->acceleration[2] = p->velocity[2] * -0.001f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.7f) + 0.8f) * 0.1f;
            p->life = 32;
            p->colorDuration = 32;
            p->startColor.rgba[0] = 128;
            p->startColor.rgba[1] = 96;
            p->startColor.rgba[2] = 128;
            p->startColor.rgba[3] = alpha;
            p->endColor.rgba[0] = 128;
            p->endColor.rgba[1] = 96;
            p->endColor.rgba[2] = 128;
            p->endColor.rgba[3] = 0;
        }
    }
}
