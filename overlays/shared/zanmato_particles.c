#include "shared/battle/attack/paired_scene.h"

extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern Scene9654 *g_scene;
extern int g_effect_id;

extern u32 particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void zanmato_particle_task(P8Task *task)
{
    Scene9654 *st = g_scene;
    u32 r = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (r == 1 && st->finished == r) {
        MsEffectTerminate(g_effect_id);
    }
}
