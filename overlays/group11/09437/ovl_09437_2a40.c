#include "common.h"

typedef struct {
    u8 pad00[0x1F20];
    int w1F20;
} Work2A40;

extern Work2A40 *D_01B0A5F0;
extern u8 D_01B12470[];
extern void effect_se_play(void *, int, int, int);

void blitz_ace_play_partner_voice(void)
{
    effect_se_play(D_01B12470, D_01B0A5F0->w1F20, 0x40, 0x100);
}
