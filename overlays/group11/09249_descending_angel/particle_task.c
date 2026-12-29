#include "shared/task/task_transition.h"
#include "shared/battle/effect_api.h"
#include "scene_work.h"


extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern s32 g_actor_motion_seq_done;


void rising_actor_particles_task(P8Task *task)
{
    AngelSceneWork *work = g_scene_work;
    s32 particlesDone = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (particlesDone == 1 && work->done == 1 && work->brighten.remaining <= 0) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}

void rising_actor_work_init(void)
{
    AngelSceneWork *work = g_scene_work;

    work->alpha = 0;
    work->state = 0;
    work->done = 0;
    g_actor_motion_seq_done = 1;
}
