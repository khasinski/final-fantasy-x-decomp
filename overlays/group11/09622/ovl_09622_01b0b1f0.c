#include "p6_beam.h"
#include "externs.h"

void power_wave_caster_motion_task(EgoTaskCall *);

void power_wave_caster_motion_start(EgoPair9622 *w, EgoPairActor *actor, int side, EgoVec *origin)
{
    ego_task_init((EgoTask *)w, power_wave_caster_motion_task, w);
    ego_task_push_back(&D_01B00960, (EgoTask *)w);

    w->common.secondOrigin = origin;
    w->common.side = side;
    w->common.actor = actor;
    w->common.state = 0;
}

#define SHARED_FN power_wave_orb_decay_task
#include "shared/func_01B0B278_09622.inc.c"
#undef SHARED_FN
