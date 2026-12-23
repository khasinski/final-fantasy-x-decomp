#include "common.h"

extern int D_01B07CD4, D_01B07CD8, D_01B07CDC;
void scene_camera_frame_reset(void);
void func_01B03FB0(int);

void func_01B04050(int a)
{
    D_01B07CD4 = a;
    scene_camera_frame_reset();
    D_01B07CD8 = 0;
    D_01B07CDC = 0;
    func_01B03FB0(D_01B07CD4);
}

void func_01B04090(void)
{
    D_01B07CD4 = 0;
}
