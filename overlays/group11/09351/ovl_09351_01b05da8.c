#include "common.h"

#include "ovl_resident.h"
extern void *effect_camera_get_slot(int);
extern void effect_targets_get_center_pos(void *);

void hellfire_targets_center_cam_local(void *dst)
{
    float mtx[16];
    float vec[4];
    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    effect_targets_get_center_pos(vec);
    sceVu0ApplyMatrix(dst, mtx, vec);
}
