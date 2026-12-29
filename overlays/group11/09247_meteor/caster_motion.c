#include "scene.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

extern EgoTaskTag g_task_tag;

void meteor_caster_motion_task(EgoTaskCall *a)
{
    MeteorCasterMotion *o = a->context;

    if (o->done != 0) {
        return;
    }
    if (MsEffectCheckMotion(o->chr->id) != 0) {
        EgoChr *sub;
        MsEffectSetMotion(o->chr->id, 0xB3);
        sub = o->chr;
        MsEffectEndMotion(sub->id, 6);
        ego_task_unlink(a->task);
    }
}

void meteor_caster_motion_start(MeteorCasterMotion *o, EgoChr *sub)
{
    ego_task_init(&o->task, meteor_caster_motion_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    o->chr = sub;
    MsEffectSetMotion(sub->id, 0xB2);
    o->done = 0;
}
