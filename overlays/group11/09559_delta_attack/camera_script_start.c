#include "shared/camera_script.h"

void scene_camera_frame_reset(void);

void scene_camera_start_script(CameraKeyframe *script)
{
    g_camera_keyframe = script;
    scene_camera_frame_reset();
    g_camera_keyframe_frames = 0;
    g_camera_keyframe_index = 0;
    scene_camera_apply_keyframe(g_camera_keyframe);
}
