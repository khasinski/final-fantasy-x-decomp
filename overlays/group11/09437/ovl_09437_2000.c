#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "scene.h"

void blitz_ace_afterimage_start(void)
{
    BlitzAceWork *w = g_scene_work;
    w->afterimage = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void blitz_ace_afterimage_fade(void)
{
    BlitzAceWork *w = g_scene_work;
    op_et_weapon_afterimage_fade(w->afterimage);
    w->afterimage = -1;
}
