#include "shared/particle_part_scene.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"


extern int g_effect_id;
extern u8 g_particle_mgr_cfg0[];
extern void *g_ppp_packet_buf;
extern u8 g_particle_mgr_cfg1[];
extern u8 g_particle_mgr_cfg2[];
extern PartScene9348 *g_scene_work;


void ifrit_summon_particles_task(P8Task *task)
{
    PartScene9348 *s = g_scene_work;
    int r0, r1, r2;

    r0 = particle_mgr_update(g_particle_mgr_cfg0, g_ppp_packet_buf);
    r1 = particle_mgr_update(g_particle_mgr_cfg1, 0);
    r2 = particle_mgr_update(g_particle_mgr_cfg2, 0);
    if (r0 == 1 && r1 == 1 && r2 == 1 && s->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
