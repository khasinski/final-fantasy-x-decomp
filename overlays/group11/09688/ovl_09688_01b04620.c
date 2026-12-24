#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void reels_elem_ball_flight_task_underwater(P8Task *);

extern void reels_elem_fire_trail_init(SeededTrail *trail);
extern void reels_elem_ball_aura_start(TrailFlight *item, s32 mode);
extern void effect_caster_weapon_hide(void);

void reels_elem_throw_selected_targets(void *unused)
{
    float start_pos[4];
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    TrailFlight *item = group->items;
    s32 count = scene->current->count;
    s32 i;

    effect_caster_weapon_get_pos(start_pos);
    for (i = 0; i < count; i++, item++) {
        s32 target = scene->current->targets[i];
        s32 frames;
        P8Task *task;

        copy_vec(item->start, start_pos);
        effect_target_get_pos(target, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        frames = (s32)(vec3_distance(item->start, item->end) / 6.0f);
        item->remaining = frames;
        if (frames < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        if (group->mode == 0) {
            reels_elem_fire_trail_init(&item->trail);
        }
        reels_elem_ball_aura_start(item, group->mode);
        copy_vec(item->moving.rot.f, item->angles);
        item->index = i;
        item->target = target;
        task = effect_task_alloc(reels_elem_ball_flight_task_underwater);
        task->arg.work = item;
        effect_task_enqueue(task);
    }

    group->count = count;
    group->completed = 0;
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}

void reels_elem_wait_done(EffectScript *script)
{
    TrailGroup *group = &g_scene->group;
    if (group->count == group->completed) {
        group->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}

void reels_status_aura_start(void)
{
    ReelsScene *scene = g_scene;
    P8PObj *object = &scene->objects[16];
    particle_mgr_start(&g_particle_mgr, object, 16, 0, 0, 0, 0.1f);
    copy_vec(scene->objects[16].trans.f, scene->origin);
    object->rot.v.y = scene->yaw;
}
