#include "common.h"

extern int D_01B1DBA0, D_01B1DBA4, D_01B1DBA8;
void func_01B06478(void);
void scene_camera_apply_keyframe(int);

void func_01B06918(int a)
{
    D_01B1DBA0 = a;
    func_01B06478();
    D_01B1DBA4 = 0;
    D_01B1DBA8 = 0;
    scene_camera_apply_keyframe(D_01B1DBA0);
}
