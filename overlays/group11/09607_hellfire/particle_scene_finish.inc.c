#include "shared/particle/model_particle_scene.h"

extern u32 g_effect_id;
extern P8PppMgr g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern ParticleScene9607 *g_scene_work;

int particle_mgr_update(P8PppMgr *mgr, void *packet);
extern void MsEffectTerminate(int);
void model_particle_scene_particles_task(P8Task *task)
{
    ParticleScene9607 *scene = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (scene->finished == 1) {
            MsEffectTerminate(g_effect_id);
        }
    }
}
