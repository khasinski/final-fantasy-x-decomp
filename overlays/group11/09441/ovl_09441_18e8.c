#include "scene.h"

#include "ovl_resident.h"
extern u32 g_effect_id;
extern void *g_ppp_packet_buf;

int particle_mgr_update(void *a0, void *a1);

void tornado_particle_task(P8Task *task)
{
    SceneWork_09441 *s0 = g_scene;
    int v1;

    if (Sg_GetPause() == 0) {
        v1 = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    } else {
        v1 = 0;
    }
    if (v1 == 1 && s0->ready == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
