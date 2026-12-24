#define TARGET_GROUP_SPECIAL_CENTER
#include "target_group.h"
#include "externs.h"
#include "ego_init.h"


void EgoTgts_cleanup(TargetGroup **a)
{
    void *m[4];
    TargetGroup *obj = *a;
    Target *p = obj->targets;
    s32 i;

    for (i = 0; i < obj->count; i++, p++) {
        EgoStdMat *sub;
        m[0] = &p->character;
        EgoChr_detach_thunk(&m[0]);
        sub = &p->drawable.transform;
        m[1] = &p->character;
        EgoChr_restore_thunk(&m[1]);
        m[2] = sub;
        EgoStdMat_detach_thunk(&m[2]);
        m[3] = sub;
        EgoStdMat_free_thunk(&m[3]);
    }
}
