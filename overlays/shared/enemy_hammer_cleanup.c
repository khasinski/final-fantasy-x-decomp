#include "common.h"
#include "enemy_hammer_scene_globals.h"
#include "ego_init.h"

extern EgoChr g_caster_ego_chr;

int thors_hammer_cleanup(void)
{
    ego_chr_detach(&g_caster_ego_chr);
    ego_chr_restore(&g_caster_ego_chr);
    return 0;
}
