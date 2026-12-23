/* 09411 particle burst spawn (596 B). */

#include "vu0.h"
#include "shape_particle.h"

#include "ovl_resident.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    ShapeParticle base;
    u8 pad4C[4];
    s16 h50;
} OvlPart7650;

struct Oef2Hdr;
extern struct Oef2Hdr g_ovl_res;
extern OvlPart7650 *simple_particle_pool_alloc(void);
extern void shape_player_init(OvlPart7650 *, void *);

void klikk_appear_emit_droplets(u128 *src)
{
    int i;
    int n = func_002EFD78() % 3 + 1;
    OvlPart7650 *p;

    for (i = 0; i < n; i++) {
        p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        shape_player_init(p, op_oef2_a_get(&g_ovl_res, 9, 0));
        MMI_COPY_VEC_A3(&p->base.position, src);
        p->base.velocity[0] = op_random(0.4f);
        p->base.velocity[1] = op_random(0.4f);
        p->base.velocity[2] = op_random(0.4f);
        p->base.angle = op_random(6.2831855f);
        {
            float t = (op_random_p(0.5f) + 1.0f) * 0.1f;
            p->base.f34 = -10.0f;
            p->base.life = -1;
            p->base.colorDuration = 0;
            p->base.endColor.rgba[3] = 0x20;
            p->h50 = 1;
            p->base.scale = t;
        }
    }

    for (i = 0; i < 3; i++) {
        p = simple_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        shape_player_init(p, op_oef2_a_get(&g_ovl_res, 9, 1));
        MMI_COPY_VEC_A3(&p->base.position, src);
        p->base.velocity[0] = op_random(2.0f);
        p->base.velocity[1] = 2.0f;
        p->base.velocity[2] = op_random(2.0f);
        p->base.angle = op_random(6.2831855f);
        {
            float t = (op_random_p(0.5f) + 1.0f) * 0.005f;
            p->base.f34 = -10.0f;
            p->base.life = 0x10;
            p->base.colorDuration = 0x10;
            p->base.endColor.rgba[3] = 0;
            p->h50 = 1;
            p->base.scale = t;
        }
    }
}
