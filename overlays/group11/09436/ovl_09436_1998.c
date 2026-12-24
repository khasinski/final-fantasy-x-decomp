#include "common.h"
#include "externs.h"

extern u8 g_charge_orb_sound_cmds[];

extern void energy_rain_track_sword_tip(void);

void energy_rain_charge_orb_start(void) {
    u8 *s = g_scene_work;
    u8 *obj = s + 0x4C0;

    particle_mgr_start(g_particle_mgr, obj, 4, 0, 0, 0, 0.09f);
    *(float *)(obj + 0xC4) = *(float *)(s + 0x54A0);
    *(void (**)(void))(obj + 0x104) = energy_rain_track_sword_tip;
    effect_sound_seq_init(s + 0x5420, g_effect_oef2_data, g_charge_orb_sound_cmds);
    *(void **)(obj + 0x110) = s + 0x5420;
    effect_screen_fade_gray_start(s + 0x1160, 50, 0, 1.0f, 0.5f);
}
