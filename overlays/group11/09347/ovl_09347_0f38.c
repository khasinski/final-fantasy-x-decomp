#include "p8_motion.h"
#include "effect_script.h"
#include "p8_types.h"
#include "blur_track.h"
#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x50];
    float f50;
    float f54;
    float f58;
    u8 pad5C[0x8];
    float f64;
    u8 pad68[0x44];
    s32 wAC;
} CamObj_09347;

extern P8Motion D_01B07DD8;
extern EffectScript D_01B07D18;
extern EffectScript D_01B07D78;
extern P8PppMgr D_01B07E88;
extern void *D_01B08134;
extern void effect_task_terminate_after_delay(P8Task *);
extern BlurTrack D_01B07DF8;
extern float D_01B07E84;
extern P8PObj D_01B07ED0;
extern u8 D_01B006B0[];
extern u8 D_01B006F0[];

extern int effect_motion_seq_update(P8Motion *);
extern s32 effect_script_run(EffectScript *);
extern s32 particle_mgr_update(P8PppMgr *, void *);
extern void effect_camera_free(void);
extern void effect_target_set_visible(s32, s32);
extern void effect_target_set_transparent(s32, s32, float);
extern void effect_target_bindeff_off(s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_target_set_pos(s32, void *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern CamObj_09347 *effect_camera_get_slot(s32);
extern void effect_camera_track_set_table(void *, s32, void *, s32, s32);
extern void effect_camera_track_set_vel(void *, s32, void *, void *, s32);

void float_death_main_task(P8Task *s3)
{
    s32 a = effect_motion_seq_update(&D_01B07DD8);
    s32 b = effect_script_run(&D_01B07D18);
    s32 c = effect_script_run(&D_01B07D78);
    s32 d = particle_mgr_update(&D_01B07E88, D_01B08134);

    if (d == 1 && a == 1 && b == 1 && c == 1) {
        effect_camera_free();
        effect_target_set_visible(-1, 0);
        s3->arg.value = 3;
        s3->top->fn = effect_task_terminate_after_delay;
    }
}

void float_death_fade_out_cb(P8PObj *obj)
{
    effect_target_set_transparent(-1, 16, 0.0f);
    effect_target_bindeff_off(-1);
}

void float_death_blur_ramp_start(void)
{
    D_01B07DF8.onFinish = 0;
    D_01B07DF8.start = 0;
    D_01B07DF8.end = 80;
    D_01B07DF8.delay = 0;
    effect_screen_blur_start(&D_01B07DF8, 80);
}

void float_death_set_blur_40(void)
{
    Sg_Blur(40);
}

void float_death_rise_step(void)
{
    float v[4];

    effect_target_get_pos(-1, v, 0);
    v[1] -= 0.09f;
    effect_target_set_pos(-1, v);
}

void float_death_sink_accel_step(void)
{
    float v[4];

    effect_target_get_pos(-1, v, 0);
    D_01B07E84 += 0.005f;
    v[1] += D_01B07E84;
    effect_target_set_pos(-1, v);
}

void float_death_burst_start(void)
{
    P8PObj *s0 = &D_01B07ED0;

    particle_mgr_start(&D_01B07E88, s0, 0, 0, 8, float_death_fade_out_cb, 0.4f);
    effect_target_get_pos(-1, s0->trans.f, 1);
    s0->trans.f[1] += 5.0f;
}

void float_death_cam_track1_start(void)
{
    CamObj_09347 *cam = effect_camera_get_slot(0);
    effect_camera_track_set_table(cam, 0, D_01B006B0, 5, 24);
}

void float_death_cam_track2_start(void)
{
    CamObj_09347 *cam = effect_camera_get_slot(0);
    effect_camera_track_set_table(cam, 0, D_01B006F0, 4, 30);
}

void float_death_cam_snap_behind(void)
{
    CamObj_09347 *cam = effect_camera_get_slot(0);

    cam->f64 += 4.0f;
    cam->f50 = -0.0727f;
    cam->f54 = 14.0f;
    cam->f58 = -97.9727f;
    cam->wAC = 0;
}

void float_death_cam_ref_rise_start(void)
{
    float a[4];
    float b[4];
    CamObj_09347 *cam = effect_camera_get_slot(0);

    a[0] = 0.0f;
    a[1] = -0.36f;
    a[2] = 0.0f;
    b[0] = 0.0f;
    b[1] = 0.003f;
    b[2] = 0.0f;
    effect_camera_track_set_vel(cam, 1, a, b, 120);
}
