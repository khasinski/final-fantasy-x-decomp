#include "common.h"

extern int g_camera_keyframe, g_camera_keyframe_frames, g_camera_keyframe_index;

void scene_camera_seq_stop(void)
{
    g_camera_keyframe = 0;
}
