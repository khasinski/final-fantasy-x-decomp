#include "task_transition.h"

typedef struct {
    u8 pad00[0x46C];
    s32 w46C;
    u8 pad470[0xD0];
    s32 w540;
    u8 pad544[0x10];
    s32 w554;
    s32 w558;
} Work62B0_09249_0bd0;

extern Work62B0_09249_0bd0 *g_scene_work;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern void effect_task_terminate_after_delay(P8Task *);
extern s32 g_actor_motion_seq_done;

extern s32 particle_mgr_update(void *, void *);

void rising_actor_particles_task(P8Task *s1)
{
    Work62B0_09249_0bd0 *s0 = g_scene_work;
    s32 r = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (r == 1 && s0->w558 == 1 && s0->w46C <= 0) {
        SetTaskCountdown(s1, 3, effect_task_terminate_after_delay);
    }
}

void rising_actor_work_init(void)
{
    Work62B0_09249_0bd0 *v0 = g_scene_work;

    v0->w540 = 0;
    v0->w554 = 0;
    v0->w558 = 0;
    g_actor_motion_seq_done = 1;
}
