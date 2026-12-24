#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x5730];
    int w5730;
} Ovl09493Work_0f18;

extern Ovl09493Work_0f18 *g_scene_work;

extern void MsEffectTerminate(int);
extern void effect_target_set_org_mtx(int, void *);
extern int particle_mgr_update(void *, void *);

void energy_rain_uw_particle_task(void)
{
    Ovl09493Work_0f18 *s0 = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s0->w5730 == 1) {
        effect_target_set_org_mtx(-1, 0);
        MsEffectTerminate(g_effect_id);
    }
}
