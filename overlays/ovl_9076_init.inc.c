#include "p8_particle_setup.h"
/* Shared 09076/09084/09092/09094 effect initializer (268 B, 4 containers). */

typedef struct {
    u8 pad00[0xD0];
    u8 bD0[0x40];
    void *w110;
} OvlCtx;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 effect_apply_damage_all[];
extern u8 g_ovl_dat_04c8[];
extern void *g_ovl_ptr_43d0;
extern void *g_ovl_ptr_43d4;
extern P8PppMgr g_ovl_mgr;
extern OvlCtx g_ovl_ctx;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int OVL_9076_FUNC(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;

    g_ovl_ptr_43d0 = p;
    {
        u8 *q;
        q = p + 0x40000;
        g_ovl_ptr_43d4 = q;
    mgr = &g_ovl_mgr;
    }
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_43d0, 0x40000);
    particle_mgr_start(mgr, &g_ovl_ctx, 0, 0, OVL_9076_ARG4, effect_apply_damage_all, OVL_9076_ARG6);
    effect_target_get_pos(0, g_ovl_ctx.bD0, 5);
    p += 0x140000;
    effect_sound_seq_init(p, g_ovl_res, g_ovl_dat_04c8);
    g_ovl_ctx.w110 = p;
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
