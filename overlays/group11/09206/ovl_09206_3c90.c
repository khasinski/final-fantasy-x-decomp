#include "common.h"

extern void shiva_summon_scene_cleanup(void);

int shiva_summon_scene_cleanup_cb(void)
{
    shiva_summon_scene_cleanup();
    return 0;
}
