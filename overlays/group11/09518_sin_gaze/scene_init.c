/* Effect 09518 (Gaze): init of the scene. The map gets darker and one particle starts at the caster. After 60 frames
 * a second one starts at the first target, and the damage of all targets is applied in the same moment. If the first
 * target is an aeon, that particle is larger and the screen flashes white. The caster has a motion of its own for
 * each of its four motion levels. */
#include "shared/motion/motion_sequence.h"
#include "shared/color/color_track.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_target_sound_cmds[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd *g_caster_motion_cmds_by_level[];
extern P8Motion g_motion_seq;
extern ColorTrack g_hit_flash;
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_gaze_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern int effect_target_get_motion_level(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_wait_done_task(P8Task *);

int boss_gaze_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8Fade *fade;
    float scale;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = &g_gaze_particles[0];
    particle_mgr_start(mgr, ctx, 0, 0.8f, 0, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.v.y -= 20.0f;
    ctx->offset.v.z = -150.0f;
    {
        u8 *caster_seq = p + 0x140040;
        effect_sound_seq_init(caster_seq, g_ovl_res, g_caster_sound_cmds);
        ctx->attachment = caster_seq;
    }
    if ((unsigned int)(effect_target_get_chr_id(0) - 8) < 10) {
        scale = 0.17999999f;
        g_hit_flash.start[3] = 128;
        g_hit_flash.start[2] = 255;
        g_hit_flash.start[1] = 255;
        g_hit_flash.start[0] = 255;
        g_hit_flash.end[0] = 255;
        g_hit_flash.end[1] = 255;
        g_hit_flash.end[2] = 255;
        g_hit_flash.end[3] = 0;
        g_hit_flash.delay = 60;
        g_hit_flash.blend = 72;
        g_hit_flash.fix = 0;
        effect_color_flash_start(&g_hit_flash, 40);
    } else {
        scale = 0.12f;
    }
    ctx = &g_gaze_particles[1];
    particle_mgr_start(mgr, ctx, 1, scale, 60, 0, effect_apply_damage_all);
    effect_target_get_pos(0, &ctx->trans.v.x, 1);
    ctx->rot.v.y = effect_target_get_yaw(0);
    {
        u8 *target_seq = p + 0x140000;
        effect_sound_seq_init(target_seq, g_ovl_res, g_target_sound_cmds);
        ctx->attachment = target_seq;
    }
    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 1.0f, 0.5f, 30, 0);
    effect_screen_fade_gray_start(&fade[1], 0.5f, 1.0f, 30, 80);
    effect_set_map_color_mod(1);
    {
        int idx = effect_target_get_motion_level(-1);
        effect_motion_seq_init(-1, &g_motion_seq, g_caster_motion_cmds_by_level[idx]);
    }
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
