#include "shared/target/target_list_scene.h"

struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
s32 particle_mgr_free(ParticleManager *s1, SceneParticle *s0)
{
    if (effect_list_remove(&s1->list, s0) == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = s1;
    _pppAllFreePObject((struct PppMngFull *)s0);
    s0->flags &= 0x7FFF;
    return 1;
}
