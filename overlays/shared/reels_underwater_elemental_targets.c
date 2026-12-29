#include "reels_underwater_scene_work.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "weapon_api.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void reels_elem_ball_flight_task_underwater(P8Task *);

extern void reels_elem_fire_trail_init(SeededTrail *trail);
extern void reels_elem_ball_aura_start(TrailFlight *item, s32 mode);
extern void effect_caster_weapon_hide(void);

#define REELS_ELEM_FLIGHT_TASK reels_elem_ball_flight_task_underwater
#include "reels_elem_throw_targets.inc.c"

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
    particle_mgr_start(&g_particle_mgr, object, 16, 0.1f, 0, 0, 0);
    copy_vec(scene->objects[16].trans.f, scene->origin);
    object->rot.v.y = scene->yaw;
}
