/* 09411 dual slot setup (248 B, 09411 @ 0x01B00D20). */

#include "shared/battle/effect_types.h"
#include "particle_manager.h"

extern P8PObj g_spray_parts[2];

extern void klikk_appear_attach_opt2_cb(P8PObj *);

void klikk_appear_start_spray(void)
{
    P8PObj *spray = &g_spray_parts[0];

    particle_mgr_start(g_particle_mgr, spray, 2, 0.02f, 0, 0, 0);
    spray->on_tick = klikk_appear_attach_opt2_cb;
    spray->offset.v.x = 3000.0f;
    spray->offset.v.y = 100.0f;
    spray->offset.v.z = 650.0f;

    spray++;
    particle_mgr_start(g_particle_mgr, spray, 2, 0.02f, 0, 0, 0);
    spray->on_tick = klikk_appear_attach_opt2_cb;
    spray->offset.v.x = 3000.0f;
    spray->offset.v.y = 100.0f;
    spray->offset.v.z = -650.0f;
}
