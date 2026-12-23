#include "common.h"

extern int D_01B1DA80, D_01B1DA84, D_01B1DA88;
void scene_camera_frame_reset(void);
void scene_camera_apply_keyframe(int);

void scene_camera_start_script(int a)
{
    D_01B1DA80 = a;
    scene_camera_frame_reset();
    D_01B1DA84 = 0;
    D_01B1DA88 = 0;
    scene_camera_apply_keyframe(D_01B1DA80);
}
