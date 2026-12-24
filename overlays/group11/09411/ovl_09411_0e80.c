/* 09411 effect setup helper (144 B, 09411 @ 0x01B00E80). */

#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float posD0[4];
    float fE0;
    float fE4;
    float fE8;
} EffSlot_09411_0e80;

extern EffSlot_09411_0e80 g_ripples_part;

extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);

void klikk_appear_start_ripples(void)
{
    EffSlot_09411_0e80 *s = &g_ripples_part;

    particle_mgr_start(g_particle_mgr, s, 0, 0, 0, 0, 0.1f);
    effect_target_get_pos(-1, s->posD0, 3);
    s->posD0[1] -= 0.5f;
    s->fC4 = effect_target_get_yaw(-1);
    s->fE0 = -5.0f;
    s->fE8 = -5.0f;
}
