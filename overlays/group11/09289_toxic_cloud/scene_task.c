#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
/* 09289 task update & completion check (284 B). */

extern P8Targets g_ovl_hdr;
extern P8Motion g_caster_motion_seq;
extern int g_ovl_timers[];
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;


void toxic_cloud_main_task(P8Task *t)
{
    int i;
    int r0;
    int r1;

    for (i = 0; i < g_ovl_hdr.count; i++) {
        if (g_ovl_timers[i] > 0) {
            if (--g_ovl_timers[i] == 0) {
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        }
    }
    r0 = effect_motion_seq_update(&g_caster_motion_seq);
    r1 = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
    if (r1 == 1 && r0 == 1) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
