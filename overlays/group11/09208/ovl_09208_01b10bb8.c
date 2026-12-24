#define TARGET_GROUP_SPECIAL_CENTER
#include "target_group.h"
#include "externs.h"

void EgoTgts_detach_children(TargetGroup **a)
{
    void *m[2];
    TargetGroup *obj = *a;
    Target *p = obj->targets;
    s32 i;

    for (i = 0; i < obj->count; i++, p++) {
        m[0] = &p->character;
        EgoChr_detach_thunk(&m[0]);
        m[1] = &p->drawable.transform;
        EgoStdMat_detach_thunk(&m[1]);
    }
}
