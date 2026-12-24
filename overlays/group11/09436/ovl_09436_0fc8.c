#include "common.h"
#include "externs.h"

extern u32 g_effect_id;
extern u32 g_caster_motion_seq_done;

int particle_mgr_update(void *a0, void *a1);
extern void MsEffectTerminate(int);
int effect_target_get_chr_id(int a0);
int MsGetDamageLimit(u32 a0, int a1);
void effect_caster_face_target(int a0, int a1, int a2);

void energy_rain_particle_task(void)
{
    u8 *s0 = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (*(int *)(s0 + 0x54C8) == 1) {
            MsEffectTerminate(g_effect_id);
        }
    }
}

void energy_rain_init_state(void)
{
    u8 *s1 = g_scene_work;

    *(int *)(s1 + 0x54C0) = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
    effect_caster_face_target(*(int *)(s1 + 0x54A4), 10, 4);
    *(int *)(s1 + 0x54C8) = 0;
    *(int *)(s1 + 0x54BC) = -1;
    g_caster_motion_seq_done = 1;
}
