/* Effect 09488 (Flare Fury): init of the scene, which sets up all hits of the command at once. The hits come 35
 * frames apart, each at a target picked at random, weighted by the number of hits it takes; each one is a particle
 * with sound at the target that applies the damage after 30 frames. The screen is dark red meanwhile. The task that
 * waits for the caster's motion and the particles is in shared/motion/motion_wait.c. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"
#include "shared/sound/hit_sound.h"
#include "shared/battle/resident_api.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern P8SeqCmd g_hit_sound_cmds[];
extern int g_optpos17_target_models[];
extern P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_motion_seq;
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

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
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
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

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_pick_weighted_hits(ids);
    ctx = g_hit_particles;
    ang = effect_target_get_yaw(-1);

    delay = 0;
    for (i = 0; i < g_targets.total; i++, ctx++, delay += 35) {
        int id = ids[i];
        int mode = 7;
        float scale = (op_random_p(0.2f) + 1.0f) * 0.4f;
        int kind = effect_target_get_model_id(id);
        int *tp = g_optpos17_target_models;
        P8HitSound *hit;

        while (*tp != -1) {
            if (*tp == kind) {
                mode = 5;
                break;
            }
            tp++;
        }

        particle_mgr_start(mgr, ctx, 0, scale, delay, 30, particle_apply_damage);
        effect_target_get_pos(id, ctx->trans.f, mode);
        ctx->rot.v.y = ang;
        ctx->trans.f[1] -= 0.5f;
        ctx->param.chr = effect_target_get_chr_id(id);
        hit = (P8HitSound *)(p + 0x140000) + i;
        effect_sound_seq_init(&hit->sound, g_ovl_res, g_hit_sound_cmds);
        ctx->attachment = &hit->sound;
    }

    g_caster_motion_cmds[0].arg = delay - 35;
    effect_motion_seq_init(-1, &g_motion_seq, (delay - 35 > 0) ? &g_caster_motion_cmds[0] : &g_caster_motion_cmds[1]);

    fade = g_screen_fades;
    effect_screen_fade_gray_start(fade, 1.0f, 0.33f, 8, 0);
    fade->end[0] = 0.45f;
    effect_screen_fade_gray_start(fade + 1, 0.33f, 1.0f, 16, delay + 30);
    fade[1].start[0] = 0.45f;

    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
