#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"

extern void MsEffectEndMotion(s32, int);

void meteor_caster_motion_task(EgoTaskCall *a)
{
    MeteorCasterMotion *o = a->context;
    void *tmp;

    if (o->done != 0) {
        return;
    }
    if (MsEffectCheckMotion(o->chr->id) != 0) {
        EgoChr *sub;
        MsEffectSetMotion(o->chr->id, 0xB3);
        sub = o->chr;
        MsEffectEndMotion(sub->id, 6);
        tmp = a->task;
        EgoListItm_unlink(&tmp);
    }
}

void meteor_caster_motion_start(MeteorCasterMotion *o, EgoChr *sub)
{
    void *args[3];

    args[0] = o;
    args[1] = (void *)meteor_caster_motion_task;
    args[2] = o;
    EgoTask_init(args);

    args[0] = g_task_tag;
    args[1] = o;
    EgoTaskTag_push_back(args);

    o->chr = sub;
    MsEffectSetMotion(sub->id, 0xB2);
    o->done = 0;
}
