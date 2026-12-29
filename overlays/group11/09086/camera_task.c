#include "ffx/oef2.h"
#include "camera.h"
#include "shared/ego/objects.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern struct Oef2Hdr *g_model_se_oef2;
extern EgoIVec g_anima_rot;
extern EgoSe g_anima_reveal_se;

extern void EgoThTgt_clear_active(void *);

extern void MsCameraSetRoll(s32, float);
extern void MsScreenOffset(float, float);

static __inline__ void call_EgoThTgt_clear_active(BlurNode *obj) {
    BlurNode *m = obj;
    EgoThTgt_clear_active(&m);
}

void anima_summon_event_camera_task(EgoTaskCall *arg0) {
    AnimaEventCamera *s5 = arg0->context;
    float t18;
    float t1C;
    u32 cnt;

    t18 = s5->elapsed + (1.0f / 30.0f);
    t1C = s5->phaseTime + (1.0f / 30.0f);
    cnt = s5->frames + 1;
    s5->elapsed = t18;
    s5->phaseTime = t1C;
    s5->frames = cnt;

    switch (g_camera_state) {
        case 0:
            {
                float z = 0.0f;
                g_camera_mat.damp = 1.0f;
                g_camera_mat.target = &g_root_mat;
                g_bg_light.factors[3] = z;
                g_bg_light.factors[2] = z;
                g_bg_light.factors[1] = z;
                g_bg_light.factors[0] = z;
                g_bg_light.color[2] = z;
                g_bg_light.color[1] = z;
                g_bg_light.color[0] = z;
                g_camera_mat.eye = &g_root_mat;
                ego_bg_val_start_fade(&g_bg_light, 0, 0.02f);
            }
            g_camera_state++;
            s5->frames = 0;
            break;

        case 1:
            if (cnt >= 0x28) {
                g_camera_state = 2;
            }
            break;

        case 2:
            s5->targetOffset.v.y -= 4.0f;
            break;

        case 90:
            s5->targetOffset.v.x = 0.0f;
            s5->targetOffset.v.y = 90000.0f;
            s5->targetOffset.v.z = 0.0f;
            s5->eyeOffset.v.x = 0.0f;
            s5->eyeOffset.v.y = -500.0f;
            s5->eyeOffset.v.z = -35.0f;
            g_camera_mat.target = &g_prop_mat;
            g_camera_mat.eye = &g_scene_origin_pos_mat;
            g_bg_light.factors[0] = 0.6f;
            g_bg_light.factors[2] = 0.5f;
            g_bg_light.factors[3] = 0.45f;
            g_bg_light.factors[1] = 0.45f;
            g_bg_light.color[0] = 0.6f;
            g_bg_light.color[2] = 0.5f;
            g_bg_light.color[1] = 0.45f;
            ego_bg_val_start_fade(&g_bg_light, 1, 0.01f);
            g_camera_mat.damp = 1.0f;
            g_camera_state++;
            break;

        case 91:
            g_camera_mat.damp = 0.2f;
            s5->phaseTime = 0.0f;
            MsCameraSetRoll(g_camera_mat.id, 0.47123894f);
            s5->blur.zoom = 0.95f;
            g_camera_state++;
            break;

        case 92:
            s5->eyeOffset.v.y += 2.2f;
            if (t1C < 2.0f) {
                break;
            }
            s5->blur.alpha = (u8)(s32)((t1C - 2.0f) * 37.0f);
            if (t1C >= 3.0f) {
                g_camera_state++;
            }
            break;

        case 93:
            break;

        case 10:
            yiSetDrawMask(yiGetDrawMask() | 4U);
            s5->targetOffset.v.y = -5.0f;
            s5->targetOffset.v.x = 0.0f;
            s5->targetOffset.v.z = 0.0f;
            s5->eyeOffset.v.x = 0.0f;
            g_camera_mat.target = &g_scene_origin_pos_mat;
            g_camera_mat.eye = &g_scene_origin_pos_mat;
            g_camera_mat.damp = 1.0f;
            MsCameraSetRoll(g_camera_mat.id, 0.0f);
            s5->blur.alpha = 1;
            s5->rotation.v.y = 0x1800;
            s5->shakeScale = 30.0f;
            s5->weight = 1.0f;
            s5->phaseTime = 0.0f;
            s5->blur.zoom = 1.0f;
            g_camera_state++;

        case 11:
            ego_add_ivec_init(&s5->rotationStep, &s5->rotation);
            {
                float d = 1.0f - s5->weight;
                float f354;
                float f358;
                g_camera_mat.eye = &s5->eye;
                s5->blur.alpha = 0x55;
                g_camera_state++;
                f354 = -40.0f - d * 20.0f;
                f358 = d * 90.0f + 80.0f;
                s5->eyeOffset.v.z = f358;
                s5->weight *= 0.85f;
                s5->eyeOffset.v.y = f354;
            }
            break;

        case 12:
            break;

        case 100:
            {
                float d = 1.0f - s5->weight;
                s5->rotationStep.v.y++;
                s5->eyeOffset.v.y = -40.0f - d * 20.0f;
                s5->eyeOffset.v.z = d * 90.0f + 80.0f;
                s5->weight *= 0.85f;
                if (s5->blur.alpha >= 3) {
                    float r = (frnd() - 1.49f) * s5->shakeScale;
                    MsScreenOffset(r, r);
                    s5->shakeScale *= 0.9f;
                    s5->blur.alpha = (u8)(s32)((float)s5->blur.alpha * 0.98f);
                    break;
                }
                MsScreenOffset(0.0f, 0.0f);
                s5->blur.alpha = 1;
                g_camera_state++;
            }

        case 101:
            s5->rotationStep.v.y++;
            if (s5->rotationStep.v.y >= 0x80) {
                g_camera_state++;
            }
            break;

        case 102:
            break;

        case 20:
            MsCameraSetRoll(g_camera_mat.id, 0.15707964f);
            MsCameraSetScrDpt(g_camera_mat.id, 400.0f);
            s5->targetOffset.v.x = -18.0f;
            s5->targetOffset.v.y = -55.0f;
            s5->targetOffset.v.z = 0.0f;
            s5->eyeOffset.v.x = 18.0f;
            s5->eyeOffset.v.y = -50.0f;
            s5->eyeOffset.v.z = 68.0f;
            g_camera_mat.target = &g_scene_origin_pos_mat;
            g_camera_mat.eye = &g_scene_origin_pos_mat;
            g_camera_mat.damp = 1.0f;
            s5->blur.alpha = 0x70;
            s5->blur.bufferOffset = 1;
            g_camera_state++;
            break;

        case 21:
            s5->targetOffset.v.x -= 0.05f;
            s5->eyeOffset.v.x += 0.05f;
            break;

        case 60:
            ego_se_init(
                &g_anima_reveal_se, &g_scene_root, &g_root_mat,
                &g_root_pos, g_model_se_oef2, 3
            );
            g_anima_reveal_se.flags |= 6;
            ego_se_start(&g_anima_reveal_se, 0);

            TkSetVibrateStream(7, 2, op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_VIBRATIONS, 0));

            ego_screen_blur_detach(&s5->blur);

            MsCameraSetRoll(g_camera_mat.id, 0.0f);
            MsCameraSetScrDpt(g_camera_mat.id, 1024.0f);

            ego_std_mat_init(
                &s5->target, &g_scene_root, &g_root_mat,
                &g_anima_bone_pos.position, &g_anima_rot, &g_ego_unit_scale
            );

            g_camera_mat.target = &s5->target;
            s5->eye.rotationNode = &g_anima_rot;
            g_camera_mat.eye = &s5->eye;
            s5->targetOffset.v.x = 0.0f;
            s5->targetOffset.v.y = 0.0f;
            s5->targetOffset.v.z = 0.0f;
            s5->eyeOffset.v.x = 60.0f;
            s5->eyeOffset.v.y = -90.0f;
            s5->eyeOffset.v.z = -50.0f;
            g_camera_mat.damp = 1.0f;
            g_camera_state++;
            break;

        case 61:
            g_camera_state = 62;
        case 62:
            g_screen_blur.bufferOffset = 0;
            g_screen_blur.fade.currentColor[2] = 128.0f;
            g_screen_blur.fade.currentColor[1] = 128.0f;
            g_screen_blur.fade.currentColor[0] = 128.0f;
            g_screen_blur.fade.currentColor[3] = 0.0f;
            g_screen_blur.fade.targetColor[2] = 128.0f;
            g_screen_blur.fade.targetColor[1] = 128.0f;
            g_screen_blur.fade.targetColor[0] = 128.0f;
            g_screen_blur.fade.targetColor[3] = 78.0f;
            g_screen_blur.fade.currentScalar = 1.0f;
            g_screen_blur.fade.targetScalar = 0.975f;
            ego_blur_start_fade(&g_screen_blur, 1, 0.05f, 0.05f);
            g_camera_state++;
            break;

        case 63:
            break;

        case 70:
            {
                float c30 = 30.0f;
                float cm20 = -20.0f;
                float cm80 = -80.0f;
                g_camera_state = 71;
                s5->eyeOffset.v.z = cm80;
                s5->eyeOffset.v.x = c30;
                s5->eyeOffset.v.y = cm20;
                s5->targetOffset.v.y = 0.0f;
            }
            break;

        case 71:
            break;

        case 80:
            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[3] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.08f, 1.0f);

            call_EgoThTgt_clear_active(&g_screen_blur);
            ego_blur_detach(&g_screen_blur);

            {
                s32 st = g_camera_state;
                g_camera_mat.target = &g_scene_origin_pos_mat;
                g_camera_mat.eye = &g_scene_origin_pos_mat;
                s5->targetOffset.v.x = 0.0f;
                s5->targetOffset.v.y = -90.0f;
                s5->targetOffset.v.z = 0.0f;
                s5->eyeOffset.v.x = 80.0f;
                s5->eyeOffset.v.y = 50.0f;
                s5->eyeOffset.v.z = -100.0f;
                g_camera_state = st + 1;
            }
            break;

        case 81:
            g_camera_state = 82;
            break;

        case 82:
            break;

        case 110:
            MsCameraSetScrDpt(g_camera_mat.id, 1024.0f);
            MsScreenOffset(0.0f, 0.0f);
            s5->targetOffset.v.x = 0.0f;
            s5->targetOffset.v.y = -70.0f;
            s5->targetOffset.v.z = 0.0f;
            s5->eyeOffset.v.x = 40.0f;
            s5->eyeOffset.v.y = -120.0f;
            s5->eyeOffset.v.z = -50.0f;
            g_camera_mat.damp = 0.1f;
            s5->frames = 0;
            g_camera_state++;
            g_camera_mat.target = &g_scene_origin_pos_mat;
            g_camera_mat.eye = &g_scene_origin_pos_mat;
            s5->weight = 1.0f;
            break;

        case 111:
            if (cnt >= 0xF) {
                s5->eyeOffset.v.z = s5->weight * 75.0f + -125.0f;
                s5->weight *= 0.9f;
            }
            break;

        case 10000:
            ego_task_unlink(arg0->task);
            break;
    }
}
