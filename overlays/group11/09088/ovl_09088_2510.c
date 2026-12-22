#include "scene.h"

struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
s32 ovl_09088_2510(ParticleManager *s1, SceneParticle *s0)
{
    if (effect_list_remove(&s1->list, s0) == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = s1;
    _pppAllFreePObject((struct PppMngFull *)s0);
    s0->flags &= 0x7FFF;
    return 1;
}
