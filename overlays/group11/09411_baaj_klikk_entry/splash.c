/* 09411 slot setup helper (104 B, 09411 @ 0x01B00E18). */

#include "shared/battle/effect_types.h"
#include "particle_manager.h"

extern P8PObj g_splash_part;


void klikk_appear_start_splash(void)
{
    P8PObj *splash = &g_splash_part;

    particle_mgr_start(g_particle_mgr, splash, 4, 0.1f, 0, 0, 0);
    splash->trans.v.x = 0.0f;
    splash->trans.v.y = 0.0f;
    splash->trans.v.z = 0.0f;
    splash->trans.v.w = 1.0f;
}
