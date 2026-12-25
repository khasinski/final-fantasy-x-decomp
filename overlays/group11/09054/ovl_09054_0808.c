/* Effect 09054 (Haste): also Hastega, Chocobo Feather and Chocobo Wing. Starts one particle part with its own sound
 * for every hit in the target list, each 15 frames after the one before; 20 frames into a part its target gets the
 * hit result. The effect ends when all particles are done. Also used by 09058 (Slow, Slowga, Silver and Gold
 * Hourglass), which has its own particle data. */
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern void particle_apply_damage(P8PObj *);
extern u8 g_target_sound_cmds[];
extern int g_ovl_w41a0;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_target_particles[];

extern u8 *MsGetTargetRandomList(int, int *, int);
extern void particle_mgr_init(void *, void *, void *, int);
extern int effect_targets_find_chr_index(int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);

int effect_random_targets_staggered_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int n;
    u8 *list;
    int i;
    int delay = 0;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    list = MsGetTargetRandomList(g_ovl_w41a0, &n, 0);
    for (i = 0; i < n; i++) {
        int idx = effect_targets_find_chr_index(list[i]);
        P8PObj *ctx = &g_target_particles[i];
        u8 *q;
        particle_mgr_start(mgr, ctx, 0, 0.12f, delay, 20, particle_apply_damage);
        delay += 15;
        effect_target_get_pos(idx, &ctx->trans.v.x, 5);
        ctx->trans.v.y -= 3.0f;
        ctx->rot.v.y = effect_target_get_yaw(idx);
        ctx->param.chr = effect_target_get_chr_id(idx);
        q = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(q, g_ovl_res, g_target_sound_cmds);
        ctx->attachment = q;
    }
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
