#include "common.h"

typedef struct {
    u8 pad00[0x24];
    int frame;
    int w28;
} Evt40A0;

extern Evt40A0 *D_01B07CD4;
extern int D_01B07CD8;
extern int D_01B07CDC;

extern int scene_camera_frame_inc(void);
extern void scene_camera_apply_keyframe(Evt40A0 *);

void scene_camera_seq_step(void)
{
    int f = scene_camera_frame_inc();
    Evt40A0 *p = D_01B07CD4;
    if (p != 0) {
        D_01B07CD8++;
        if (f == p->frame) {
            D_01B07CD4 = p + 1;
            D_01B07CD8 = 0;
            D_01B07CDC++;
            scene_camera_apply_keyframe(p + 1);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
    }
}
