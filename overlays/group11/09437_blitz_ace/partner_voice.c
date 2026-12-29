#include "common.h"
#include "shared/blitz_ace_scene.h"

extern void effect_se_play(void *, int, int, int);

void blitz_ace_play_partner_voice(void)
{
    effect_se_play(g_effect_oef2_data, g_scene_work->partnerVoice, 0x40, 0x100);
}
