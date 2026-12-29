#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
extern PartScene9612 *g_scene_work;
extern u8 g_particle_mgr_cfg2[];

extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *mgr, s32 index);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void ifrit_summon_spawn_burst_embers(void) {
    float unit[16];
    float turn[16];
    float radius[4];
    float direction[4];
    float pos[4];
    float *src_pos = g_scene_work->position;
    s32 i;
    s32 j;
    AnimatedParticleSlot *p;

    radius[0] = 0.0f;
    radius[1] = 0.0f;
    radius[2] = 0.0f;
    radius[3] = 1.0f;

    copy_vec(pos, src_pos);
    pos[1] -= 42.0f;
    sceVu0UnitMatrix(unit);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 60; j++) {
            p = animated_particle_pool_alloc();
            if (p == 0) {
                break;
            }
            shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr_cfg2, 3));
            sceVu0RotMatrixY(turn, unit, op_random(3.1415927f));
            radius[2] = op_random_p(50.0f) + op_random_p(50.0f) + 10.0f;
            sceVu0ApplyMatrix(direction, turn, radius);
            copy_vec(p->pos, pos);
            p->pos[0] += op_random(10.0f);
            p->pos[1] += op_random(10.0f);
            p->pos[2] += op_random(10.0f);
            p->velocity[0] = direction[0] * 0.07f + op_random(1.0f);
            p->velocity[1] = op_random(0.3f);
            p->velocity[2] = direction[2] * 0.07f + op_random(1.0f);
            p->angle = op_random(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.05f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (op_random(0.4f) + 1.0f) * 0.02f;
            p->life = 70;
            p->colorDuration = 0;
            p->delay = rand() % 5;
            p->angularVelocity = op_random(0.62831855f);
        }
        copy_vec(pos, src_pos);
    }
}
