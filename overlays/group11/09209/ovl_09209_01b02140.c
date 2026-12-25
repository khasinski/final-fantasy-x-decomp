#include "scene.h"
#include "externs.h"
#include "ovl_resident.h"

void diamond_dust_particle_task(P8Task *task)
{
    DiamondDustScene *scene = (DiamondDustScene *)g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && scene->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
