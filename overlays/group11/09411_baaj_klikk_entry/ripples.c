/* 09411 effect setup helper (144 B, 09411 @ 0x01B00E80). */

#include "shared/battle/effect_types.h"
#include "particle_manager.h"

extern P8PObj g_ripples_part;

extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);

void klikk_appear_start_ripples(void)
{
    P8PObj *ripples = &g_ripples_part;

    particle_mgr_start(g_particle_mgr, ripples, 0, 0.1f, 0, 0, 0);
    effect_target_get_pos(-1, ripples->trans.f, 3);
    ripples->trans.v.y -= 0.5f;
    ripples->rot.v.y = effect_target_get_yaw(-1);
    ripples->offset.v.x = -5.0f;
    ripples->offset.v.z = -5.0f;
}
