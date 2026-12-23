#include "common.h"

typedef struct CamSeq {
    u8 pad00[0x24];
    int target;
} CamSeq;

extern CamSeq *D_01B1DBA0;
extern int D_01B1DBA4;
extern int D_01B1DBA8;

int scene_camera_frame_inc(void);
void scene_camera_apply_keyframe(CamSeq *);

void scene_camera_seq_step(void)
{
    int cur = scene_camera_frame_inc();
    CamSeq *p = D_01B1DBA0;

    if (p != 0) {
        D_01B1DBA4++;
        if (cur == p->target) {
            D_01B1DBA0 = p + 1;
            D_01B1DBA4 = 0;
            D_01B1DBA8++;
            scene_camera_apply_keyframe(p + 1);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
    }
}
