#include "shared/particle/animated/animated_particle_slot.h"
/* Shared particle emitter task (588 B, 09109 @ 0x01B007E8, 09097 @ 0x01B00900). */

#include "common.h"
#include "shared/battle/effect_types.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "provoke_scene_globals.h"

extern int g_provoke_frame;
extern int g_hit_frame;

extern void effect_task_free(P8Task *);
extern void effect_target_get_opt_pos(int, int, EffectVec *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void effect_timed_opt1_particle_burst_task(P8Task *task)
{
    EffectVec pos;
    int i;
    int trigger;

    if (g_target_shade_pulse_flags & 0x8000) {
        effect_task_free(task);
        return;
    }
    g_provoke_frame++;
    if (g_provoke_frame == g_hit_frame) {
        effect_target_set_motion_speed(0, 0x200);
    }
    trigger = 0;
    if (g_provoke_frame == g_hit_frame + 10) {
        trigger = 1;
    }
    if (g_provoke_frame == g_hit_frame + 26) {
        trigger = 1;
    }
    if (g_provoke_frame == g_hit_frame + 34) {
        trigger = 1;
    }
    if (trigger) {
        effect_target_get_opt_pos(0, 1, &pos);
        for (i = 0; i < 4; i++) {
            AnimatedParticleSlot *s = animated_particle_pool_alloc();
            if (s == 0) {
                break;
            }
            shape_player_init(&s->animation, op_oef2_a_get(&g_tex_se_oef2_data, 9, 0));
            MMI_COPY_VEC_A3(&s->pos, &pos);
            s->pos[0] += op_random(1.0f);
            s->pos[2] += op_random(1.0f);
            s->velocity[0] = op_random(0.25f) + op_random(0.25f);
            s->velocity[1] = op_random(0.3f) + (-0.35f);
            s->velocity[2] = op_random(0.25f) + op_random(0.25f);
            s->angle = op_random(3.1415927f);
            s->acceleration[0] = s->velocity[0] * (-1.0f / 28.0f);
            s->acceleration[1] = s->velocity[1] * (-1.0f / 28.0f);
            s->acceleration[2] = s->velocity[2] * (-1.0f / 28.0f);
            s->scaleDuration = 8;
            s->baseScale = 0.015000001f;
            s->scaleFactor = 10.0f;
            s->life = -1;
            s->accelerationScale = 1.0f;
            s->scaleFrame = 0;
            s->colorDuration = 0;
            s->delay = 0;
        }
    }
}
