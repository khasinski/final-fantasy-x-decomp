/* Effect 09362 (Death 6013): init of the scene in which the dying caster disappears. It starts the caster's motions,
 * a sound that follows the caster and one particle; a second particle starts after 152 frames and its callback lets
 * the caster fade to transparent. When motions and particles are done, the closing task makes the caster invisible. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/effect_api.h"
/* 09362 effect initializer (400 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern void quick_fade_death_dissolve_cb(P8PObj *);
extern int g_ovl_w4da0;
extern P8Motion g_caster_motion_seq;
extern P8SoundFollower g_caster_sound_follower;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particles[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;


int quick_fade_death_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8SoundFollower *obj;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_targets.chr = 20;
    g_targets.count = 0;
    effect_targets_init_field(g_ovl_w4da0);
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = g_caster_particles;
    particle_mgr_start(mgr, ctx, 0, 1.5f, 152, 0, quick_fade_death_dissolve_cb);
    effect_target_get_pos(-1, &ctx->trans.v.x, 0);
    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0.3f, 0, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v.x, 1);
    ctx->trans.v.y -= 5.0f;
    obj = &g_caster_sound_follower;
    effect_sound_follower_start(obj, res, g_caster_sound_cmds, 1);
    obj->target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(death_hide_and_terminate_task));
    return 0;
}
