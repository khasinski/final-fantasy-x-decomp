#include "common.h"

extern int D_01B1D4A0, D_01B1D4A4, D_01B1D4A8;
void scene_camera_frame_reset(void);
void scene_camera_apply_keyframe(int);

void scene_camera_start_script(int a)
{
    D_01B1D4A0 = a;
    scene_camera_frame_reset();
    D_01B1D4A4 = 0;
    D_01B1D4A8 = 0;
    scene_camera_apply_keyframe(D_01B1D4A0);
}
