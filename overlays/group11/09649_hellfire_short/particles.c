#include "shared/particle/model_particle_scene.h"

extern int g_effect_id;
extern u8 g_particle_mgr[];
extern ParticleScene9649 *g_scene_work;
extern void *g_ppp_packet_ptr;
extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void hellfire_particle_task(P8Task *task)
{
    ParticleScene9649 *w = g_scene_work;
    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_ptr) == 1 && w->acknowledged == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
