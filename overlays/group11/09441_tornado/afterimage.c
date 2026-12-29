#include "scene.h"

#include "shared/battle/resident_api.h"
void *effect_target_get_handle(int idx);

void tornado_afterimage_start(void)
{
    SceneWork_09441 *work = g_scene;

    work->characterKey = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void tornado_afterimage_fade(void)
{
    SceneWork_09441 *work = g_scene;

    op_et_weapon_afterimage_fade(work->characterKey);
    work->characterKey = -1;
}
