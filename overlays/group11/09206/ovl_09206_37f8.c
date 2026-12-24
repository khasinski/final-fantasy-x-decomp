#include "three_pass_mesh_state.h"

extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern int g_ppp_packet_buf;
extern MeshEffect09206 *g_scene_work;
extern int particle_mgr_update(void *, int);
extern void MsEffectTerminate(int);
void shiva_summon_particle_task(P8Task *task)
{
    MeshEffect09206 *w = g_scene_work;
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
