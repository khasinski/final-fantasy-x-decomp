#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void reels_elem_ball_flight_task_underwater(P8Task *);

extern void reels_elem_fire_trail_init(SeededTrail *a0);
extern void reels_elem_ball_aura_start(SceneMotion *a0, s32 a1);
extern void effect_caster_weapon_hide(void);

void reels_elem_throw_selected_targets(void *a0)
{
    float start_pos[4];
    Scene9688 *g = g_scene;
    TrailGroup *group = &g->elem;
    SceneMotion *ent = group->entries;
    s32 count = g->cur_slot->count;
    s32 i;

    effect_caster_weapon_get_pos(start_pos);
    for (i = 0; i < count; i++, ent++) {
        s32 target = g->cur_slot->targets[i];
        s32 frames;
        P8Task *t;

        copy_vec(ent->start, start_pos);
        effect_target_get_pos(target, ent->end, 4);
        vec3_dir_to_pitch_yaw(ent->rotation, ent->start, ent->end);
        frames = (s32)(vec3_distance(ent->start, ent->end) / 6.0f);
        ent->remaining = frames;
        if (frames < 0) {
            ent->remaining = 1;
        }
        ent->duration = ent->remaining;
        if (group->mode == 0) {
            reels_elem_fire_trail_init(&ent->trail);
        }
        reels_elem_ball_aura_start(ent, group->mode);
        copy_vec(ent->object.rot.f, ent->rotation);
        ent->index = i;
        ent->target = target;
        t = effect_task_alloc(reels_elem_ball_flight_task_underwater);
        t->arg.work = ent;
        effect_task_enqueue(t);
    }

    group->count = count;
    group->completed = 0;
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}

void reels_elem_wait_done(EffectScript *script)
{
    TrailGroup *group = &g_scene->elem;
    if (group->count == group->completed) {
        group->done = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}

void reels_status_aura_start(void)
{
    Scene9688 *g = g_scene;
    P8PObj *it = &g->items[16];
    particle_mgr_start(&g_particle_mgr, it, 16, 0, 0, 0, 0.1f);
    copy_vec(g->items[16].trans.f, g->origin);
    it->rot.v.y = g->heading;
}
