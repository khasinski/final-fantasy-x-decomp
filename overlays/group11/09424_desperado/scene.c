#include "shared/motion/motion_sequence.h"
#include "shared/draw/blur/blur_track.h"
#include "shared/particle/particle_shake.h"
#include "shared/battle/effect_types.h"
#include "common.h"
#include "effect_runtime.h"

extern P8Motion g_caster_motion_seq;
extern P8Motion g_monster_motion_seq;
extern BlurTrack g_screen_blur;
extern ParticleShake g_screen_shake;
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern s32 particle_mgr_update(void *, void *);

void desperado_main_task(P8Task *task)
{
    s32 casterDone = effect_motion_seq_update(&g_caster_motion_seq);
    s32 monsterDone = effect_motion_seq_update(&g_monster_motion_seq);

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && casterDone == 1 && monsterDone == 1) {
        g_screen_blur.flags &= ~1;
        g_screen_shake.flags &= ~4;
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
