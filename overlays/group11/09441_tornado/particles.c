#include "scene.h"

#include "shared/battle/resident_api.h"
extern u32 g_effect_id;
extern void *g_ppp_packet_buf;

int particle_mgr_update(void *mgr, void *packet);

void tornado_particle_task(P8Task *task)
{
    SceneWork_09441 *work = g_scene;
    int particlesDone;

    if (Sg_GetPause() == 0) {
        particlesDone = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    } else {
        particlesDone = 0;
    }
    if (particlesDone == 1 && work->ready == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
