#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "ixion_hammer_scene_globals.h"

extern EgoChr g_caster_ego_chr;

int ixion_thors_hammer_cleanup(void)
{
    ego_chr_detach(&g_caster_ego_chr);
    ego_chr_restore(&g_caster_ego_chr);
    yiSetDrawMask(yiGetDrawMask() | 4);
    return 0;
}
