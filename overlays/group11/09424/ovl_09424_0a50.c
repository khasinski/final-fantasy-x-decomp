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


extern u8 D_01B99D80[];
extern u8 *D_01B08800;
extern u8 *D_01B08804;
extern u8 D_01B0D9B0[];
extern u8 D_01B00040[];
extern P8PppMgr D_01B08300;
extern P8PObj D_01B08340;
extern P8PObj D_01B063A0[];
extern Entry4E0 D_01B06990[];
extern s32 D_01B00568[];
extern s32 D_01B00628[];
extern Entry0C D_01B081F0[];
extern u8 D_01B082A0[];
extern u8 D_01B00580[];
extern P8Motion D_01B06358;
extern const P8MotCmd D_01B005B0[];
extern P8Motion D_01B06378;
extern const P8MotCmd D_01B005C8[];
extern BlurTrack D_01B08250;
extern ParticleShake D_01B08270;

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
extern void func_01B012A8(P8PObj *);
extern void desperado_muzzle_attach_cb(void);

s32 desperado_scene_init(void)
{
    u8 *p = D_01B99D80;
    P8PppMgr *mgr;
    s32 i;
    s32 n;
    P8PObj *e;
    Entry4E0 *p6990;
    s32 *p568;
    Entry0C *p1f0;
    P8Task *t;

    D_01B08804 = p + 0x40000;
    D_01B08800 = p;
    mgr = &D_01B08300;
    mgr->cfg = P8ParticleConfig(D_01B0D9B0, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B08800, 0x40000);
    e = &D_01B08340;
    particle_mgr_start(mgr, e, 0, 0, 0, 0, 0.05f);
    e->on_tick = func_01B012A8;

    e = D_01B063A0;
    p6990 = D_01B06990;
    p568 = D_01B00568;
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

    n = D_01B00628[1];
    p1f0 = D_01B081F0;
    for (i = 0; i < n; i++, p1f0++) {
        p1f0->w0 = 0x45;
        p1f0->w4 = 0xC;
        p1f0->w8 = 0;
    }

    effect_sound_follower_start(D_01B082A0, D_01B0D9B0, D_01B00580, 0);
    effect_motion_seq_init(-1, &D_01B06358, D_01B005B0);
    effect_motion_seq_init(-1, &D_01B06378, D_01B005C8);
    D_01B06378.handle.chr = desperado_get_actor_handle();
    D_01B06378.kind = 2;

    D_01B08250.onFinish = 0;
    D_01B08250.start = 0;
    D_01B08250.end = 0;
    D_01B08250.delay = 0;
    effect_screen_blur_start(&D_01B08250, 1);
    D_01B08250.flags |= 1;

    effect_screen_shake_start(&D_01B08270, 1);
    D_01B08270.curve[0][0] = 1.0f;
    D_01B08270.curve[0][1] = 1.0f;
    D_01B08270.curve[0][2] = 0.0f;
    D_01B08270.curve[1][0] = 4.0f;
    D_01B08270.curve[1][1] = 4.0f;
    D_01B08270.curve[1][2] = 0.0f;
    D_01B08270.remaining = 0;
    D_01B08270.flags |= 7;

    t = effect_task_alloc(desperado_hit_scan_task);
    effect_task_enqueue(t);
    t = effect_task_alloc(desperado_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
