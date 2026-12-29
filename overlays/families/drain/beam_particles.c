#include "shared/battle/effect_types.h"
/* Shared 09176/09178/09177/09179 update + rank helper (116 B + 92 B). */

extern u8 g_ovl_mgr[];
extern void *g_ppp_packet_buf;
extern int g_screen_fade_in_remaining;
extern int g_caster_absorb_damage;
extern int g_total_hit_count;

extern void effect_task_terminate_after_delay(P8Task *);
extern int particle_mgr_update(void *, void *);
extern int animated_particle_pool_get_active_count(void);

void drain_beam_particles_task(P8Task *task)
{
    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && g_screen_fade_in_remaining <= 0 && animated_particle_pool_get_active_count() == 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

int drain_beam_get_damage_tier(void)
{
    int dmg = g_caster_absorb_damage;
    int maxhp = g_total_hit_count;
    int ratio;

    if (dmg > 0 || maxhp <= 0) {
        return 0;
    }
    ratio = -dmg / maxhp;
    if (ratio < 100) {
        return 0;
    }
    if (ratio < 500) {
        return 1;
    }
    return 2;
}
