#include "common.h"

#include "shared/yojimbo_scene.h"

extern int g_effect_id;
extern void *g_ppp_packet_buf;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void yojimbo_summon_particle_task(P8Task *task)
{
    YojimboWork *w = g_scene;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
