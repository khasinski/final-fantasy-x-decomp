#include "common.h"

extern int g_camera_keyframe, g_camera_keyframe_frames, g_camera_keyframe_index;
void scene_camera_frame_reset(void);
void scene_camera_apply_keyframe(int);

void scene_camera_seq_start(int a)
{
    g_camera_keyframe = a;
    scene_camera_frame_reset();
    g_camera_keyframe_frames = 0;
    g_camera_keyframe_index = 0;
    scene_camera_apply_keyframe(g_camera_keyframe);
}

void scene_camera_seq_stop(void)
{
    g_camera_keyframe = 0;
}
