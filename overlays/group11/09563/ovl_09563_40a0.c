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
extern void func_01B03FB0(Evt40A0 *);

void func_01B040A0(void)
{
    int f = scene_camera_frame_inc();
    Evt40A0 *p = D_01B07CD4;
    if (p != 0) {
        D_01B07CD8++;
        if (f == p->frame) {
            D_01B07CD4 = p + 1;
            D_01B07CD8 = 0;
            D_01B07CDC++;
            func_01B03FB0(p + 1);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
    }
}
