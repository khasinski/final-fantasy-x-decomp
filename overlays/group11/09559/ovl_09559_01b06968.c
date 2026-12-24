#include "common.h"

typedef struct CamSeq {
    u8 pad00[0x24];
    int target;
} CamSeq;

extern CamSeq *g_camera_keyframe;
extern int g_camera_keyframe_frames;
extern int g_camera_keyframe_index;

int scene_camera_frame_inc(void);
int scene_camera_apply_keyframe(CamSeq *);

int scene_camera_seq_step(void)
{
    int frame = scene_camera_frame_inc();

    if (g_camera_keyframe != 0) {
        g_camera_keyframe_frames++;
        if (frame == g_camera_keyframe->target) {
            g_camera_keyframe++;
            g_camera_keyframe_frames = 0;
            g_camera_keyframe_index++;
            return scene_camera_apply_keyframe(g_camera_keyframe);
        }
    }
}
