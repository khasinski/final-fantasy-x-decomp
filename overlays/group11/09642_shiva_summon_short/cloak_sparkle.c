#include "scene_work.h"
#include "shared/particle/animated/animated_particle_slot.h"

#include "shared/battle/resident_api.h"
typedef __typeof__(((P8Vec *)0)->v) VecF;

extern P8PppMgr g_particle_mgr;
extern Scene9642 *g_scene_work;

extern void effect_target_get_bone_pos(int, int, void *, void *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void shiva_summon_short_cloak_sparkle_step(void)
{
    VecF rot;
    VecF offset;
    VecF bone_pos;
    Scene9642 *work = g_scene_work;

    rot.x = 0.0f;
    rot.y = work->heading;
    rot.z = 0.0f;
    rot.w = 0.0f;
    offset.x = 1.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;
    vec3_add_rotated_offset(&rot, &work->poses[2].position.v, &offset);

    if (work->emissionFrames > 0) {
        ShapeAnimation **shape_anim;
        ShapeAnimation *tex;
        int i;

        work->emissionFrames--;
        shape_anim = particle_mgr_get_shape_anim(&g_particle_mgr, 3);
        tex = *shape_anim;
        for (i = 0; i < 2; i++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, tex);
            effect_target_get_bone_pos(1, rand() % 0x65 + 3, 0, &bone_pos);
            p->pos[0] = bone_pos.x + op_random(5.0f);
            p->pos[1] = bone_pos.y + op_random(5.0f);
            p->pos[2] = bone_pos.z + op_random(5.0f);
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
