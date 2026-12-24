/* 09411 slot setup helper (104 B, 09411 @ 0x01B00E18). */

#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xD0];
    float posD0[4];
} EffSlot_09411;

extern EffSlot_09411 g_splash_part;


void klikk_appear_start_splash(void)
{
    EffSlot_09411 *s = &g_splash_part;

    particle_mgr_start(g_particle_mgr, s, 4, 0, 0, 0, 0.1f);
    s->posD0[0] = 0.0f;
    s->posD0[1] = 0.0f;
    s->posD0[2] = 0.0f;
    s->posD0[3] = 1.0f;
}
