#include "common.h"
#include "externs.h"
#include "ovl_resident.h"

void diamond_dust_particle_task(P8Task *task)
{
    u8 *st = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && *(int *)(st + 0x62B0) == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
