#include "shared/target/target_list_scene.h"

extern u16 g_task_free_count;

u16 effect_task_pool_free_count(void)
{
    return g_task_free_count;
}
