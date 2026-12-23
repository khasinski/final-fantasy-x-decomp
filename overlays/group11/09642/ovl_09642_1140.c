#include "scene.h"

extern int D_01B08FD8;
extern P8PppMgr D_01B08FE0;
extern void *D_01B09024;
extern Scene9642 *D_01B09148;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void shiva_summon_particle_task(P8Task *task)
{
    Scene9642 *w = D_01B09148;

    if (particle_mgr_update(&D_01B08FE0, D_01B09024) == 1 && w->finished == 1) {
        MsEffectTerminate(D_01B08FD8);
    }
}
