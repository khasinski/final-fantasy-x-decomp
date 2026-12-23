#include "p8_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_types.h"
#include "common.h"
#include "externs.h"

extern P8Motion g_caster_motion_seq;
extern P8Motion g_monster_motion_seq;
extern BlurTrack g_screen_blur;
extern ParticleShake g_screen_shake;
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern s32 particle_mgr_update(void *, void *);

void desperado_main_task(P8Task *a0)
{
    s32 s0 = effect_motion_seq_update(&g_caster_motion_seq);
    s32 s1 = effect_motion_seq_update(&g_monster_motion_seq);

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s0 == 1 && s1 == 1) {
        BlurTrack *o1 = &g_screen_blur;
        ParticleShake *o2 = &g_screen_shake;
        s32 c3 = 3;
        P8Task *p08;
        P8TaskFn p0a30;
        u16 t1 = o1->flags;
        u16 t2 = o2->flags;
        p0a30 = effect_task_terminate_after_delay;
        p08 = a0->top;
        *(u16 *)&o1->flags = t1 & ~1;
        *(u16 *)&o2->flags = t2 & ~4;
        a0->arg.value = c3;
        p08->fn = p0a30;
    }
}
