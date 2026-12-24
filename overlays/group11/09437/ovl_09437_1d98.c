#include "common.h"
#include "externs.h"

extern s32 g_partner_voice_cue_ids[];
extern s32 g_caster_motion_seq_done;
extern s32 g_partner_motion_seq_done;

extern int MsGetChrModelID(s32);
extern void effect_overdrive_slot_reset(void);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_sound_stream_cue(void *, s32, s32);

void blitz_ace_init_state(void)
{
    u8 *s1 = g_scene_work;
    s32 s0;

    effect_target_get_pos(-1, s1 + 0x1C10, 0);
    *(float *)(s1 + 0x1F10) = effect_target_get_yaw(-1);
    s0 = MsEffectChrGetLoveLoveMax();
    if (s0 >= 0) {
        s32 v;
        *(s32 *)(s1 + 0x1F18) = s0;
        *(s32 *)(s1 + 0x1F1C) = MsGetChrModelID(s0);
        v = g_partner_voice_cue_ids[s0];
        *(s32 *)(s1 + 0x1F20) = v;
        effect_sound_stream_cue(g_effect_oef2_data, v, 0);
    } else {
        *(s32 *)(s1 + 0x1F1C) = -1;
    }
    *(s32 *)(s1 + 0x1F30) = 0;
    *(s32 *)(s1 + 0x1F14) = -1;
    g_caster_motion_seq_done = 1;
    g_partner_motion_seq_done = 1;
    effect_overdrive_slot_reset();
}
