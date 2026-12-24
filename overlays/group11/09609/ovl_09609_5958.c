#include "scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void reels_attack_ball_flight_task_with_return(P8Task *);
extern void particle_fade_out_60f_tick(P8PObj *);
extern void effect_caster_weapon_get_pos(void *);
extern void effect_target_get_pos(s32, void *, s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern float vec3_distance(void *, void *);

void reels_attack_throw_step_selected(EffectScript *script) {
    EffectVec startPos;
    EffectVec rot;
    EffectVec offset;
    FlightScene *scene;
    BounceGroup *group;
    TrailFlight *obj;
    float *end;
    float *start;
    P8Task *task;
    s32 idx;

    scene = g_scene;
    group = &scene->bounce;

    if (group->delay > 0) {
        group->delay--;
        return;
    }

    if (group->mode == 0) {
        MMI_COPY_VEC_A3(&startPos, &scene->origin);
    } else {
        effect_caster_weapon_get_pos(&startPos);
    }

    rot.x = 0.0f;
    obj = &group->items[group->next];
    rot.y = scene->yaw;
    rot.z = 0.0f;
    rot.w = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;

    if (group->mode == 0) {
        offset.x = op_random(5.0f);
        offset.y = op_random(2.0f) + -16.0f;
        vec3_add_rotated_offset(&rot, &startPos, &offset);
    }

    start = obj->start;
    MMI_COPY_VEC_A3(start, &startPos);

    end = obj->end;
    idx = scene->current->targets[group->next];
    effect_target_get_pos(idx, end, 4);
    if (group->mode == 0) {
        obj->end[0] += op_random(4.0f);
        obj->end[1] += op_random(4.0f);
        obj->end[2] += op_random(4.0f);
    }

    vec3_dir_to_pitch_yaw(obj->angles, start, end);
    obj->remaining = (s32)(vec3_distance(start, end) / 10.0f) + 1;
    if (obj->remaining < 0) {
        obj->remaining = 1;
    }
    obj->duration = obj->remaining;
    obj->target = idx;

    task = effect_task_alloc(reels_attack_ball_flight_task_with_return);
    task->arg.work = obj;
    effect_task_enqueue(task);

    group->delay = (MsRnd() % 8) + 4;
    group->next++;
    if (group->next >= group->count) {
        P8PObj *w = &scene->objects[13];
        w->on_tick = particle_fade_out_60f_tick;
        w->param.countdown = 0x3C;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
