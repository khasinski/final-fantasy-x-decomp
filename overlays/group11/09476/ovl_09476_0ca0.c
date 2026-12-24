#include "common.h"

#include "../../types/Ovl09476Work.h"
#include "externs.h"

extern int g_effect_id;
extern Ovl09476Work *g_scene;

extern void MsEffectTerminate(int);
extern int particle_mgr_update(void *, void *);

void wakizashi_particle_task(void)
{
    Ovl09476Work *s0 = g_scene;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s0->w3388 == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
