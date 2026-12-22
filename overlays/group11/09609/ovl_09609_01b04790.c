#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

extern void reels_elem_ball_flight_task_with_se(P8Task *);

extern void reels_elem_fire_trail_init(SeededTrail *);
extern void reels_elem_ball_aura_start(TrailFlight *, s32);
extern struct Chr *effect_caster_weapon_get_handle(void);
extern void effect_caster_weapon_get_pos(float *);
extern void effect_caster_weapon_hide(void);
extern void effect_target_get_pos(s32, float *, s32);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern float vec3_distance(float *, float *);

void reels_elem_throw_selected_targets(void) {
    float pos[4];
    FlightScene *work = D_01B0DF78;
    TrailGroup *blk = &work->group;
    TrailFlight *item = blk->items;
    s32 n = work->current->count;
    s32 i;

    effect_caster_weapon_get_pos(pos);
    for (i = 0; i < n; i++, item++) {
        u8 id = work->current->targets[i];
        P8Task *task;

        MMI_COPY_VEC_A3(item->start, pos);
        effect_target_get_pos(id, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 6.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        if (blk->mode == 0) {
            reels_elem_fire_trail_init(&item->trail);
        }
        reels_elem_ball_aura_start(item, blk->mode);
        MMI_COPY_VEC_A3(item->moving.rot.f, item->angles);
        item->unk51C = i;
        item->target = id;
        task = effect_task_alloc(&reels_elem_ball_flight_task_with_se);
        task->arg.work = item;
        effect_task_enqueue(task);
    }
    blk->count = n;
    blk->completed = 0;
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}
