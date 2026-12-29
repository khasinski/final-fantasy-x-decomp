/* Effect 09519 (Gravija): init of the scene, for two enemy commands of this name; 09513 and 09595 are other effects
 * with the same name. The map gets darker, and after 60 frames one particle starts at a fixed place, turned like the
 * caster. The damage of all targets is applied 130 frames later. The caster plays three motions and a sound follows
 * it. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_config.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_motion_seq;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_gravija_particle[];
extern P8SoundFollower g_caster_sound_follower;
extern P8Fade g_screen_fades[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern float effect_target_get_yaw(int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_wait_done_task(P8Task *);

int sin_gravija_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    P8SoundFollower *obj;
    P8Fade *fade;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    ctx = g_gravija_particle;
    particle_mgr_start(mgr, ctx, 0, 0.35f, 60, 130, effect_apply_damage_all);
    ctx->offset.v.z = -70.0f;
    ctx->rot.v.y = effect_target_get_yaw(-1);
    obj = &g_caster_sound_follower;
    effect_sound_follower_start(obj, g_ovl_res, g_caster_sound_cmds, 1);
    obj->target = -1;
    fade = g_screen_fades;
    effect_screen_fade_gray_start(&fade[0], 1.0f, 0.5f, 30, 0);
    effect_screen_fade_gray_start(&fade[1], 0.5f, 1.0f, 30, 220);
    effect_set_map_color_mod(1);
    effect_motion_seq_init(-1, &g_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_wait_done_task));
    return 0;
}
