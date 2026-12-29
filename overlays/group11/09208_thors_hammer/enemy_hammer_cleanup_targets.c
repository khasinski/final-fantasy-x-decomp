#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "enemy_hammer_scene_globals.h"
#include "shared/ego/task_and_control_init.h"


void EgoTgts_cleanup(TargetGroup **a)
{
    TargetGroup *obj = *a;
    Target *p = obj->targets;
    s32 i;

    for (i = 0; i < obj->count; i++, p++) {
        EgoStdMat *sub;
        ego_chr_detach(&p->character);
        sub = &p->drawable.transform;
        ego_chr_restore(&p->character);
        ego_std_mat_detach(sub);
        ego_std_mat_free(sub);
    }
}
