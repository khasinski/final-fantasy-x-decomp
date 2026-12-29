#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "scene_resources.h"


extern void *g_ppp_packet_buf;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];
extern PartScene9612 *g_scene_work;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void ifrit_summon_particles_task(P8Task *task)
{
    PartScene9612 *s = g_scene_work;
    int r0, r1, r2;

    r0 = particle_mgr_update(g_particle_mgr_cfg0, g_ppp_packet_buf);
    r1 = particle_mgr_update(g_particle_mgr_cfg1, 0);
    r2 = particle_mgr_update(g_particle_mgr_cfg2, 0);
    if (r0 == 1 && r1 == 1 && r2 == 1 && s->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
