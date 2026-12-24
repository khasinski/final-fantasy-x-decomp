#include "energy_ray_short.h"
#include "model_light_fade.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x1C];
    u8 b1C;
    u8 pad1D[3];
    float f20;
} Obj1550;

extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern float g_caster_local_mtx[16];
extern Vec4 g_target_center_vec;
extern EgoVec g_camera_look_at;
extern EgoCamera g_camera;
extern Vec4 g_caster_to_target;
extern Vec4 g_beam_sweep_start;
extern Vec4 g_beam_sweep_vec;
extern void *g_caster_chr;
extern float g_caster_ground_y;
extern u8 g_target_ids;
extern s32 g_target_model_kind;
extern s32 g_target_model_id;
extern ModelLight g_bg_light;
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
extern void MsCameraSetRoll(s32 id, float val);
extern void EgoBgVal_start_fade_with_threshold(void *msg);
extern void MsScreenOffset(float a, float b);
extern void EgoCamera_free(void *msg);
extern int MsGetChrMotionLevel(int idx);

void energy_ray_short_camera_task(EgoTaskCall *call) {
    union {
        void *msg[2];
        Vec4 vec;
        LightFadeWithThreshold fade;
    } u0;
    union {
        void *msg[2];
        LightFadeWithThreshold fade;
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
            u0.msg[1] = &g_precam_scene_root;
            EgoCamera_init(u0.msg);
            MsCameraSetScrDpt(g_camera.id, 600.0f);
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
            p[1] = &g_scene_root;
            EgoVec_init(p);
            sceVu0CopyVector(&g_camera_look_at.v, &g_beam_sweep_start);
            g_camera_look_at.v.y = g_caster_ground_y;
            MsCameraSetScrDpt(g_camera.id, 600.0f);
            g_camera.frame.u120.p.parent = &g_root_mat;
            g_camera.flags |= 1;
            g_camera.frameScale.v.w = 1.0f;
            g_camera.target = &g_camera_look_at;
            sceVu0CopyVector(&g_camera.eye, &g_beam_sweep_start);
            g_camera.eye.x -= u0.vec.x * 90.0f;
            g_camera.eye.z -= u0.vec.z * 90.0f;
            g_camera.eye.y = g_caster_ground_y - 15.0f;
            id = MsGetBattleScene();
            if (id != 0x2470000) {
                if (id == 0x24A0000) {
                    g_camera.eye.x -= u0.vec.x * 30.0f;
                    g_camera.eye.z -= u0.vec.z * 30.0f;
                    g_camera.eye.y -= 100.0f;
                }
            } else {
                g_camera.eye.x -= u0.vec.x * 60.0f;
                g_camera.eye.z -= u0.vec.z * 60.0f;
                g_camera.eye.y -= 200.0f;
            }
            if (g_target_model_kind == 2) {
                g_camera.eye.y -= 20.0f;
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
            g_camera_look_at.v.x += g_camera_look_at_velocity.x;
            g_camera_look_at.v.z += g_camera_look_at_velocity.z;
            g_screen_blur.b1C = 0;
            g_screen_blur.f20 = 1.0f;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, 0.75f);
            MsCameraSetRoll(g_camera.id, 0.31415927f - g_camera_roll_remaining);
            g_camera_roll_remaining *= 0.9f;
            if (g_time >= 6.3f) {
                if (g_bg_light_restore_pending != 0) {
                    g_bg_light.factors[3] = 1.0f;
                    g_bg_light.factors[2] = 1.0f;
                    g_bg_light.factors[1] = 1.0f;
                    g_bg_light.factors[0] = 1.0f;
                    g_bg_light.color[2] = 1.0f;
                    g_bg_light.color[1] = 1.0f;
                    g_bg_light.color[0] = 1.0f;
                    u0.fade.fade.object = &g_bg_light;
                    u0.fade.fade.rate = 0.02f;
                    u0.fade.endThreshold = 1.0f;
                    u0.fade.fade.mode = 0;
                    EgoBgVal_start_fade_with_threshold(&u0.fade);
                    g_bg_light_restore_pending = 0;
                }
                g_screen_blur.b1C = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
                MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
                g_screen_shake_amplitude *= 0.9f;
                g_blur_impact_strength *= 0.9f;
            }
            if (g_time >= 6.7f) {
                g_camera_look_at.v.y -= g_camera_look_at_rise_speed;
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
                m6_3 = call->task;
                EgoListItm_unlink(&m6_3);
            }
            break;
        }
        case 100: {
            void **p;
            float distance, lookAtShift, side, lookAtSpeed, height;
            float tx, tz;

            sceVu0Normalize(&u0.vec, &g_caster_to_target);
            p = u1.msg;
            p[1] = &g_scene_root;
            u1.msg[0] = &g_camera_look_at;
            EgoVec_init(p);
            sceVu0CopyVector(&g_camera_look_at.v, &g_target_center_vec);
            MsCameraSetScrDpt(g_camera.id, 800.0f);
            {
                s32 id;
                g_camera.flags |= 1;
                g_camera.frame.u120.p.parent = &g_root_mat;
                g_camera.frameScale.v.w = 1.0f;
                g_camera.target = &g_camera_look_at;
                id = g_target_model_id;

                switch (id) {
                case 4233:
                    lookAtSpeed = -5.0f;
                    distance = -150.0f;
                    height = 40.0f;
                    lookAtShift = -80.0f;
                    side = 100.0f;
                    break;
                case 4232:
                    lookAtSpeed = 5.0f;
                    distance = -170.0f;
                    height = 40.0f;
                    lookAtShift = 80.0f;
                    side = -100.0f;
                    break;
                case 4236:
                    lookAtSpeed = 5.0f;
                    distance = -300.0f;
                    height = 40.0f;
                    lookAtShift = 80.0f;
                    side = -100.0f;
                    break;
                default:
                    switch (MsGetChrMotionLevel(g_target_ids)) {
                        case 0:
                            lookAtSpeed = 4.0f;
                            distance = -600.0f;
                            height = 40.0f;
                            lookAtShift = 100.0f;
                            side = 130.0f;
                            break;
                        case 2:
                            lookAtSpeed = 4.0f;
                            distance = -600.0f;
                            height = -50.0f;
                            lookAtShift = 100.0f;
                            side = 130.0f;
                            break;
                        default:
                            lookAtShift = 80.0f;
                            lookAtSpeed = 4.0f;
                            distance = -600.0f;
                            side = -50.0f;
                            height = 80.0f;
                            break;
                    }
                    break;
                }
            }

            sceVu0CopyVector(&g_camera.eye, &g_target_center_vec);
            g_camera.eye.x += u0.vec.x * distance;
            g_camera.eye.z += u0.vec.z * distance;
            g_camera.eye.y -= height;
            sceVu0Normalize(&u0.vec, &g_caster_to_target);
            tx = u0.vec.x;
            tz = u0.vec.z;
            u0.vec.x = tz;
            u0.vec.y = 0.0f;
            u0.vec.z = -tx;
            u0.vec.w = 0.0f;
            sceVu0ScaleVector(&u0.vec, &u0.vec, side);
            sceVu0AddVector(&g_camera.eye, &g_camera.eye, &u0.vec);
            sceVu0Normalize(&g_camera_look_at_velocity, &g_beam_sweep_vec);
            g_camera_look_at.v.x += g_camera_look_at_velocity.x * lookAtShift;
            g_camera_look_at.v.z += g_camera_look_at_velocity.z * lookAtShift;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, lookAtSpeed);
            MsCameraSetRoll(g_camera.id, 0.23561947f);
            g_camera_look_at_rise_speed = 1.0f;
            g_screen_shake_amplitude = 60.0f;
            g_blur_impact_strength = 0.5f;
            g_blur_hold_strength = 0.5f;
            g_step++;
        }
        /* fallthrough */
        case 101: {
            g_camera_look_at.v.x -= g_camera_look_at_velocity.x;
            g_camera_look_at.v.z -= g_camera_look_at_velocity.z;
            g_screen_blur.b1C = 0;
            g_screen_blur.f20 = 1.0f;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, 0.95f);
            if (g_time >= 6.3f) {
                if (g_bg_light_restore_pending != 0) {
                    LightFadeWithThreshold *fade = &u1.fade;
                    u1.fade.fade.object = &g_bg_light;
                    fade->fade.rate = 0.02f;
                    fade->endThreshold = 1.0f;
                    g_bg_light.factors[2] = 1.0f;
                    g_bg_light.factors[1] = 1.0f;
                    g_bg_light.factors[0] = 1.0f;
                    g_bg_light.color[2] = 1.0f;
                    g_bg_light.color[1] = 1.0f;
                    g_bg_light.color[0] = 1.0f;
                    g_bg_light.factors[3] = 1.0f;
                    u1.fade.fade.mode = 0;
                    EgoBgVal_start_fade_with_threshold(fade);
                    g_bg_light_restore_pending = 0;
                }
                g_screen_blur.b1C = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
                MsScreenOffset(0.0f, (frnd() - 1.49f) * g_screen_shake_amplitude);
                g_screen_shake_amplitude *= 0.9f;
                g_blur_impact_strength *= 0.9f;
            }
            if (g_time >= 6.7f) {
                g_camera_look_at.v.y -= g_camera_look_at_rise_speed;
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
                m101_3 = call->task;
                EgoListItm_unlink(&m101_3);
            }
            break;
        }
    }
}
