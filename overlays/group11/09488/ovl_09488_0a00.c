#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "p8_hit_effect.h"
#include "ovl_resident.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern P8SeqCmd g_ovl_dat_0590[];
extern int g_ovl_dat_05a8[];
extern P8MotCmd g_ovl_dat_05b8[];
extern P8Targets g_ovl_dat_0608;
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_ovl_4808;
extern P8Fade g_ovl_4830[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_48f0[];
extern void *g_ovl_ptr_5bf0;
extern void *g_ovl_ptr_5bf4;

extern void effect_motion_particles_wait_done_task(P8Task *);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_model_id(int);
extern int effect_targets_pick_weighted_hits(s8 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

int flare_fury_scene_init(void)
{
    signed char ids[16];
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;
    float ang;
    int delay;
    int i;

    g_ovl_ptr_5bf0 = p;
    g_ovl_ptr_5bf4 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5bf0, 0x40000);
    effect_targets_pick_weighted_hits(ids);
    ctx = g_ovl_48f0;
    ang = effect_target_get_yaw(-1);

    delay = 0;
    for (i = 0; i < g_ovl_dat_0608.total; i++, ctx++, delay += 35) {
        int id = ids[i];
        int mode = 7;
        float scale = (op_random_p(0.2f) + 1.0f) * 0.4f;
        int kind = effect_target_get_model_id(id);
        int *tp = g_ovl_dat_05a8;
        P8HitSound *hit;

        while (*tp != -1) {
            if (*tp == kind) {
                mode = 5;
                break;
            }
            tp++;
        }

        particle_mgr_start(mgr, ctx, 0, delay, 30, particle_apply_damage, scale);
        effect_target_get_pos(id, ctx->trans.f, mode);
        ctx->rot.v.y = ang;
        ctx->trans.f[1] -= 0.5f;
        ctx->param.chr = effect_target_get_chr_id(id);
        hit = (P8HitSound *)(p + 0x140000) + i;
        effect_sound_seq_init(&hit->sound, g_ovl_res, g_ovl_dat_0590);
        ctx->attachment = &hit->sound;
    }

    g_ovl_dat_05b8[0].arg = delay - 35;
    effect_motion_seq_init(-1, &g_ovl_4808, (delay - 35 > 0) ? &g_ovl_dat_05b8[0] : &g_ovl_dat_05b8[1]);

    fade = g_ovl_4830;
    effect_screen_fade_gray_start(fade, 1.0f, 0.33f, 8, 0);
    fade->end[0] = 0.45f;
    effect_screen_fade_gray_start(fade + 1, 0.33f, 1.0f, 16, delay + 30);
    fade[1].start[0] = 0.45f;

    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
