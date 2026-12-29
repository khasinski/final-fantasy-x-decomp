/* 09411 particle burst spawn (596 B). */

#include "vu0.h"
#include "shared/particle/simple_particle.h"

#include "shared/battle/resident_api.h"
typedef unsigned int u128 __attribute__((mode(TI)));

struct Oef2Hdr;
extern struct Oef2Hdr g_ovl_res;
extern SimpleParticle *simple_particle_pool_alloc(void);
extern void shape_player_init(SimpleParticle *, void *);

void klikk_appear_emit_droplets(u128 *src)
{
    int i;
    int n = rand() % 3 + 1;
    SimpleParticle *p;

    for (i = 0; i < n; i++) {
        p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        shape_player_init(p, op_oef2_a_get(&g_ovl_res, 9, 0));
        MMI_COPY_VEC_A3(&p->shape.position, src);
        p->shape.velocity[0] = op_random(0.4f);
        p->shape.velocity[1] = op_random(0.4f);
        p->shape.velocity[2] = op_random(0.4f);
        p->shape.angle = op_random(6.2831855f);
        {
            float t = (op_random_p(0.5f) + 1.0f) * 0.1f;
            p->shape.zOffset = -10.0f;
            p->shape.life = -1;
            p->shape.colorDuration = 0;
            p->shape.endColor.rgba[3] = 0x20;
            p->flags = 1;
            p->shape.scale = t;
        }
    }

    for (i = 0; i < 3; i++) {
        p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        shape_player_init(p, op_oef2_a_get(&g_ovl_res, 9, 1));
        MMI_COPY_VEC_A3(&p->shape.position, src);
        p->shape.velocity[0] = op_random(2.0f);
        p->shape.velocity[1] = 2.0f;
        p->shape.velocity[2] = op_random(2.0f);
        p->shape.angle = op_random(6.2831855f);
        {
            float t = (op_random_p(0.5f) + 1.0f) * 0.005f;
            p->shape.zOffset = -10.0f;
            p->shape.life = 0x10;
            p->shape.colorDuration = 0x10;
            p->shape.endColor.rgba[3] = 0;
            p->flags = 1;
            p->shape.scale = t;
        }
    }
}
