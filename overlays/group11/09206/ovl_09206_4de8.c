#include "animated_particle_slot.h"

#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} VecF_09206;

typedef struct {
    u8 pad00[0x9C0];
    VecF_09206 v960;
    u8 pad970[0x7C38];
    float fD48;
    u8 padD4C[0x18];
    int fD64;
} Work1970;

extern u8 g_particle_mgr[];
extern Work1970 *g_scene_work;

extern void effect_target_get_bone_pos(int, int, int, void *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void shiva_summon_cloak_sparkle_step(void)
{
    VecF_09206 v0;
    VecF_09206 v1;
    VecF_09206 v2;
    Work1970 *w = g_scene_work;

    v0.x = 0.0f;
    v0.y = w->fD48;
    v0.z = 0.0f;
    v0.w = 0.0f;
    v1.x = 1.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    v1.w = 1.0f;
    vec3_add_rotated_offset(&v0, &w->v960, &v1);

    if (w->fD64 > 0) {
        ShapeAnimation **ptr;
        ShapeAnimation *tex;
        int i;

        w->fD64--;
        ptr = particle_mgr_get_shape_anim(g_particle_mgr, 3);
        tex = *ptr;
        for (i = 0; i < 2; i++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, tex);
            effect_target_get_bone_pos(2, rand() % 0x65 + 3, 0, &v2);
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
