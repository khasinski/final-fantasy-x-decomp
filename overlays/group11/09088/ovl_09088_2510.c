#include "scene.h"

extern void func_00267530(void *);

s32 ovl_09088_2510(ParticleManager *s1, SceneParticle *s0)
{
    if (func_01B02820(&s1->list, s0) == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = s1;
    func_00267530(s0);
    s0->flags &= 0x7FFF;
    return 1;
}
