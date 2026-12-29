/* Effect 09425: plays motions on the caster and the first target, starts two particle effects at the caster and
 * changes the colour of the screen for a while. During the second particle effect the caster and the target fade out
 * together within 45 frames. The scene works on field characters instead of battle characters, and no battle command
 * uses it. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern const P8MotCmd g_caster_motion_cmds[];
extern const P8MotCmd g_target_motion_cmds[];
extern P8Targets g_ovl_cfg;
extern u8 dual_fade_death_dissolve_cb[];
extern int g_ovl_w4820;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_target_motion_seq;
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern void effect_se_play(void *, int, int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void dual_fade_death_main_task(P8Task *);

int dual_fade_death_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;

    g_ppp_packet_buf = p + 0x40000;
    g_ovl_cfg.chr = 20;
    g_ovl_cfg.ids[0] = 21;
    g_particle_heap_buf = p;
    g_ovl_cfg.count = 1;
    effect_targets_init_field(g_ovl_w4820);
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_caster_particles[1];
    particle_mgr_start(mgr, ctx, 1, 0.35f, 120, 110, dual_fade_death_dissolve_cb);
    effect_target_get_pos(-1, &ctx->trans.v.x, 3);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 10.0f;
    ctx--;
    particle_mgr_start(mgr, ctx, 0, 0.15f, 0, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 1.0f;
    fade = g_screen_fades;
    effect_screen_fade_gray_start(fade, 1.0f, 0.5f, 90, 0);
    fade->end[0] = 0.75f;
    fade++;
    effect_screen_fade_gray_start(fade, 0.5f, 1.0f, 32, 280);
    fade->start[0] = 0.75f;
    effect_set_map_color_mod(1);
    effect_se_play(res, 0, 64, 256);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_motion_seq_init(0, &g_target_motion_seq, g_target_motion_cmds);
    effect_task_enqueue(effect_task_alloc(dual_fade_death_main_task));
    return 0;
}
