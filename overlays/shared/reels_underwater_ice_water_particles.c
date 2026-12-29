#include "reels_underwater_scene_work.h"
#include "shared/particle/animated/animated_particle_slot.h"

#include "shared/battle/resident_api.h"
extern u32 g_SgFrameCount;

extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void reels_elem_spawn_ice_particles(float *center)
{
    ShapeAnimation *tex = *particle_mgr_get_shape_anim(&g_particle_mgr, 1);
    AnimatedParticleSlot *p = animated_particle_pool_alloc();

    if (p != 0) {
        shape_player_init(&p->animation, tex);
        p->pos[0] = center[0] + op_random(2.0f);
        p->pos[1] = center[1];
        p->pos[2] = center[2] + op_random(2.0f);
        p->pos[3] = 1.0f;
        p->velocity[0] = op_random(0.1f);
        p->velocity[1] = -(op_random_p(0.1f) + 0.2f);
        p->velocity[2] = op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->acceleration[1] = 0.01f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.2f;
        {
            u8 r = 0x8C, g = 0x96, b = 0xB4, a = 0x18;
            p->endColor.rgba[0] = r;
            p->endColor.rgba[3] = a;
            p->endColor.rgba[1] = g;
            p->endColor.rgba[2] = b;
        }
        p->colorDuration = 0;
        p->life = -1;

        if ((g_SgFrameCount & 7) == 0) {
            p = animated_particle_pool_alloc();
            if (p != 0) {
                tex = *particle_mgr_get_shape_anim(&g_particle_mgr, 13);
                shape_player_init(&p->animation, tex);
                p->pos[0] = center[0] + op_random(2.0f);
                p->pos[1] = center[1];
                p->pos[2] = center[2] + op_random(2.0f);
                p->pos[3] = 1.0f;
                p->velocity[0] = op_random(0.25f);
                p->velocity[1] = -op_random_p(0.5f);
                p->velocity[2] = op_random(0.25f);
                p->angle = op_random(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->acceleration[1] = 0.025f;
                p->baseScale = (op_random(0.2f) + 1.0f) * 0.02f;
                p->life = -1;
                p->colorDuration = 0;
            }
        }
    }
}

void reels_elem_spawn_water_particles(float *center)
{
    AnimatedParticleSlot *p;
    ShapeAnimation *tex;

    if ((g_SgFrameCount & 3) == 0) {
        p = animated_particle_pool_alloc();
        if (p != 0) {
            tex = *particle_mgr_get_shape_anim(&g_particle_mgr, 10);
            shape_player_init(&p->animation, tex);
            p->pos[0] = center[0] + op_random(2.0f);
            p->pos[1] = center[1];
            p->pos[2] = center[2] + op_random(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = op_random(0.1f);
            p->velocity[1] = op_random_p(0.05f) + 0.1f;
            p->velocity[2] = op_random(0.1f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->acceleration[1] = -0.01f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.02f;
            p->startColor.rgba[3] = 0xA0;
            p->endColor.rgba[3] = 0;
            p->life = 0x20;
            p->colorDuration = 0x20;
        }
    }
}
