#include "common.h"

#include "shared/battle/resident_api.h"
#include "group11/09209_diamond_dust/diamond_dust_scene_work.h"

extern void effect_task_free(void *);
extern void *effect_camera_get_slot(int);

void diamond_dust_shatter_stop(void)
{
    DiamondDustWork *work = g_scene_work;

    if (work->shardTask != 0) {
        effect_task_free(work->shardTask);
        work->shardTask = 0;
    }
}

void diamond_dust_focus_to_cam_local(float *out)
{
    float mtx[16];
    DiamondDustWork *work = g_scene_work;

    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, mtx, &work->focus);
}
