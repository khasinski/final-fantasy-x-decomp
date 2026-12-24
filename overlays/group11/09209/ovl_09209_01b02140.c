#include "common.h"
#include "externs.h"


extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void diamond_dust_particle_task(void)
{
    u8 *st = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && *(int *)(st + 0x62B0) == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
