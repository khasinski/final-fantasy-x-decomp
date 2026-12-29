#include "shared/battle/overdrive/shot_scene_resources.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
extern void effect_apply_damage_all(P8PObj *);

extern float effect_target_get_ground_y(s32);
extern void effect_targets_get_center_pos(float *);
extern void vec3_dir_to_pitch_yaw(void *, float *, float *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern float vec3_distance(float *, float *);

void reels_aurochs_ball_flight_task(P8Task *task) {
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailScene *work = g_scene;
    TrailBurst *blk = &work->burst;
    float t;
    s32 i;

    if (item->remaining > 0) {
        if (Sg_GetCurExecFrames() != 0) {
            item->remaining--;
        }
    }

    t = (float)item->remaining / (float)item->duration;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * (1.0f - t) + item->start[i] * t;
    }
    pos[3] = 1.0f;

    blitz_weapon_draw_mdc(item->angles, pos, 0x80);
    MMI_COPY_VEC_A3(item->moving.trans.f, pos);

    if (item->remaining <= 0) {
        s32 id;
        P8PObjFn cb;
        P8PObj *sub;
        if (item->target == 0) {
            id = 0x1A;
            cb = &effect_apply_damage_all;
        } else {
            id = 4;
            cb = 0;
        }
        sub = &item->impact;
        particle_mgr_start(&g_particle_mgr, sub, id, 0.4f, 0, 0, cb);
        MMI_COPY_VEC_A3(item->impact.trans.f, item->end);
        sub->rot.v.y = work->yaw;
        sub->trans.f[1] -= 0.5f;
        particle_mgr_free(&g_particle_mgr, &item->moving);
        blk->completed++;
        effect_task_free(task);
    }
}

void reels_aurochs_throw_triple(void) {
    float start_pos[4];
    float target_pos[4];
    float yaw_rot[4];
    float offset[4];
    TrailScene *work = g_scene;
    TrailBurst *blk = &work->burst;
    P8PObj *source = &work->objects[34];
    TrailFlight *item;
    s32 i;

    effect_caster_weapon_get_pos(start_pos);
    yaw_rot[0] = 0.0f;
    yaw_rot[1] = work->yaw;
    yaw_rot[2] = 0.0f;
    yaw_rot[3] = 0.0f;
    offset[3] = 1.0f;
    effect_targets_get_center_pos(target_pos);
    target_pos[1] = effect_target_get_ground_y(0);

    item = blk->items;
    for (i = 0; i < 3; i++, item++) {
        P8Task *task;

        OVL_COPY_VEC2_A3(item->start, start_pos, item->end, target_pos);

        switch (i) {
            case 0:
                offset[0] = 0.0f;
                offset[1] = -25.0f;
                offset[2] = 0.0f;
                break;
            case 1:
                offset[0] = 40.0f;
                offset[1] = 0.0f;
                offset[2] = op_random(15.0f);
                break;
            case 2:
                offset[0] = -40.0f;
                offset[1] = 0.0f;
                offset[2] = op_random(15.0f);
                break;
        }

        vec3_add_rotated_offset(yaw_rot, item->end, offset);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 10.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        if (i == 0) {
            item->remaining += 2;
        }
        item->duration = item->remaining;
        particle_mgr_start(&g_particle_mgr, &item->moving, 3, 0.08f, 0, 0, 0);
        {
            float *moving_rot = item->moving.rot.f;
            MMI_COPY_VEC_A3(moving_rot, item->angles);
        }
        item->target = i;
        task = effect_task_alloc(reels_aurochs_ball_flight_task);
        task->arg.work = item;
        effect_task_enqueue(task);
    }

    blk->completed = 0;
    blk->count = 3;
    particle_mgr_free(&g_particle_mgr, source);
    effect_caster_weapon_hide();
}
