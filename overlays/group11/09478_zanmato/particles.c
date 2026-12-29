#include "shared/battle/attack/paired_scene.h"

extern u8 *g_ppp_packet_buf;
extern Scene9478 *g_scene;
extern u8 g_particle_mgr[];
extern int g_effect_id;

extern int particle_mgr_update(void *, void *);
extern void MsEffectTerminate(int);
void zanmato_particle_task(P8Task *task)
{
    Scene9478 *st = g_scene;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && st->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
