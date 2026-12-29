#include "vu0.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/motion/effect_motion_types.h"
#include "shared/battle/resident_api.h"

struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void effect_target_get_pos(int, void *, int);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);


void zanmato_spawn_slice_sparks(int target_idx, int alpha, float height)
{
    EffectVec pos;
    int i;

    effect_target_get_pos(target_idx, &pos, 0);
    pos.y = height;
    i = 0;
    do {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        MMI_COPY_VEC_A3(&p->pos, &pos);
        {
            float drag = -0.01f;
            float accel_y = 0.01f;
            float accel_scale = 1.0f;
            p->pos[0] += op_random(2.0f);
            p->pos[1] += op_random(2.0f);
            p->pos[2] += op_random(2.0f);
            p->velocity[0] = op_random(0.1f);
            p->velocity[1] = op_random(0.1f);
            p->velocity[2] = op_random(0.1f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * drag;
            p->acceleration[1] = accel_y;
            p->acceleration[2] = p->velocity[2] * drag;
            p->accelerationScale = accel_scale;
            p->baseScale = op_random(0.025f) + 0.15f;
            p->endColor.rgba[3] = alpha;
            p->colorDuration = 0;
            p->life = 0x20;

            p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 2));
            MMI_COPY_VEC_A3(&p->pos, &pos);
            i++;
            p->pos[0] += op_random(2.0f);
            p->pos[1] += op_random(2.0f);
            p->pos[2] += op_random(2.0f);
            p->velocity[0] = op_random(0.5f);
            p->velocity[1] = op_random(0.1f);
            p->velocity[2] = op_random(0.5f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * drag;
            p->acceleration[1] = accel_y;
            p->acceleration[2] = p->velocity[2] * drag;
            p->accelerationScale = accel_scale;
            {
                float scale = op_random(0.025f) + 0.15f;
                p->life = 0x1B;
                p->endColor.rgba[3] = alpha;
                p->colorDuration = 0;
                p->baseScale = scale;
            }
        }
    } while (i <= 0);
}
