#include "p8_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0x4D0];
    s32 w4D0;
    u8 pad4D4[0xC];
} Entry4E0;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} Entry0C;


extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_muzzle_follow_particle;
extern P8PObj g_muzzle_particles[];
extern Entry4E0 g_shots[];
extern s32 g_shot_delay_frames[];
extern s32 g_targets[];
extern Entry0C g_target_hit_states[];
extern u8 g_sound_follower[];
extern u8 g_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_monster_motion_seq;
extern const P8MotCmd g_monster_motion_cmds[];
extern BlurTrack g_screen_blur;
extern ParticleShake g_screen_shake;

extern void particle_mgr_init(void *, void *, void *, s32);
extern int particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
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
extern void desperado_muzzle_attach_cb(void);

s32 desperado_scene_init(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    s32 i;
    s32 n;
    P8PObj *e;
    Entry4E0 *p6990;
    s32 *p568;
    Entry0C *p1f0;
    P8Task *t;

    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    e = &g_muzzle_follow_particle;
    particle_mgr_start(mgr, e, 0, 0, 0, 0, 0.05f);
    e->on_tick = desperado_sync_muzzle_pobj_pos;

    e = g_muzzle_particles;
    p6990 = g_shots;
    p568 = g_shot_delay_frames;
    for (i = 0; i < 5; i++, p6990++) {
        s32 val = *p568;
        particle_mgr_start(mgr, e, 2, val, 0, (void *)desperado_muzzle_attach_cb, 0.08f);
        e++;
        p6990->w4D0 = val;
        t = effect_task_alloc(desperado_shot_task);
        p568++;
        t->arg.work = p6990;
        effect_task_enqueue(t);
    }

    n = g_targets[1];
    p1f0 = g_target_hit_states;
    for (i = 0; i < n; i++, p1f0++) {
        p1f0->w0 = 0x45;
        p1f0->w4 = 0xC;
        p1f0->w8 = 0;
    }

    effect_sound_follower_start(g_sound_follower, g_effect_oef2_data, g_sound_cmds, 0);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_motion_seq_init(-1, &g_monster_motion_seq, g_monster_motion_cmds);
    g_monster_motion_seq.handle.chr = desperado_get_actor_handle();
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
