#include "common.h"
#include "scene_resources.h"
#include "scene.h"

extern void MsEffectTerminate(int);
extern void effect_target_set_org_mtx(int, void *);
extern int particle_mgr_update(void *, void *);

void energy_rain_uw_particle_task(P8Task *task)
{
    EnergyRainWork *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        effect_target_set_org_mtx(-1, 0);
        MsEffectTerminate(g_effect_id);
    }
}
