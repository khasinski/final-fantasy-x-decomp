#include "event_particles.h"

extern int scene_camera_frame_inc(void);

/* One frame of the running camera sequence; at the end frame of a key the next one starts. */
int scene_camera_seq_step(void)
{
    int frame = scene_camera_frame_inc();
    CameraKeyframe *key = g_camera_keyframe;

    if (key != 0) {
        g_camera_keyframe_frames++;
        if (frame == key->nextFrame) {
            g_camera_keyframe = key + 1;
            g_camera_keyframe_frames = 0;
            g_camera_keyframe_index++;
            return scene_camera_apply_keyframe(key + 1);
        }
    }
    NO_RESULT;
}
