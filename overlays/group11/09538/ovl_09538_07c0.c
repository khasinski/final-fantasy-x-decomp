#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "p8_hit_effect.h"
#include "ovl_resident.h"
/* 09538 effect initializer (472 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern void particle_apply_damage(P8PObj *);
extern P8SeqCmd g_ovl_dat_0360[];
extern P8MotCmd g_ovl_dat_0378[];
extern P8Targets g_ovl_info;
extern P8Motion g_ovl_dat_41f8;
extern void *g_ovl_ptr_5560;
extern void *g_ovl_ptr_5564;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int effect_targets_pick_weighted_hits(signed char *);
extern void effect_target_get_yaw(int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);

int blizzard_fury_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    signed char order[16];
    int i;
    int delay = 0;
    P8PObj *ctx;
    int d;

    g_ovl_ptr_5564 = p + 0x40000;
    g_ovl_ptr_5560 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5560, 0x40000);
    effect_targets_pick_weighted_hits(order);
    ctx = g_ovl_ctx;
    effect_target_get_yaw(-1);
    for (i = 0; i < g_ovl_info.total; i++) {
        int idx = order[i];
        P8HitSound *hit;
        float scale = op_random_p(0.2f) * 0.2f + 0.2f;
        particle_mgr_start(mgr, ctx, 0, delay, 18, particle_apply_damage, scale);
        delay += 15;
        effect_target_get_pos(idx, &ctx->trans.v.x, 5);
        ctx->param.chr = effect_target_get_chr_id(idx);
        hit = (P8HitSound *)(p + 0x140000) + i;
        effect_sound_seq_init(&hit->sound, g_ovl_res, g_ovl_dat_0360);
        ctx->attachment = &hit->sound;
        ctx++;
    }
    d = delay - 15;
    g_ovl_dat_0378[0].arg = d;
    effect_motion_seq_init(-1, &g_ovl_dat_41f8, d > 0 ? &g_ovl_dat_0378[0] : &g_ovl_dat_0378[1]);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
