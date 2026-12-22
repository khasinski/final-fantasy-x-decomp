#include "scene.h"

#include "ovl_resident.h"
void *func_01B03170(int a0);

void func_01B01A88(void)
{
    SceneWork_09441 *s0 = D_01B093A8;

    s0->characterKey = func_00297C28(func_01B03170(-1), 0, 0, 0, 0, 0, 0);
}

void func_01B01AD8(void)
{
    SceneWork_09441 *s0 = D_01B093A8;

    func_00297CE8(s0->characterKey);
    s0->characterKey = -1;
}
