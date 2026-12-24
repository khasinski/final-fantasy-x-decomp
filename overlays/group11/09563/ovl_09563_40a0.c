#include "common.h"

typedef struct {
    u8 pad00[0x24];
    int frame;
    int w28;
} Evt40A0;

extern Evt40A0 *g_camera_keyframe;
extern int g_camera_keyframe_frames;
extern int g_camera_keyframe_index;

extern int scene_camera_frame_inc(void);
extern int scene_camera_apply_keyframe(Evt40A0 *);

int scene_camera_seq_step(void)
{
    int f = scene_camera_frame_inc();
    Evt40A0 *p = g_camera_keyframe;
    if (p != 0) {
        g_camera_keyframe_frames++;
        if (f == p->frame) {
            g_camera_keyframe = p + 1;
            g_camera_keyframe_frames = 0;
            g_camera_keyframe_index++;
            return scene_camera_apply_keyframe(p + 1);
        }
    }
    NO_RESULT;
}
