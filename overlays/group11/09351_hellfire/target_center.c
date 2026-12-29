#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

void hellfire_targets_center_cam_local(void *dst)
{
    float mtx[16];
    float vec[4];
    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    effect_targets_get_center_pos(vec);
    sceVu0ApplyMatrix(dst, mtx, vec);
}
