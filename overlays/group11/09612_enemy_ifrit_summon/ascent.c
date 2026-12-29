#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
extern u8 g_particle_mgr_cfg1;
extern u8 g_particle_mgr_cfg2;
extern PartScene9612 *g_scene_work;

extern P8PObj *particle_mgr_start(void *, P8PObj *, int, float, int, int, P8PObjFn);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void ifrit_summon_spawn_rising_sparks(void) {
    float unit[16];
    float turn[16];
    float direction[4];
    float radius[4];
    PartScene9612 *s = g_scene_work;
    int i, j;

    sceVu0UnitMatrix(unit);
    radius[0] = 0.0f;
    radius[1] = 0.0f;
    radius[3] = 1.0f;

    for (i = 0; i < 25; i++) {
        for (j = 0; j < 8; j++) {
            AnimatedParticleSlot *p = animated_particle_pool_alloc();
            ShapeAnimation **shapes;
            float r;
            if (p == 0) {
                break;
            }
            shapes = particle_mgr_get_shape_anim(&g_particle_mgr_cfg1, 2);
            shape_player_init(&p->animation, *shapes);
            copy_vec(p->pos, s->position);
            p->pos[1] += op_random(20.0f) - 30.0f;
            r = op_random(3.14159274f);
            sceVu0RotMatrixY(turn, unit, r);
            radius[2] = op_random(25.0f);
            sceVu0ApplyMatrix(direction, turn, radius);
            p->pos[0] += direction[0];
            p->pos[2] += direction[2];
            p->velocity[0] = direction[0] * 0.015f + op_random(0.02f);
            p->velocity[1] = -op_random_p(2.0f);
            p->velocity[2] = direction[2] * 0.015f + op_random(0.02f);
            p->angle = op_random(3.14159274f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = op_random(0.01f) + 0.035f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.2f) + 1.0f) * 0.03f;
            p->scaleFactor = 0.0f;
            p->scaleDuration = 140;
            p->scaleFrame = 0;
            p->life = 140;
            p->colorDuration = 0;
            p->delay = i;
        }
    }
}

void dark_ifrit_summon_ascent_step(void) {
    PartScene9612 *s = g_scene_work;
    s->position[1] -= 1.0f;
}

void ifrit_summon_pillar_flame_start(void) {
    PartScene9612 *s = g_scene_work;
    P8PObj *obj = &s->parts.objects[6];
    particle_mgr_start(&g_particle_mgr_cfg2, obj, 1, 0.055f, 0, 0, 0);
    copy_vec(obj->trans.f, s->position);
    obj->rot.v.y = s->yaw;
    obj->trans.f[1] += 20.0f;
}
