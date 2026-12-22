#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_apply_damage_all(P8PObj *);

extern float effect_target_get_ground_y(s32);
extern void effect_targets_get_center_pos(float *);
extern void vec3_dir_to_pitch_yaw(void *, float *, float *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern float vec3_distance(float *, float *);

void reels_aurochs_ball_flight_task(P8Task *arg0) {
    float pos[4];
    TrailFlight *item = arg0->arg.work;
    TrailScene *work = D_01B0B398;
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
        particle_mgr_start(&D_01B0B2D0, sub, id, 0, 0, cb, 0.4f);
        MMI_COPY_VEC_A3(item->impact.trans.f, item->end);
        sub->rot.v.y = work->yaw;
        sub->trans.f[1] -= 0.5f;
        particle_mgr_free(&D_01B0B2D0, &item->moving);
        blk->completed++;
        effect_task_free(arg0);
    }
}

void reels_aurochs_throw_triple(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    TrailScene *work = D_01B0B398;
    TrailBurst *blk = &work->burst;
    P8PObj *source = &work->objects[34];
    TrailFlight *item;
    s32 i;

    effect_caster_weapon_get_pos(v0);
    v2[0] = 0.0f;
    v2[1] = work->yaw;
    v2[2] = 0.0f;
    v2[3] = 0.0f;
    v3[3] = 1.0f;
    effect_targets_get_center_pos(v1);
    v1[1] = effect_target_get_ground_y(0);

    item = blk->items;
    for (i = 0; i < 3; i++, item++) {
        P8Task *task;

        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)\n"
                         "lq       $7, 0(%3)\n"
                         "sq       $7, 0(%2)"
                         :
                         : "r"(item->start), "r"(v0), "r"(item->end), "r"(v1)
                         : "$7", "memory");

        switch (i) {
            case 0:
                v3[0] = 0.0f;
                v3[1] = -25.0f;
                v3[2] = 0.0f;
                break;
            case 1:
                v3[0] = 40.0f;
                v3[1] = 0.0f;
                v3[2] = op_random(15.0f);
                break;
            case 2:
                v3[0] = -40.0f;
                v3[1] = 0.0f;
                v3[2] = op_random(15.0f);
                break;
        }

        vec3_add_rotated_offset(v2, item->end, v3);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 10.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        if (i == 0) {
            item->remaining += 2;
        }
        item->duration = item->remaining;
        particle_mgr_start(&D_01B0B2D0, &item->moving, 3, 0, 0, 0, 0.08f);
        {
            float *c0 = item->moving.rot.f;
            MMI_COPY_VEC_A3(c0, item->angles);
        }
        item->target = i;
        task = effect_task_alloc(reels_aurochs_ball_flight_task);
        task->arg.work = item;
        effect_task_enqueue(task);
    }

    blk->completed = 0;
    blk->count = 3;
    particle_mgr_free(&D_01B0B2D0, source);
    effect_caster_weapon_hide();
}
