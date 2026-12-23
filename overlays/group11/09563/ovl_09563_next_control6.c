#include "common.h"

extern int D_01B07CD4, D_01B07CD8, D_01B07CDC;
void scene_camera_frame_reset(void);
void scene_camera_apply_keyframe(int);

void scene_camera_seq_start(int a)
{
    D_01B07CD4 = a;
    scene_camera_frame_reset();
    D_01B07CD8 = 0;
    D_01B07CDC = 0;
    scene_camera_apply_keyframe(D_01B07CD4);
}

void scene_camera_seq_stop(void)
{
    D_01B07CD4 = 0;
}
