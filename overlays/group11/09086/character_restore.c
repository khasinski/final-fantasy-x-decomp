#include "shared/ego/task_and_control_init.h"

extern EgoChr g_ego_chrs[2];

int anima_summon_event_cleanup(void)
{
    ego_chr_set_clip(&g_ego_chrs[0], 1);
    ego_chr_restore(&g_ego_chrs[0]);
    ego_chr_restore(&g_ego_chrs[1]);
    return 0;
}
