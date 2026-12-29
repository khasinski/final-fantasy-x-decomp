#include "reels_underwater_scene_work.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "weapon_api.h"

extern void reels_attack_ball_flight_task_underwater(P8Task *);
extern void particle_fade_out_60f_tick(P8PObj *);

/* position += rotation * offset */
extern void vec3_add_rotated_offset(float *rotation, float *position, float *offset);

#define REELS_ATTACK_FLIGHT_TASK reels_attack_ball_flight_task_underwater
#define REELS_ATTACK_AURA 15
#include "reels_attack_throw_step.inc.c"

void reels_attack_wait_done(EffectScript *script)
{
    BounceGroup *group = &g_scene->bounce;
    if (group->count == group->completed) {
        group->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
