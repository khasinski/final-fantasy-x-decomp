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

extern Work62B0_09249_0bd0 *D_01B062B0;
extern u8 D_01B062C0[];
extern void *D_01B06304;
extern void effect_task_terminate_after_delay(P8Task *);
extern s32 D_01B062A4;

extern s32 particle_mgr_update(void *, void *);

void rising_actor_particles_task(P8Task *s1)
{
    Work62B0_09249_0bd0 *s0 = D_01B062B0;
    s32 r = particle_mgr_update(D_01B062C0, D_01B06304);

    if (r == 1 && s0->w558 == 1 && s0->w46C <= 0) {
        SetTaskCountdown(s1, 3, effect_task_terminate_after_delay);
    }
}

void rising_actor_work_init(void)
{
    Work62B0_09249_0bd0 *v0 = D_01B062B0;

    v0->w540 = 0;
    v0->w554 = 0;
    v0->w558 = 0;
    D_01B062A4 = 1;
}
