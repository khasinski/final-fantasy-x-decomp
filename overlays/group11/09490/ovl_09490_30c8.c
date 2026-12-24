#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void reels_attack_ball_flight_task(P8Task *);
extern void particle_fade_out_60f_tick(P8PObj *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern float vec3_distance(void *, void *);

void reels_attack_throw_step(EffectScript *script) {
    P8Vec pos;
    EffectVec rot;
    EffectVec offset;
    TrailScene *s;
    BounceGroup *sub;
    BounceFlight *obj;
    EffectVec *destinationPtr;
    EffectVec *positionPtr;
    P8Task *task;

    s = g_scene;
    sub = &s->bounce;

    if (sub->delay > 0) {
        if (Sg_GetCurExecFrames() != 0) {
            sub->delay--;
        }
        return;
    }

    if (sub->mode == 0) {
        MMI_COPY_VEC_A3(&pos, &s->origin);
    } else {
        effect_caster_weapon_get_pos(pos.f);
    }

    rot.x = 0.0f;
    obj = &sub->items[sub->next];
    rot.y = s->yaw;
    rot.z = 0.0f;
    rot.w = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;

    if (sub->mode == 0) {
        offset.x = op_random(5.0f);
        offset.y = op_random(2.0f) + -16.0f;
        vec3_add_rotated_offset(&rot, &pos, &offset);
    }

    positionPtr = &obj->position;
    MMI_COPY_VEC_A3(positionPtr, &pos);

    destinationPtr = &obj->motion.destination;
    effect_target_get_pos(0, &destinationPtr->x, 4);
    if (sub->mode == 0) {
        obj->motion.destination.x += op_random(4.0f);
        obj->motion.destination.y += op_random(4.0f);
        obj->motion.destination.z += op_random(4.0f);
    }

    vec3_dir_to_pitch_yaw(&obj->angles, positionPtr, destinationPtr);
    obj->remaining = (s32)(vec3_distance(positionPtr, destinationPtr) / 6.0f);
    if (obj->remaining < 0) {
        obj->remaining = 1;
    }
    obj->duration = obj->remaining;
    obj->target = 0;

    task = effect_task_alloc(reels_attack_ball_flight_task);
    task->arg.work = obj;
    effect_task_enqueue(task);

    sub->delay = (MsRnd() % 8) + 4;
    sub->next++;
    if (sub->next >= sub->count) {
        P8PObj *w = &s->objects[16];
        w->on_tick = particle_fade_out_60f_tick;
        w->param.countdown = 0x3C;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
