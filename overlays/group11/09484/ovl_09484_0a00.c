#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "p8_hit_effect.h"
/* 09484 effect init (960 B). */

#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern ScriptSlotCallback g_ovl_dat_0450[];
extern ScriptSlotCallback g_ovl_dat_04d8[];
extern P8SeqCmd g_ovl_dat_05a0[];
extern P8MotCmd g_ovl_dat_05b8[];
extern P8Targets g_ovl_dat_0608;
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_ovl_52e8;
extern P8Fade g_ovl_5310[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_53e0[];
extern void *g_ovl_ptr_79e0;

extern void blizzaga_fury_main_task(P8Task *);
extern void effect_env_tri_draw_shape1_rot094(struct ScriptWork *, int);
extern void effect_env_tri_draw_shape8_rot0(struct ScriptWork *, int);
extern int effect_target_get_chr_id(int);
extern void effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_ground_y(int);
extern int effect_target_is_flying(int);
extern int effect_targets_pick_weighted_hits(s8 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int blizzaga_fury_scene_init(void)
{
    float pos[4];
    signed char ids[16];
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;
    int delay;
    int i;

    g_ovl_ptr_79e0 = p;
    g_ovl_ptr_79e4 = p + 0x40000;
    g_ovl_ptr_5390 = p + 0x120000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_79e0, 0x40000);
    effect_targets_pick_weighted_hits(ids);
    ctx = g_ovl_53e0;
    effect_target_get_yaw(-1);

    g_ovl_dat_0450[30] = effect_env_tri_draw_shape1_rot094;
    g_ovl_dat_04d8[30] = effect_env_tri_draw_shape8_rot0;

    delay = 0;
    for (i = 0; i < g_ovl_dat_0608.total; i++, delay += 45) {
        int id = ids[i];
        float ang = op_random(3.1415927410125732f);
        float scale = op_random_p(0.2f) + 1.0f;

        effect_target_get_pos(id, pos, 5);
        if (effect_target_is_flying(id) == 0) {
            P8HitSound *hit;

            particle_mgr_start(mgr, ctx, 1, delay, 18, particle_apply_damage, scale * 0.4f);
            copy_vec(ctx->trans.f, pos);
            ctx->rot.v.y = ang;
            ctx->param.chr = effect_target_get_chr_id(id);
            hit = (P8HitSound *)(p + 0x200000) + i;
            effect_sound_seq_init(&hit->sound, g_ovl_res, g_ovl_dat_05a0);
            ctx->attachment = &hit->sound;

            ctx++;
            particle_mgr_start(mgr, ctx, 0, delay + 20, 0, 0, scale * 0.3f);
            copy_vec(ctx->trans.f, pos);
            ctx->trans.f[1] = effect_target_get_ground_y(id) - 0.5f;
            ctx->rot.v.y = ang;
            ctx->slotCallbacks = g_ovl_dat_0450;
            ctx++;
        } else {
            P8HitSound *hit;

            particle_mgr_start(mgr, ctx, 2, delay, 18, particle_apply_damage, scale * 0.3f);
            copy_vec(ctx->trans.f, pos);
            ctx->rot.v.y = ang;
            ctx->param.chr = effect_target_get_chr_id(id);
            hit = (P8HitSound *)(p + 0x200000) + i;
            effect_sound_seq_init(&hit->sound, g_ovl_res, g_ovl_dat_05a0);
            ctx->attachment = &hit->sound;
            ctx->slotCallbacks = g_ovl_dat_04d8;
            ctx++;
        }
    }

    g_ovl_dat_05b8[0].arg = delay - 45;
    effect_motion_seq_init(-1, &g_ovl_52e8, (delay - 45 > 0) ? &g_ovl_dat_05b8[0] : &g_ovl_dat_05b8[1]);

    g_ovl_ang = 0.0f;
    fade = g_ovl_5310;
    effect_screen_fade_gray_start(fade, 1.0f, 0.33f, 8, 0);
    fade->end[2] = 0.45f;
    fade++;
    effect_screen_fade_gray_start(fade, 0.33f, 1.0f, 16, delay + 40);
    fade->start[2] = 0.45f;

    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(blizzaga_fury_main_task));
    return 0;
}
