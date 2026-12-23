#include "model_particle_scene.h"

extern int D_01B0B128;
extern u8 D_01B0B130[];
extern ParticleScene9649 *D_01B0B1F8;
extern int D_01B0B200;
extern int particle_mgr_update(void *, int);
extern void MsEffectTerminate(int);
void hellfire_particle_task(void)
{
    ParticleScene9649 *w = D_01B0B1F8;
    if (particle_mgr_update(D_01B0B130, D_01B0B200) == 1 && w->acknowledged == 1) {
        MsEffectTerminate(D_01B0B128);
    }
}
