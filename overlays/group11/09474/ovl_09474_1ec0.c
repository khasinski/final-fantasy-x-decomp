#include "common.h"

#include "../../types/Ovl09474Work.h"

extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern Ovl09474Work *g_scene;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void yojimbo_summon_particle_task(void)
{
    Ovl09474Work *s0 = g_scene;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s0->wEDC == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
