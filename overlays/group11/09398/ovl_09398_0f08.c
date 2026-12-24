#include "p8_character_path.h"
#include "animated_particle_slot.h"
#include "ovl_resident.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern u8 g_particle_mgr[];

extern void effect_target_get_pos(int, Vec4 *, int);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void bulldoze_path_dust_cb(P8CharacterPath *path)
{
    Vec4 v0;
    AnimatedParticleSlot *p;

    effect_target_get_pos(-1, &v0, 0);
    p = animated_particle_pool_alloc();
    if (p != 0) {
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 0));
        MMI_COPY_VEC_A3(&p->pos, &v0);
        {
            float r = op_random(2.0f);
            float fx = p->pos[0];
            fx += r;
            p->pos[0] = fx;
        }
        p->pos[1] -= 2.0f;
        p->pos[2] += op_random(2.0f);
        p->velocity[0] = op_random(0.2f);
        p->velocity[1] = op_random(0.1f) + (-0.3f);
        p->velocity[2] = op_random(0.2f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = p->velocity[0] * 0.02f;
        p->acceleration[1] = p->velocity[1] * 0.02f;
        p->acceleration[2] = p->velocity[2] * 0.02f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.5f) + 1.0f) * 0.5f;
        p->life = 32;
        p->colorDuration = 32;
        p->startColor.rgba[0] = 250;
        p->startColor.rgba[1] = 250;
        p->startColor.rgba[2] = 250;
        p->endColor.rgba[0] = 250;
        p->endColor.rgba[1] = 250;
        p->endColor.rgba[2] = 250;
        p->endColor.rgba[3] = 0;
        p = animated_particle_pool_alloc();
        if (p != 0) {
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 1));
            MMI_COPY_VEC_A3(&p->pos, &v0);
            p->pos[0] += op_random(2.0f);
            p->pos[1] -= 2.0f;
            p->pos[2] += op_random(2.0f);
            p->velocity[0] = op_random(0.5f);
            p->velocity[1] = op_random(0.5f) + (-2.0f);
            p->velocity[2] = op_random(0.5f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = p->velocity[0] * (-0.01f);
            p->acceleration[1] = p->velocity[1] * (-(op_random(0.02f) + 0.1f));
            p->acceleration[2] = p->velocity[2] * (-0.01f);
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.5f) + 1.0f) * 0.03f;
            p->life = 24;
            p->colorDuration = 0;
        }
    }
}
