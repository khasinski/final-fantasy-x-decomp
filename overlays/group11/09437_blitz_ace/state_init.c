#include "common.h"
#include "shared/blitz_ace_scene.h"

extern s32 g_partner_voice_cue_ids[];
extern s32 g_caster_motion_seq_done;
extern s32 g_partner_motion_seq_done;

extern int MsGetChrModelID(s32);
extern void effect_overdrive_slot_reset(void);
extern float effect_target_get_yaw(s32);
extern void effect_sound_stream_cue(void *, s32, s32);

void blitz_ace_init_state(void)
{
    BlitzAceWork *w = g_scene_work;
    s32 partner;

    effect_target_get_pos(-1, &w->origin, 0);
    w->yaw = effect_target_get_yaw(-1);
    partner = MsEffectChrGetLoveLoveMax();
    if (partner >= 0) {
        s32 v;
        w->partner = partner;
        w->partnerModel = MsGetChrModelID(partner);
        v = g_partner_voice_cue_ids[partner];
        w->partnerVoice = v;
        effect_sound_stream_cue(g_effect_oef2_data, v, 0);
    } else {
        w->partnerModel = -1;
    }
    w->finished = 0;
    w->afterimage = -1;
    g_caster_motion_seq_done = 1;
    g_partner_motion_seq_done = 1;
    effect_overdrive_slot_reset();
}
