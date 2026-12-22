#include "p8_particle_setup.h"
/* Shared 09054/09058 effect initializer (452 B, 2 containers). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 particle_apply_damage[];
extern u8 g_ovl_dat_0360[];
extern int g_ovl_w41a0;
extern void *g_ovl_ptr_4b70;
extern void *g_ovl_ptr_4b74;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];

extern u8 *MsGetTargetRandomList(int, int *, int);
extern void particle_mgr_init(void *, void *, void *, int);
extern int fn_ovl_0b68(int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void fn_ovl_0d90(int, void *, int);
extern float fn_ovl_0c68(int);
extern int fn_ovl_0b40(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void fn_ovl_07b0(P8Task *);

int ovl_09054_0808(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int n;
    u8 *list;
    int i;
    int delay = 0;

    g_ovl_ptr_4b74 = p + 0x40000;
    g_ovl_ptr_4b70 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_4b70, 0x40000);
    list = MsGetTargetRandomList(g_ovl_w41a0, &n, 0);
    for (i = 0; i < n; i++) {
        int idx = fn_ovl_0b68(list[i]);
        P8PObj *ctx = &g_ovl_ctx[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, delay, 20, particle_apply_damage, 0.12f);
        delay += 15;
        fn_ovl_0d90(idx, &ctx->trans.v.x, 5);
        ctx->trans.v.y -= 3.0f;
        ctx->rot.v.y = fn_ovl_0c68(idx);
        ctx->param.chr = fn_ovl_0b40(idx);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_ovl_dat_0360);
        ctx->attachment = q;
    }
    effect_task_enqueue(effect_task_alloc(fn_ovl_07b0));
    return 0;
}
