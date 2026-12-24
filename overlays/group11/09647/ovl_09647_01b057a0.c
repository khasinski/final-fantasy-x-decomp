#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x20];
    Vec4 pos;
} Obj0CE0;

typedef struct {
    u8 pad00[0x20];
    Vec4 pos;
    u8 pad30[0x12C];
    void *p15C;
    u8 pad160[0x7C];
    float f1DC;
    u8 pad1E0[0x60];
    void *p240;
    u8 pad244[0x1C];
    s32 id260;
    u8 flags264;
} Cam0D10;

typedef struct {
    u8 pad00[0x30];
    float rgb[3];
    u8 pad3C[0x24];
    float rgba[4];
} Obj1220;

typedef struct {
    u8 pad00[0x1C];
    u8 b1C;
    u8 pad1D[3];
    float f20;
} Obj1550;

typedef struct {
    void *p0;
    s32 i4;
    float f8;
    float fC;
} MsgF190;

extern u8 g_precam_scene_root[];
extern float g_caster_local_mtx[16];
extern Vec4 g_target_center_vec;
extern Obj0CE0 g_camera_look_at;
extern Cam0D10 g_camera;
extern Vec4 g_caster_to_target;
extern Vec4 g_beam_sweep_start;
extern Vec4 g_beam_sweep_vec;
extern void *g_caster_chr;
extern float g_caster_ground_y;
extern u8 g_target_ids;
extern s32 g_target_model_kind;
extern s32 g_target_model_id;
extern Obj1220 g_bg_light;
extern Obj1550 g_screen_blur;
extern s32 g_step;
extern s32 g_camera_step_frames;
extern s32 g_bg_light_restore_pending;
extern float g_time;
extern float g_camera_roll_remaining;
extern float g_camera_look_at_rise_speed;
extern float g_screen_shake_amplitude;
extern float g_blur_impact_strength;
extern float g_blur_hold_strength;
extern Vec4 g_camera_look_at_velocity;

extern void EgoCamera_init(void *msg);
struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *chr, float *matrix);
extern void EgoVec_init(void *msg);
extern void MsCameraSetRoll(s32 id, float val);
extern void EgoBgVal_start_fade_with_threshold(void *msg);
extern void MsScreenOffset(float a, float b);
extern void EgoCamera_free(void *msg);
extern void EgoNode_detach(void *msg);
extern void EgoListItm_unlink(void *msg);
extern int MsGetChrMotionLevel(int idx);

void energy_ray_short_camera_task(void **arg0) {
    union {
        void *msg[2];
        Vec4 vec;
        MsgF190 f190;
    } u0;
    union {
        void *msg[2];
        MsgF190 f190;
    } u1;
    void *m6_1;
    void *m6_2;
    void *m6_3;
    void *m101_1;
    void *m101_2;
    void *m101_3;

    g_time += 1.0f / 30.0f;

retry:
    switch (g_step) {
        case 0:
            u0.msg[0] = &g_camera;
            u0.msg[1] = g_precam_scene_root;
            EgoCamera_init(u0.msg);
            MsCameraSetScrDpt(g_camera.id260, 600.0f);
            Ch_SetOrgMatrix(g_caster_chr, g_caster_local_mtx);
            g_step = 4;
        /* fallthrough */
        case 4:
            g_camera_step_frames = 0;
            g_time = 4.5f;
            g_step++;
        /* fallthrough */
        case 5: {
            void **p;
            s32 id;

            if (g_target_model_kind == 1) {
                g_step = 100;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            sceVu0Normalize(&u0.vec, &g_caster_to_target);
            sceVu0Normalize(&g_camera_look_at_velocity, &g_beam_sweep_vec);
            p = u1.msg;
            u1.msg[0] = &g_camera_look_at;
            p[1] = g_sym_0a78;
            EgoVec_init(p);
            sceVu0CopyVector(&g_camera_look_at.pos, &g_beam_sweep_start);
            g_camera_look_at.pos.y = g_caster_ground_y;
            MsCameraSetScrDpt(g_camera.id260, 600.0f);
            g_camera.p15C = g_sym_0830;
            g_camera.flags264 |= 1;
            g_camera.f1DC = 1.0f;
            g_camera.p240 = &g_camera_look_at;
            sceVu0CopyVector(&g_camera.pos, &g_beam_sweep_start);
            g_camera.pos.x -= u0.vec.x * 90.0f;
            g_camera.pos.z -= u0.vec.z * 90.0f;
            g_camera.pos.y = g_caster_ground_y - 15.0f;
            id = MsGetBattleScene();
            if (id != 0x2470000) {
                if (id == 0x24A0000) {
                    g_camera.pos.x -= u0.vec.x * 30.0f;
                    g_camera.pos.z -= u0.vec.z * 30.0f;
                    g_camera.pos.y -= 100.0f;
                }
            } else {
                g_camera.pos.x -= u0.vec.x * 60.0f;
                g_camera.pos.z -= u0.vec.z * 60.0f;
                g_camera.pos.y -= 200.0f;
            }
            if (g_target_model_kind == 2) {
                g_camera.pos.y -= 20.0f;
            }
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, 20.0f);
            g_camera_roll_remaining = 0.31415927f;
            g_camera_look_at_rise_speed = 1.0f;
            g_screen_shake_amplitude = 30.0f;
            g_blur_impact_strength = 0.5f;
            g_blur_hold_strength = 0.5f;
            g_step++;
            break;
        }
        case 6: {
            g_camera_look_at.pos.x += g_camera_look_at_velocity.x;
            g_camera_look_at.pos.z += g_camera_look_at_velocity.z;
            g_screen_blur.b1C = 0;
            g_screen_blur.f20 = 1.0f;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, 0.75f);
            MsCameraSetRoll(g_camera.id260, 0.31415927f - g_camera_roll_remaining);
            g_camera_roll_remaining *= 0.9f;
            if (g_time >= 6.3f) {
                if (g_bg_light_restore_pending != 0) {
                    g_bg_light.rgba[3] = 1.0f;
                    g_bg_light.rgba[2] = 1.0f;
                    g_bg_light.rgba[1] = 1.0f;
                    g_bg_light.rgba[0] = 1.0f;
                    g_bg_light.rgb[2] = 1.0f;
                    g_bg_light.rgb[1] = 1.0f;
                    g_bg_light.rgb[0] = 1.0f;
                    u0.f190.p0 = &g_bg_light;
                    u0.f190.f8 = 0.02f;
                    u0.f190.fC = 1.0f;
                    u0.f190.i4 = 0;
                    EgoBgVal_start_fade_with_threshold(&u0.f190);
                    g_bg_light_restore_pending = 0;
                }
                g_screen_blur.b1C = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
                MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
                g_screen_shake_amplitude *= 0.9f;
                g_blur_impact_strength *= 0.9f;
            }
            if (g_time >= 6.7f) {
                g_camera_look_at.pos.y -= g_camera_look_at_rise_speed;
                g_camera_look_at_rise_speed *= 0.9f;
            }
            if (g_time >= 7.5f) {
                g_blur_hold_strength *= 0.78f;
            }
            if (g_time >= 8.0f) {
                m6_1 = &g_camera;
                EgoCamera_free(&m6_1);
                m6_2 = &g_screen_blur;
                EgoNode_detach(&m6_2);
                m6_3 = *arg0;
                EgoListItm_unlink(&m6_3);
            }
            break;
        }
        case 100: {
            void **p;
            float f20, f21, f22, f23, f24;
            float tx, tz;

            sceVu0Normalize(&u0.vec, &g_caster_to_target);
            p = u1.msg;
            p[1] = g_sym_0a78;
            u1.msg[0] = &g_camera_look_at;
            EgoVec_init(p);
            sceVu0CopyVector(&g_camera_look_at.pos, &g_target_center_vec);
            MsCameraSetScrDpt(g_camera.id260, 800.0f);
            {
                s32 id;
                g_camera.flags264 |= 1;
                g_camera.p15C = g_sym_0830;
                g_camera.f1DC = 1.0f;
                g_camera.p240 = &g_camera_look_at;
                id = g_target_model_id;

                switch (id) {
                case 4233:
                    f23 = -5.0f;
                    f20 = -150.0f;
                    f24 = 40.0f;
                    f21 = -80.0f;
                    f22 = 100.0f;
                    break;
                case 4232:
                    f23 = 5.0f;
                    f20 = -170.0f;
                    f24 = 40.0f;
                    f21 = 80.0f;
                    f22 = -100.0f;
                    break;
                case 4236:
                    f23 = 5.0f;
                    f20 = -300.0f;
                    f24 = 40.0f;
                    f21 = 80.0f;
                    f22 = -100.0f;
                    break;
                default:
                    switch (MsGetChrMotionLevel(g_target_ids)) {
                        case 0:
                            f23 = 4.0f;
                            f20 = -600.0f;
                            f24 = 40.0f;
                            f21 = 100.0f;
                            f22 = 130.0f;
                            break;
                        case 2:
                            f23 = 4.0f;
                            f20 = -600.0f;
                            f24 = -50.0f;
                            f21 = 100.0f;
                            f22 = 130.0f;
                            break;
                        default:
                            f21 = 80.0f;
                            f23 = 4.0f;
                            f20 = -600.0f;
                            f22 = -50.0f;
                            f24 = 80.0f;
                            break;
                    }
                    break;
                }
            }

            sceVu0CopyVector(&g_camera.pos, &g_target_center_vec);
            g_camera.pos.x += u0.vec.x * f20;
            g_camera.pos.z += u0.vec.z * f20;
            g_camera.pos.y -= f24;
            sceVu0Normalize(&u0.vec, &g_caster_to_target);
            tx = u0.vec.x;
            tz = u0.vec.z;
            u0.vec.x = tz;
            u0.vec.y = 0.0f;
            u0.vec.z = -tx;
            u0.vec.w = 0.0f;
            sceVu0ScaleVector(&u0.vec, &u0.vec, f22);
            sceVu0AddVector(&g_camera.pos, &g_camera.pos, &u0.vec);
            sceVu0Normalize(&g_camera_look_at_velocity, &g_beam_sweep_vec);
            g_camera_look_at.pos.x += g_camera_look_at_velocity.x * f21;
            g_camera_look_at.pos.z += g_camera_look_at_velocity.z * f21;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, f23);
            MsCameraSetRoll(g_camera.id260, 0.23561947f);
            g_camera_look_at_rise_speed = 1.0f;
            g_screen_shake_amplitude = 60.0f;
            g_blur_impact_strength = 0.5f;
            g_blur_hold_strength = 0.5f;
            g_step++;
        }
        /* fallthrough */
        case 101: {
            g_camera_look_at.pos.x -= g_camera_look_at_velocity.x;
            g_camera_look_at.pos.z -= g_camera_look_at_velocity.z;
            g_screen_blur.b1C = 0;
            g_screen_blur.f20 = 1.0f;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, 0.95f);
            if (g_time >= 6.3f) {
                if (g_bg_light_restore_pending != 0) {
                    MsgF190 *pm = &u1.f190;
                    u1.f190.p0 = &g_bg_light;
                    pm->f8 = 0.02f;
                    pm->fC = 1.0f;
                    g_bg_light.rgba[2] = 1.0f;
                    g_bg_light.rgba[1] = 1.0f;
                    g_bg_light.rgba[0] = 1.0f;
                    g_bg_light.rgb[2] = 1.0f;
                    g_bg_light.rgb[1] = 1.0f;
                    g_bg_light.rgb[0] = 1.0f;
                    g_bg_light.rgba[3] = 1.0f;
                    u1.f190.i4 = 0;
                    EgoBgVal_start_fade_with_threshold(pm);
                    g_bg_light_restore_pending = 0;
                }
                g_screen_blur.b1C = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
                MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
                g_screen_shake_amplitude *= 0.9f;
                g_blur_impact_strength *= 0.9f;
            }
            if (g_time >= 6.7f) {
                g_camera_look_at.pos.y -= g_camera_look_at_rise_speed;
                g_camera_look_at_rise_speed *= 0.9f;
            }
            if (g_time >= 7.0f) {
                g_blur_hold_strength *= 0.78f;
            }
            if (g_time >= 7.5f) {
                m101_1 = &g_camera;
                EgoCamera_free(&m101_1);
                m101_2 = &g_screen_blur;
                EgoNode_detach(&m101_2);
                m101_3 = *arg0;
                EgoListItm_unlink(&m101_3);
            }
            break;
        }
    }
}
