#include "scene_work.h"

extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern void *g_ppp_packet_buf;
extern Scene9642 *g_scene_work;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void shiva_summon_particle_task(P8Task *task)
{
    Scene9642 *work = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && work->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
