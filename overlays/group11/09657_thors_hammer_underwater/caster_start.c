#include "group11/09199_thors_hammer/actor_controller.h"

extern EgoTaskTag g_task_tag;

extern void thors_hammer_short_caster_task(EgoTaskCall *);
extern void EgoChr_play_motion_thunk(void *);

static __inline__ void ego_chr_play_motion_thunk(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

void thors_hammer_uw_caster_start(ActorController *controller, EgoChr *actor)
{
    ego_task_init(&controller->task, thors_hammer_short_caster_task, controller);
    ego_task_push_back(&g_task_tag, &controller->task);

    controller->actor = actor;
    ego_chr_play_motion_thunk(actor, 188);

    controller->stateFrames = 0;
    controller->state = 0;
}
