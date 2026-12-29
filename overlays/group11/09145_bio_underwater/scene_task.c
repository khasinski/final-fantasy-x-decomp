#include "shared/battle/effect_types.h"
/* 09145 task completion check (104 B). */

extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;
extern unsigned short g_target_shade_pulse_flags;

extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void bio_uw_main_task(P8Task *t)
{
    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && (g_target_shade_pulse_flags & 0x8000)) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
