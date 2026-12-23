#include "p8_types.h"
/* 09288 dual-manager task completion check (148 B). */

typedef struct { char pad[0x40]; } OvlMgr_09288_0e18;

extern OvlMgr_09288_0e18 g_ovl_mgr[];
extern void *g_ppp_packet_bufs[];
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void boss_appear_main_task(P8Task *t)
{
    int r0 = particle_mgr_update(&g_ovl_mgr[0], g_ppp_packet_bufs[0]);
    int r1 = particle_mgr_update(&g_ovl_mgr[1], g_ppp_packet_bufs[1]);

    if (r0 == 1 && r1 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
