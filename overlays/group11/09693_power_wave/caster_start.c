#include "shared/ego/paired_effects.h"
#include "shared/ego/task_and_control_init.h"
#include "scene_state.h"

extern void power_wave_parented_caster_task(EgoTaskCall *);

int power_wave_parented_caster_start(EgoPair9693 *w, EgoPairActor *actor, int side, EgoVec *origin, EgoStdMat *parent)
{
    ego_task_init((EgoTask *)w, power_wave_parented_caster_task, w);
    ego_task_push_back(&g_task_tag, (EgoTask *)w);

    w->parent = parent;
    w->common.secondOrigin = origin;
    w->common.side = side;
    w->common.actor = actor;
    w->common.state = 0;
}
