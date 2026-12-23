#include "scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
typedef __typeof__(((P8Vec *)0)->v) VecF;

extern P8PppMgr g_particle_mgr;
extern Scene9642 *g_scene_work;

extern void effect_target_get_bone_pos(int, int, int, void *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void shiva_summon_short_cloak_sparkle_step(void)
{
    VecF v0;
    VecF v1;
    VecF v2;
    Scene9642 *w = g_scene_work;

    v0.x = 0.0f;
    v0.y = w->heading;
    v0.z = 0.0f;
    v0.w = 0.0f;
    v1.x = 1.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    v1.w = 1.0f;
    vec3_add_rotated_offset(&v0, &w->poses[2].position.v, &v1);

    if (w->emissionFrames > 0) {
        ShapeAnimation **ptr;
        ShapeAnimation *tex;
        int i;

        w->emissionFrames--;
        ptr = particle_mgr_get_shape_anim(&g_particle_mgr, 3);
        tex = *ptr;
        for (i = 0; i < 2; i++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, tex);
            effect_target_get_bone_pos(1, rand() % 0x65 + 3, 0, &v2);
            p->pos[0] = v2.x + op_random(5.0f);
            p->pos[1] = v2.y + op_random(5.0f);
            p->pos[2] = v2.z + op_random(5.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = op_random(0.25f);
            p->velocity[1] = op_random(0.25f);
            p->velocity[2] = op_random(0.25f);
            p->angle = op_random(3.14159274f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.01f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            {
                float r = op_random_p(0.8f) + 0.8f;
                p->life = 0x20;
                p->colorDuration = 0x10;
                p->colorFrame = -0x10;
                p->delay = 0;
                p->endColor.rgba[3] = 0;
                p->baseScale = r * 0.02f;
            }
        }
    }
}
