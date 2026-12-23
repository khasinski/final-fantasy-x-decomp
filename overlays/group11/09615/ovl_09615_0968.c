#include "p8_particle_setup.h"
#include "ovl_msg_types.h"
/* Overlay 09615 effect initializer (444 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 particle_apply_damage[];
extern u8 g_ovl_dat_0518[];
extern OvlHdr g_ovl_dat_0568;
extern void *g_ovl_ptr_4d20;
extern void *g_ovl_ptr_4d24;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int enemy_mighty_guard_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int i;
    int delay = 0;

    g_ovl_ptr_4d24 = p + 0x40000;
    g_ovl_ptr_4d20 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4d20, 0x40000);
    for (i = 0; i < g_ovl_dat_0568.count; i++) {
        P8PObj *ctx = &g_ovl_ctx[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, delay, 20, particle_apply_damage, 0.22f);
        delay += 15;
        effect_target_get_pos(i, &ctx->trans.v.x, 0);
        ctx->rot.v.y = effect_target_get_yaw(i);
        ctx->offset.v.z = -25.0f;
        ctx->trans.v.y -= 35.0f;
        ctx->param.chr = effect_target_get_chr_id(i);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_ovl_dat_0518);
        ctx->attachment = q;
    }
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
