#include "p8_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_types.h"
#include "common.h"
#include "externs.h"

extern P8Motion D_01B06358;
extern P8Motion D_01B06378;
extern BlurTrack D_01B08250;
extern ParticleShake D_01B08270;
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern s32 particle_mgr_update(void *, void *);

void desperado_main_task(P8Task *a0)
{
    s32 s0 = effect_motion_seq_update(&D_01B06358);
    s32 s1 = effect_motion_seq_update(&D_01B06378);

    if (particle_mgr_update(D_01B08300, D_01B08804) == 1 && s0 == 1 && s1 == 1) {
        BlurTrack *o1 = &D_01B08250;
        ParticleShake *o2 = &D_01B08270;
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
