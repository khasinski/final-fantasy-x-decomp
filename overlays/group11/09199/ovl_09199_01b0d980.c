#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoChr g_caster_ego_chr;

int ixion_thors_hammer_cleanup(void)
{
    ego_chr_detach(&g_caster_ego_chr);
    ego_chr_restore(&g_caster_ego_chr);
    yiSetDrawMask(yiGetDrawMask() | 4);
    return 0;
}
