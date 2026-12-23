#include "scene.h"

#include "ovl_resident.h"
extern u32 D_01B092D8;
extern void *D_01B09324;

int particle_mgr_update(void *a0, void *a1);

void tornado_particle_task(P8Task *task)
{
    SceneWork_09441 *s0 = D_01B093A8;
    int v1;

    if (Sg_GetPause() == 0) {
        v1 = particle_mgr_update(&D_01B092E0, D_01B09324);
    } else {
        v1 = 0;
    }
    if (v1 == 1 && s0->ready == 1) {
        MsEffectTerminate(D_01B092D8);
    }
}
