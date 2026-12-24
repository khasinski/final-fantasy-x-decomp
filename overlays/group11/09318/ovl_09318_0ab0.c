/* Effect 09318 (Stone Gaze, Cold Stare): a small scene of two particles. The first one starts after 22 frames at the
 * place where bone 14 of the caster is at that moment, together with a short gray flash of the screen. The second one
 * starts after 38 frames at the first target, turned against the caster's direction, and applies the damage to all
 * targets. */
#include "p8_motion.h"
#include "color_track.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_caster_sound_cmds[];
extern u8 g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern ColorTrack g_screen_flash;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_color_flash_start(void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void stone_gaze_attach_bone14_cb(P8PObj *);

int stone_gaze_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    float ang;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_particles[1];
    particle_mgr_start(mgr, ctx, 1, 0.2f, 22, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->on_tick = stone_gaze_attach_bone14_cb;
    effect_sound_seq_init(p + 0x140000, g_ovl_res, g_caster_sound_cmds);
    ctx->attachment = p + 0x140000;
    ctx--;
    particle_mgr_start(mgr, ctx, 0, 0.2f, 38, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 1);
    ang = effect_target_get_yaw(-1) + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    ctx->rot.v.y = ang;
    effect_sound_seq_init(p + 0x140040, g_ovl_res, g_target_sound_cmds);
    ctx->attachment = p + 0x140040;
    g_screen_flash.start[2] = 128;
    g_screen_flash.start[1] = 128;
    g_screen_flash.start[0] = 128;
    g_screen_flash.start[3] = 128;
    g_screen_flash.end[0] = 128;
    g_screen_flash.end[1] = 128;
    g_screen_flash.end[2] = 128;
    g_screen_flash.end[3] = 0;
    g_screen_flash.delay = 22;
    g_screen_flash.blend = 72;
    g_screen_flash.fix = 0;
    effect_color_flash_start(&g_screen_flash, 16);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
