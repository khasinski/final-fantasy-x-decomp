#include "ego_camera_scene.h"
#include "ixion_hammer_scene_globals.h"
#include "ego_init.h"

void EgoTgts_detach_children(TargetGroup **a)
{
    TargetGroup *obj = *a;
    Target *p = obj->targets;
    s32 i;

    for (i = 0; i < obj->count; i++) {
        ego_chr_detach(&p->character);
        ego_std_mat_detach(&p->drawable.transform);
        p++;
    }
}
