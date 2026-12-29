#include "camera_script.h"

int scene_camera_frame_inc(void);

int scene_camera_seq_step(void)
{
    int frame = scene_camera_frame_inc();

    if (g_camera_keyframe != 0) {
        g_camera_keyframe_frames++;
        if (frame == g_camera_keyframe->endFrame) {
            g_camera_keyframe++;
            g_camera_keyframe_frames = 0;
            g_camera_keyframe_index++;
            return scene_camera_apply_keyframe(g_camera_keyframe);
        }
    }
}
