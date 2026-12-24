#include "energy_ray_short.h"

#include "ovl_resident.h"
#include "externs.h"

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
extern EgdBlur g_screen_blur;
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

struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *chr, float *matrix);
extern void MsCameraSetRoll(s32 id, float val);
extern void MsScreenOffset(float a, float b);
extern int MsGetChrMotionLevel(int idx);

void energy_ray_short_camera_task(EgoTaskCall *call)
{
    /* The messages of the two calls below share the stack slot of the direction. */
    union {
        struct { EgoCamera *camera; EgoNode *parent; } init;
        LightFadeWithThreshold fade;
        Vec4 direction;
    } work;

    g_time += 1.0f / 30.0f;

retry:
    switch (g_step) {
        case 0:
            work.init.camera = &g_camera;
            work.init.parent = &g_precam_scene_root;
            EgoCamera_init(&work.init);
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
            s32 id;

            if (g_target_model_kind == 1) {
                g_step = 100;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            sceVu0Normalize(&work.direction, &g_caster_to_target);
            sceVu0Normalize(&g_camera_look_at_velocity, &g_beam_sweep_vec);
            ego_vec_init(&g_camera_look_at, &g_scene_root);
            sceVu0CopyVector(&g_camera_look_at.v, &g_beam_sweep_start);
            g_camera_look_at.v.y = g_caster_ground_y;
            MsCameraSetScrDpt(g_camera.id, 600.0f);
            g_camera.frame.u120.p.parent = &g_root_mat;
            g_camera.flags |= 1;
            g_camera.frameScale.v.w = 1.0f;
            g_camera.target = &g_camera_look_at;
            sceVu0CopyVector(&g_camera.eye, &g_beam_sweep_start);
            g_camera.eye.x -= work.direction.x * 90.0f;
            g_camera.eye.z -= work.direction.z * 90.0f;
            g_camera.eye.y = g_caster_ground_y - 15.0f;
            id = MsGetBattleScene();
            if (id != 0x2470000) {
                if (id == 0x24A0000) {
                    g_camera.eye.x -= work.direction.x * 30.0f;
                    g_camera.eye.z -= work.direction.z * 30.0f;
                    g_camera.eye.y -= 100.0f;
                }
            } else {
                g_camera.eye.x -= work.direction.x * 60.0f;
                g_camera.eye.z -= work.direction.z * 60.0f;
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
            g_screen_blur.alpha = 0;
            g_screen_blur.zoom = 1.0f;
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
                    work.fade.fade.object = &g_bg_light;
                    work.fade.fade.rate = 0.02f;
                    work.fade.endThreshold = 1.0f;
                    work.fade.fade.mode = 0;
                    EgoBgVal_start_fade_with_threshold(&work.fade);
                    g_bg_light_restore_pending = 0;
                }
                g_screen_blur.alpha = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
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
                ego_camera_free(&g_camera);
                ego_node_detach(&g_screen_blur.node);
                ego_task_unlink(call->task);
            }
            break;
        }
        case 100: {
            float distance, lookAtShift, side, lookAtSpeed, height;
            float tx, tz;

            sceVu0Normalize(&work.direction, &g_caster_to_target);
            ego_vec_init(&g_camera_look_at, &g_scene_root);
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
            g_camera.eye.x += work.direction.x * distance;
            g_camera.eye.z += work.direction.z * distance;
            g_camera.eye.y -= height;
            sceVu0Normalize(&work.direction, &g_caster_to_target);
            tx = work.direction.x;
            tz = work.direction.z;
            work.direction.x = tz;
            work.direction.y = 0.0f;
            work.direction.z = -tx;
            work.direction.w = 0.0f;
            sceVu0ScaleVector(&work.direction, &work.direction, side);
            sceVu0AddVector(&g_camera.eye, &g_camera.eye, &work.direction);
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
            g_screen_blur.alpha = 0;
            g_screen_blur.zoom = 1.0f;
            sceVu0ScaleVector(&g_camera_look_at_velocity, &g_camera_look_at_velocity, 0.95f);
            if (g_time >= 6.3f) {
                if (g_bg_light_restore_pending != 0) {
                    g_bg_light.factors[3] = 1.0f;
                    g_bg_light.factors[2] = 1.0f;
                    g_bg_light.factors[1] = 1.0f;
                    g_bg_light.factors[0] = 1.0f;
                    g_bg_light.color[2] = 1.0f;
                    g_bg_light.color[1] = 1.0f;
                    g_bg_light.color[0] = 1.0f;
                    ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.02f, 1.0f);
                    g_bg_light_restore_pending = 0;
                }
                g_screen_blur.alpha = (u8)(s32)((g_blur_hold_strength + g_blur_impact_strength) * 120.0f);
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
                ego_camera_free(&g_camera);
                ego_node_detach(&g_screen_blur.node);
                ego_task_unlink(call->task);
            }
            break;
        }
    }
}
