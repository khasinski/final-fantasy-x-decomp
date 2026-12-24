#include "scene.h"

#include "ovl_resident.h"
void *effect_target_get_handle(int a0);

void tornado_afterimage_start(void)
{
    SceneWork_09441 *s0 = g_scene;

    s0->characterKey = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void tornado_afterimage_fade(void)
{
    SceneWork_09441 *s0 = g_scene;

    op_et_weapon_afterimage_fade(s0->characterKey);
    s0->characterKey = -1;
}
