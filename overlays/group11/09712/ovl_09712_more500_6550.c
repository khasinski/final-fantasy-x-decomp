#include "common.h"

extern int D_01B1D370, D_01B1D374, D_01B1D378;
void scene_camera_frame_reset(void);
void scene_camera_apply_keyframe(int);

void scene_camera_start_script(int a)
{
    D_01B1D370 = a;
    scene_camera_frame_reset();
    D_01B1D374 = 0;
    D_01B1D378 = 0;
    scene_camera_apply_keyframe(D_01B1D370);
}
