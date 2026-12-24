#include "shape_particle.h"
#include "p8_particle_setup.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern P8PppMgr g_particle_mgr;

extern ShapeParticle *simple_particle_pool_alloc(void);
extern void effect_target_get_bone_pos(int, int, float *, float *);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void blender_emit_sparks_step(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    ShapeParticle *p;
    int t;

    if (g_spark_frames_left <= 0) {
        return;
    }
    g_spark_frames_left--;

    p = simple_particle_pool_alloc();
    if (p == 0) {
        return;
    }

    v0[0] = -200.0f;
    v0[1] = 0.0f;
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    {
        /* DEBT(REG): Keep b in $5 to pass joint 62 to the position helper. */
        register int b __asm__("$5") = 62;
        effect_target_get_bone_pos(-1, b, v0, v1);
    }

    shape_player_init(&p->animation, *particle_mgr_get_shape_anim(&g_particle_mgr, 1));
    p->position[0] = v1[0] + op_random(5.0f);
    p->position[1] = v1[1] + op_random(5.0f);
    p->position[2] = v1[2] + op_random(5.0f);
    p->position[3] = 1.0f;
    p->velocity[0] = (frnd() - 1.5f) * 0.4f;
    p->velocity[1] = (frnd() - 1.5f) * 0.4f;
    p->velocity[2] = (frnd() - 1.5f) * 0.4f;
    p->angle = op_random(3.1415927f);
    p->scale = 0.17f;
    t = ((rand() % 33) & 0xfffffffeU) + 32;
    p->life = t;
    p->colorDuration = t >> 1;
    p->colorFrame = -(t >> 1);
    p->endColor.rgba[3] = 0;

    p = simple_particle_pool_alloc();
    if (p == 0) {
        return;
    }

    {
        void *cbd = &g_effect_oef2_data;
        /* DEBT(ORDER): Form the resource address before loading the animation arguments. */
        __asm__("");
        shape_player_init(&p->animation, op_oef2_a_get(cbd, 9, 0));
    }
    p->position[0] = v1[0] + op_random(5.0f);
    p->position[1] = v1[1] + op_random(5.0f);
    p->position[2] = v1[2] + op_random(5.0f);
    p->position[3] = 1.0f;
    p->velocity[0] = (frnd() - 1.5f) * 0.4f;
    p->velocity[1] = (frnd() - 1.5f) * 0.4f;
    p->velocity[2] = (frnd() - 1.5f) * 0.4f;
    p->angle = 0.0f;
    p->scale = 0.17f;
    t = ((rand() % 25) & 0xfffffffeU) + 24;
    p->life = t;
    p->colorDuration = t >> 1;
    p->colorFrame = -(t >> 1);
    p->endColor.rgba[3] = 0;
}
