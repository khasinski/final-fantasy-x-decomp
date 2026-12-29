#include "common.h"
#include "shared/ego/task_and_control_init.h"

extern EgoChr g_target_ego_chr;

int seed_cannon_cleanup(void)
{
    EgoChr *target = &g_target_ego_chr;

    ego_chr_restore(target);
    ego_chr_restore(target - 1);
    return 0;
}
