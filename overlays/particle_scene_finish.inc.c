#include "model_particle_scene.h"

extern u32 D_01B0A858;
extern P8PppMgr D_01B0A860[];
extern void *D_01B0A8A4;
extern ParticleScene9607 *D_01B0A988;

int particle_mgr_update(P8PppMgr *a0, void *a1);
extern void MsEffectTerminate(int);
void model_particle_scene_particles_task(P8Task *task)
{
    ParticleScene9607 *scene = D_01B0A988;

    if (particle_mgr_update(D_01B0A860, D_01B0A8A4) == 1) {
        if (scene->finished == 1) {
            MsEffectTerminate(D_01B0A858);
        }
    }
}
