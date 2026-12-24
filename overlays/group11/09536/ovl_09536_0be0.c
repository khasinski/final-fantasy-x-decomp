#include "p8_motion.h"
#include "p8_types.h"
/* 09536 task completion check (160 B). */

typedef struct { char pad[0x30]; unsigned short flags; } Ovl09536ColorFade_0be0;

extern P8Motion g_caster_motion_seq;
extern char g_ovl_mgr[];
extern void *g_ppp_packet_buf;
extern int g_screen_fade_in_frames_left;
extern Ovl09536ColorFade_0be0 *g_last_target_shade_pulse;

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void bio_fury_main_task(P8Task *t)
{
    int r0 = effect_motion_seq_update(&g_caster_motion_seq);
    int r1 = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);

    if (r1 == 1 && r0 == 1 && g_screen_fade_in_frames_left <= 0 && (g_last_target_shade_pulse->flags & 0x8000)) {
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
