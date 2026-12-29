#include "shared/diamond_dust_scene.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;


void diamond_dust_shatter_stop(void)
{
    DiamondDustScene *s = g_scene_work;

    if (s->shardsTask != 0) {
        effect_task_free(s->shardsTask);
        s->shardsTask = 0;
    }
}

void diamond_dust_focus_to_cam_local(float *out)
{
    float mtx[16];
    DiamondDustScene *s = g_scene_work;

    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, mtx, s->focusPos);
}
