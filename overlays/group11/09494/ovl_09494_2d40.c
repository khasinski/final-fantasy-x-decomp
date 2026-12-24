#include "animated_particle_slot.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "scene.h"

extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern P8PObj *particle_obj_pool_alloc(void);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void blitz_ace_ball_shot_sparks_emit(void)
{
    BlitzAceUwWork *w = g_scene_work;
    int i;

    if (--w->sparkDelay == 0) {
        P8PObj *particle = particle_obj_pool_alloc();
        if (particle != 0) {
            float s = (op_random(0.2f) + 1.0f) * 0.02f;
            particle_mgr_start(&g_particle_mgr, particle, 11, 0, 0, 0, s);
            copy_vec(particle->trans.f, w->ballPosition.f);
            particle->rot.f[0] = w->shotRotation.f[0];
            particle->rot.f[1] = w->shotRotation.f[1];
            particle->rot.f[2] = op_random(3.1415927410125732f);
        }
        w->sparkDelay = 3;
    }

    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(&g_particle_mgr, 7));
        copy_vec(p->pos, w->ballPosition.f);
        p->pos[0] += op_random(4.0f);
        p->pos[1] += op_random(4.0f);
        p->pos[2] += op_random(4.0f);
        p->velocity[0] = op_random(0.3f);
        p->velocity[1] = op_random(0.3f);
        p->velocity[2] = op_random(0.3f);
        p->angle = op_random(3.1415927410125732f);
        p->acceleration[0] = p->velocity[0] * -(op_random(0.01f) + 0.02f);
        p->acceleration[1] = p->velocity[1] * -(op_random(0.01f) + 0.02f);
        p->acceleration[2] = p->velocity[2] * -(op_random(0.01f) + 0.02f);
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.05f;
        p->colorDuration = 0;
        p->life = 31;
    }
}
