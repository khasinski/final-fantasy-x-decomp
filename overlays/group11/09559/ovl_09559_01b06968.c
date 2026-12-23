#include "common.h"

typedef struct CamSeq {
    u8 pad00[0x24];
    int target;
} CamSeq;

extern CamSeq *g_camera_keyframe;
extern int g_camera_keyframe_frames;
extern int g_camera_keyframe_index;

int scene_camera_frame_inc(void);
void scene_camera_apply_keyframe(CamSeq *);

void scene_camera_seq_step(void)
{
    int cur = scene_camera_frame_inc();
    CamSeq *p = g_camera_keyframe;

    if (p != 0) {
        g_camera_keyframe_frames++;
        if (cur == p->target) {
            g_camera_keyframe = p + 1;
            g_camera_keyframe_frames = 0;
            g_camera_keyframe_index++;
            scene_camera_apply_keyframe(p + 1);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
    }
}
