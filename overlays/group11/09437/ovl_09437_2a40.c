#include "common.h"

typedef struct {
    u8 pad00[0x1F20];
    int w1F20;
} Work2A40;

extern Work2A40 *g_scene_work;
extern u8 g_effect_oef2_data[];
extern void effect_se_play(void *, int, int, int);

void blitz_ace_play_partner_voice(void)
{
    effect_se_play(g_effect_oef2_data, g_scene_work->w1F20, 0x40, 0x100);
}
