#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "enemy_hammer_scene_globals.h"

void EgoTgts_detach_children(TargetGroup **a)
{
    TargetGroup *obj = *a;
    Target *p = obj->targets;
    s32 i;

    for (i = 0; i < obj->count; i++, p++) {
        ego_chr_detach(&p->character);
        ego_std_mat_detach(&p->drawable.transform);
    }
}
