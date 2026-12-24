#include "common.h"
#include "scene.h"

extern u32 g_effect_id;
extern u32 g_caster_motion_seq_done;

int particle_mgr_update(void *mgr, void *packet);
extern void MsEffectTerminate(int);
int effect_target_get_chr_id(int idx);
int MsGetDamageLimit(u32, int);
void effect_caster_face_target(int, int, int);

void energy_rain_particle_task(P8Task *task)
{
    EnergyRainWork *w = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (w->finished == 1) {
            MsEffectTerminate(g_effect_id);
        }
    }
}

void energy_rain_init_state(void)
{
    EnergyRainWork *w = g_scene_work;

    w->damageLimit = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
    effect_caster_face_target(w->target, 10, 4);
    w->finished = 0;
    w->afterimage = -1;
    g_caster_motion_seq_done = 1;
}
