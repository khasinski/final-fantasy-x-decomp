#include "common.h"

extern int D_01B1D370, D_01B1D374, D_01B1D378;
void func_01B060B0(void);
void scene_camera_apply_keyframe(int);

void func_01B06550(int a)
{
    D_01B1D370 = a;
    func_01B060B0();
    D_01B1D374 = 0;
    D_01B1D378 = 0;
    scene_camera_apply_keyframe(D_01B1D370);
}
