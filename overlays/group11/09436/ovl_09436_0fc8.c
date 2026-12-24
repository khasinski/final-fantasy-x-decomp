#include "common.h"
#include "scene.h"

extern u32 g_effect_id;
extern u32 g_caster_motion_seq_done;

int particle_mgr_update(void *a0, void *a1);
extern void MsEffectTerminate(int);
int effect_target_get_chr_id(int a0);
int MsGetDamageLimit(u32 a0, int a1);
void effect_caster_face_target(int a0, int a1, int a2);

void energy_rain_particle_task(void)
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
