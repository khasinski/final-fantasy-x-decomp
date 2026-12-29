#include "shared/particle/animated/animated_particle_slot.h"
/* 09421 particle spawner task (596 B). */

#include "vu0.h"
#include "targets.h"

#include "shared/battle/resident_api.h"
extern void effect_task_free(P8Task *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void pollen_emit_cloud_task(P8Task *task)
{
    PollenTarget *target = task->arg.work;
    float *position;
    s32 i;
    u8 *color;
    AnimatedParticleSlot *p;

    if (target->cloudDelay > 0) {
        target->cloudDelay--;
        return;
    }
    target->cloudFrames--;
    if (target->cloudFrames <= 0) {
        effect_task_free(task);
        return;
    }
    position = target->cloudPosition;
    for (i = 0; i < 1 && (p = animated_particle_pool_alloc()) != 0; i++) {
        ShapeAnimation *animation = *particle_mgr_get_shape_anim(&g_ovl_mgr, 0);

        shape_player_init(&p->animation, animation);
        MMI_COPY_VEC_A3(p->pos, position);
        p->pos[0] += op_random(20.0f);
        p->pos[1] += op_random(5.0f);
        p->pos[2] += op_random(20.0f);
        p->velocity[0] = op_random(0.1f);
        p->velocity[1] = op_random_p(0.5f) + 0.5f;
        p->velocity[2] = op_random(0.1f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -0.0005f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.7f;
        p->life = 0x50;
        p->colorDuration = 0x50;
        color = p->startColor.rgba;
        *color++ = 0xB0;
        *color++ = 0xB0;
        *color++ = (rand() % 16) + 0x38;
        *color = 0x60;
        p->endColor.rgba[0] = p->startColor.rgba[0];
        p->endColor.rgba[1] = p->startColor.rgba[1];
        p->endColor.rgba[2] = p->startColor.rgba[2];
        p->endColor.rgba[3] = 0;
        p->delay = 0;
    }
}
