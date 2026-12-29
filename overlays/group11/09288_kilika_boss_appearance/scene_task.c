#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* 09288 dual-manager task completion check (148 B). */

extern P8PppMgr g_ovl_mgr[];
extern void *g_ppp_packet_bufs[];

void boss_appear_main_task(P8Task *t)
{
    int r0 = particle_mgr_update(&g_ovl_mgr[0], g_ppp_packet_bufs[0]);
    int r1 = particle_mgr_update(&g_ovl_mgr[1], g_ppp_packet_bufs[1]);

    if (r0 == 1 && r1 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
