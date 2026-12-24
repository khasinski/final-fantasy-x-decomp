#include "scene.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}
#define COPY_VEC(dst, src) copy_vec((dst), (src))

extern void reels_attack_ball_flight_task_underwater(P8Task *);
extern void particle_fade_out_60f_tick(P8PObj *);

/* position += rotation * offset */
extern void vec3_add_rotated_offset(float *rotation, float *position, float *offset);

void reels_attack_throw_step_selected(EffectScript *script)
{
    float start_pos[4];
    float yaw_rot[4];
    float offset[4];
    Scene9688 *g = g_scene;
    BounceGroup *group = &g->attack;
    TrailFlight *ent;
    s32 target;
    s32 frames;
    P8Task *t;

    if (group->delay > 0) {
        group->delay--;
        return;
    }

    if (group->mode == 0) {
        COPY_VEC(start_pos, g->origin);
    } else {
        effect_caster_weapon_get_pos(start_pos);
    }

    ent = &group->items[group->next];
    yaw_rot[0] = 0.0f;
    yaw_rot[1] = g->heading;
    yaw_rot[2] = 0.0f;
    yaw_rot[3] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    if (group->mode == 0) {
        offset[0] = op_random(5.0f);
        offset[1] = op_random(2.0f) + -16.0f;
        vec3_add_rotated_offset(yaw_rot, start_pos, offset);
    }

    COPY_VEC(ent->start, start_pos);
    target = g->cur_slot->targets[group->next];
    effect_target_get_pos(target, ent->end, 4);
    if (group->mode == 0) {
        ent->end[0] += op_random(4.0f);
        ent->end[1] += op_random(4.0f);
        ent->end[2] += op_random(4.0f);
    }

    vec3_dir_to_pitch_yaw(ent->angles, ent->start, ent->end);
    frames = (s32)(vec3_distance(ent->start, ent->end) / 10.0f) + 1;
    ent->remaining = frames;
    if (frames < 0) {
        ent->remaining = 1;
    }
    ent->duration = ent->remaining;
    ent->target = target;
    t = effect_task_alloc(reels_attack_ball_flight_task_underwater);
    t->arg.work = ent;
    effect_task_enqueue(t);

    group->delay = (MsRnd() % 8) + 4;
    group->next++;
    if (group->next >= group->count) {
        P8PObj *it = &g->items[15];
        it->on_tick = particle_fade_out_60f_tick;
        it->param.countdown = 0x3C;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}

void reels_attack_wait_done(EffectScript *script)
{
    BounceGroup *group = &g_scene->attack;
    if (group->count == group->completed) {
        group->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
