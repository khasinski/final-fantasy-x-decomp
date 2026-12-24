#include "p8_motion.h"
#include "p8_types.h"
/* Shared 09391/09535 main update (152 B). */

extern P8Motion g_caster_motion_seq;
extern int g_screen_fade_in_remaining;
extern u8 g_ovl_mgr[];
extern void *g_ppp_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern int animated_particle_pool_get_active_count(void);

void effect_motion_particles_anim_wait_task(P8Task *task)
{
    int r = effect_motion_seq_update(&g_caster_motion_seq);

    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && r == 1 && g_screen_fade_in_remaining <= 0 && animated_particle_pool_get_active_count() == 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
