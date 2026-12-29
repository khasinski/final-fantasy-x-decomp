#include "shared/ego_paired_beams.h"
#include "scene_state.h"

void power_wave_caster_motion_task(EgoTaskCall *);

void power_wave_caster_motion_start(EgoPair9622 *w, EgoPairActor *actor, int side, EgoVec *origin)
{
    ego_task_init((EgoTask *)w, power_wave_caster_motion_task, w);
    ego_task_push_back(&g_task_tag, (EgoTask *)w);

    w->common.secondOrigin = origin;
    w->common.side = side;
    w->common.actor = actor;
    w->common.state = 0;
}

#define SHARED_FN power_wave_orb_decay_task
#include "shared/power_wave_orb_decay.inc.c"
#undef SHARED_FN
