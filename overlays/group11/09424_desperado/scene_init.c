/* Effect 09424 (Desperado): the caster fires five shots, 7 frames apart, from a point at its bone 6, each with its
 * own muzzle particles. Every impact blurs and shakes the screen. A target takes damage 12 frames after the
 * horizontal direction of that bone has come within 36 degrees of it. This file sets the scene up; the shots and the
 * hit test run as separate tasks. */
#include "shared/motion/motion_sequence.h"
#include "shared/draw/blur/blur_track.h"
#include "shared/particle/particle_shake.h"
#include "shared/particle/particle_config.h"
#include "shot.h"

extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_muzzle_follow_particle;
extern P8PObj g_muzzle_particles[];
extern DesperadoShot g_shots[];
extern s32 g_shot_delay_frames[];
extern P8Targets g_targets;
extern DesperadoTarget g_target_hit_states[];
extern u8 g_sound_follower[];
extern u8 g_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_monster_motion_seq;
extern const P8MotCmd g_monster_motion_cmds[];
extern BlurTrack g_screen_blur;
extern ParticleShake g_screen_shake;

extern void particle_mgr_init(void *, void *, void *, s32);
extern void *particle_mgr_start(void *, void *, s32, float, s32, s32, P8PObjFn);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_sound_follower_start(void *, void *, void *, s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void *desperado_get_actor_handle(void);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void desperado_main_task(P8Task *);
extern void desperado_shot_task(P8Task *);
extern void desperado_hit_scan_task(P8Task *);
extern void desperado_sync_muzzle_pobj_pos(P8PObj *);
extern void desperado_muzzle_attach_cb(P8PObj *);

s32 desperado_scene_init(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    s32 i;
    s32 n;
    P8PObj *muzzle;
    DesperadoShot *shot;
    s32 *delays;
    DesperadoTarget *hit_state;
    P8Task *t;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    muzzle = &g_muzzle_follow_particle;
    particle_mgr_start(mgr, muzzle, 0, 0.05f, 0, 0, 0);
    muzzle->on_tick = desperado_sync_muzzle_pobj_pos;

    muzzle = g_muzzle_particles;
    shot = g_shots;
    delays = g_shot_delay_frames;
    for (i = 0; i < 5; i++, shot++) {
        s32 shot_delay = *delays;
        particle_mgr_start(mgr, muzzle, 2, 0.08f, shot_delay, 0, desperado_muzzle_attach_cb);
        muzzle++;
        shot->delay = shot_delay;
        t = effect_task_alloc(desperado_shot_task);
        delays++;
        t->arg.work = shot;
        effect_task_enqueue(t);
    }

    n = g_targets.count;
    hit_state = g_target_hit_states;
    for (i = 0; i < n; i++, hit_state++) {
        hit_state->scanDelay = 0x45;
        hit_state->damageDelay = 0xC;
        hit_state->hit = 0;
    }

    effect_sound_follower_start(g_sound_follower, g_effect_oef2_data, g_sound_cmds, 0);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_motion_seq_init(-1, &g_monster_motion_seq, g_monster_motion_cmds);
    g_monster_motion_seq.handle = (sptr)desperado_get_actor_handle();
    g_monster_motion_seq.kind = 2;

    g_screen_blur.onFinish = 0;
    g_screen_blur.start = 0;
    g_screen_blur.end = 0;
    g_screen_blur.delay = 0;
    effect_screen_blur_start(&g_screen_blur, 1);
    g_screen_blur.flags |= 1;

    effect_screen_shake_start(&g_screen_shake, 1);
    g_screen_shake.curve[0][0] = 1.0f;
    g_screen_shake.curve[0][1] = 1.0f;
    g_screen_shake.curve[0][2] = 0.0f;
    g_screen_shake.curve[1][0] = 4.0f;
    g_screen_shake.curve[1][1] = 4.0f;
    g_screen_shake.curve[1][2] = 0.0f;
    g_screen_shake.remaining = 0;
    g_screen_shake.flags |= 7;

    t = effect_task_alloc(desperado_hit_scan_task);
    effect_task_enqueue(t);
    t = effect_task_alloc(desperado_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
