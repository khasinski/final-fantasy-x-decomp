#include "trail_scene.h"
#include "vu0.h"

extern s32 D_01B00D2C;
extern void reels_status_ball_flight_task(P8Task *);

extern void vec3_dir_to_pitch_yaw(void *, float *, float *);
extern float vec3_distance(float *, float *);

void reels_status_throw_all_targets(void) {
    float pos[4];
    TrailVolley *blk = &D_01B0B398->volley;
    TrailFlight *item = blk->items;
    s32 count = D_01B00D2C;
    s32 i;

    effect_caster_weapon_get_pos(pos);

    for (i = 0; i < count; i++, item++) {
        P8Task *task;
        MMI_COPY_VEC_A3(item->start, pos);
        effect_target_get_pos(i, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) * 0.125f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        reels_status_ball_aura_start(item, blk->mode);
        MMI_COPY_VEC_A3(item->moving.rot.f, item->angles);
        item->target = i;
        task = effect_task_alloc(&reels_status_ball_flight_task);
        task->arg.work = item;
        effect_task_enqueue(task);
    }

    blk->count = count;
    blk->completed = 0;
    particle_mgr_free(&D_01B0B2D0, blk->source);
    effect_caster_weapon_hide();
}
