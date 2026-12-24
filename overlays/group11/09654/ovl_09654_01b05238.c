#include "vu0.h"
#include "p8_particle_setup.h"
#include "animated_particle_slot.h"
#include "ovl_resident.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec7A08;

struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void effect_target_get_pos(int, void *, int);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);


void zanmato_spawn_slice_sparks(int a0, int a1, float f12)
{
    Vec7A08 pos;
    int i;

    effect_target_get_pos(a0, &pos, 0);
    pos.y = f12;
    i = 0;
    do {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        MMI_COPY_VEC_A3(&p->pos, &pos);
        {
            float f20 = -0.01f;
            float f23 = 0.01f;
            float f24 = 1.0f;
            p->pos[0] += op_random(2.0f);
            p->pos[1] += op_random(2.0f);
            p->pos[2] += op_random(2.0f);
            p->velocity[0] = op_random(0.1f);
            p->velocity[1] = op_random(0.1f);
            p->velocity[2] = op_random(0.1f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * f20;
            p->acceleration[1] = f23;
            p->acceleration[2] = p->velocity[2] * f20;
            p->accelerationScale = f24;
            p->baseScale = op_random(0.025f) + 0.15f;
            p->endColor.rgba[3] = a1;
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
            p->acceleration[0] = p->velocity[0] * f20;
            p->acceleration[1] = f23;
            p->acceleration[2] = p->velocity[2] * f20;
            p->accelerationScale = f24;
            {
                float s = op_random(0.025f) + 0.15f;
                p->life = 0x1B;
                p->endColor.rgba[3] = a1;
                p->colorDuration = 0;
                p->baseScale = s;
            }
        }
    } while (i <= 0);
}
