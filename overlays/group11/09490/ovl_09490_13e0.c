#include "trail_scene.h"
#include "animated_particle_slot.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
extern u32 g_SgFrameCount;
extern Oef2Hdr g_effect_oef2_data;

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void reels_elem_spawn_fire_particles(float *pos) {
    AnimatedParticleSlot *p;
    ShapeAnimation *tex;

    p = animated_particle_pool_alloc();
    if (p == 0) {
        return;
    }

    tex = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
    shape_player_init(&p->animation, tex);
    p->pos[0] = pos[0] + op_random(2.0f);
    p->pos[1] = pos[1];
    p->pos[2] = pos[2] + op_random(2.0f);
    p->pos[3] = 1.0f;
    p->velocity[0] = op_random(0.1f);
    p->velocity[1] = -op_random_p(0.5f);
    p->velocity[2] = op_random(0.1f);
    p->angle = op_random(3.1415927f);
    p->acceleration[0] = 0.0f;
    p->acceleration[1] = 0.01f;
    p->acceleration[2] = 0.0f;
    p->accelerationScale = 1.0f;
    p->baseScale = (op_random(0.2f) + 1.0f) * 0.025f;
    p->endColor.rgba[3] = 0;
    p->life = 0x20;
    p->colorDuration = 0x20;

    if ((g_SgFrameCount & 3) == 0) {
        p = animated_particle_pool_alloc();
        if (p != 0) {
            tex = *particle_mgr_get_shape_anim(&g_particle_mgr, 8);
            shape_player_init(&p->animation, tex);
            p->pos[0] = pos[0] + op_random(2.0f);
            p->pos[1] = pos[1];
            p->pos[2] = pos[2] + op_random(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = op_random(0.25f);
            p->velocity[1] = -op_random_p(0.25f);
            p->velocity[2] = op_random(0.25f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.01f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.1f;
            p->life = -1;
            p->colorDuration = 0;
        }
    }
}
