#include "common.h"

typedef struct StepEnt {
    u8 pad00[0x24];
    int target;        /* 0x24 */
} StepEnt;             /* 0x28 */

extern StepEnt *D_01B1D4A0;
extern int D_01B1D4A4;
extern int D_01B1D4A8;

int scene_camera_frame_inc(void);
int scene_camera_apply_keyframe(StepEnt *);

int scene_camera_seq_step(void)
{
    int v;

    v = scene_camera_frame_inc();
    if (D_01B1D4A0 != 0) {
        D_01B1D4A4++;
        if (v == D_01B1D4A0->target) {
            D_01B1D4A0++;
            D_01B1D4A4 = 0;
            D_01B1D4A8++;
            return scene_camera_apply_keyframe(D_01B1D4A0);
        }
    }
}
