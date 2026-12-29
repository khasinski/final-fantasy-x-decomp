#include "shared/diamond_dust_scene.h"
#include "scene_globals.h"
#include "shared/battle/resident_api.h"

void diamond_dust_particle_task(P8Task *task)
{
    DiamondDustScene *scene = (DiamondDustScene *)g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && scene->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
