#include "ffx/oef2.h"
#include "event_camera.h"
#include "ovl_resident.h"
#include "externs.h"

extern struct Oef2Hdr *g_model_se_oef2;
extern EgoIVec g_anima_rot;
extern EgoSe g_anima_reveal_se;

extern void EgdBlur_detach(void *);
extern void EgoThTgt_clear_active(void *);
extern void EgdBlur2_detach(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoAddIVec_init(void *);

extern void MsCameraSetRoll(s32, float);
extern void MsScreenOffset(float, float);

static __inline__ void call_EgoBgVal_start_fade(ModelLight *obj, s32 mode, float speed) {
    struct {
        ModelLight *obj;
        s32 mode;
        float speed;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_EgoBgVal_start_fade_with_threshold(
    ModelLight *obj, s32 mode, float speed, float thresh
) {
    struct {
        ModelLight *obj;
        s32 mode;
        float speed;
        float thresh;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_ego_color_scalar_fade_start(
    BlurNode *obj, s32 mode, float s1, float s2
) {
    struct {
        BlurNode *obj;
        s32 mode;
        float s1;
        float s2;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.s1 = s1;
    m.s2 = s2;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void call_fn_01b118c8(EgoIVec *a, EgoIVec *b) {
    struct {
        EgoIVec *a;
        EgoIVec *b;
    } m;
    m.a = a;
    m.b = b;
    EgoAddIVec_init(&m);
}

static __inline__ void call_fn_01b08980(void *obj) {
    void *m = obj;
    EgdBlur_detach(&m);
}

static __inline__ void call_EgoThTgt_clear_active(BlurNode *obj) {
    BlurNode *m = obj;
    EgoThTgt_clear_active(&m);
}

static __inline__ void call_fn_01b09018(BlurNode *obj) {
    BlurNode *m = obj;
    EgdBlur2_detach(&m);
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

    switch (g_sym_0b18) {
        case 0:
            {
                float z = 0.0f;
                g_camera_mat.damp = 1.0f;
                g_camera_mat.target = &g_sym_08f0;
                g_bg_light.factors[3] = z;
                g_bg_light.factors[2] = z;
                g_bg_light.factors[1] = z;
                g_bg_light.factors[0] = z;
                g_bg_light.color[2] = z;
                g_bg_light.color[1] = z;
                g_bg_light.color[0] = z;
                g_camera_mat.eye = &g_sym_08f0;
                call_EgoBgVal_start_fade(&g_bg_light, 0, 0.02f);
            }
            g_sym_0b18++;
            s5->frames = 0;
            break;

        case 1:
            if (cnt >= 0x28) {
                g_sym_0b18 = 2;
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
            g_camera_mat.target = &g_sym_1fc0;
            g_camera_mat.eye = &g_sym_0de0;
            g_bg_light.factors[0] = 0.6f;
            g_bg_light.factors[2] = 0.5f;
            g_bg_light.factors[3] = 0.45f;
            g_bg_light.factors[1] = 0.45f;
            g_bg_light.color[0] = 0.6f;
            g_bg_light.color[2] = 0.5f;
            g_bg_light.color[1] = 0.45f;
            call_EgoBgVal_start_fade(&g_bg_light, 1, 0.01f);
            g_camera_mat.damp = 1.0f;
            g_sym_0b18++;
            break;

        case 91:
            g_camera_mat.damp = 0.2f;
            s5->phaseTime = 0.0f;
            MsCameraSetRoll(g_camera_mat.id, 0.47123894f);
            s5->blurZoom = 0.95f;
            g_sym_0b18++;
            break;

        case 92:
            s5->eyeOffset.v.y += 2.2f;
            if (t1C < 2.0f) {
                break;
            }
            s5->blurAlpha = (u8)(s32)((t1C - 2.0f) * 37.0f);
            if (t1C >= 3.0f) {
                g_sym_0b18++;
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
            g_camera_mat.target = &g_sym_0de0;
            g_camera_mat.eye = &g_sym_0de0;
            g_camera_mat.damp = 1.0f;
            MsCameraSetRoll(g_camera_mat.id, 0.0f);
            s5->blurAlpha = 1;
            s5->rotation.v.y = 0x1800;
            s5->shakeScale = 30.0f;
            s5->weight = 1.0f;
            s5->phaseTime = 0.0f;
            s5->blurZoom = 1.0f;
            g_sym_0b18++;

        case 11:
            call_fn_01b118c8(&s5->rotationStep, &s5->rotation);
            {
                float d = 1.0f - s5->weight;
                float f354;
                float f358;
                g_camera_mat.eye = &s5->eye;
                s5->blurAlpha = 0x55;
                g_sym_0b18++;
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
                if (s5->blurAlpha >= 3) {
                    float r = (frnd() - 1.49f) * s5->shakeScale;
                    MsScreenOffset(r, r);
                    s5->shakeScale *= 0.9f;
                    s5->blurAlpha = (u8)(s32)((float)s5->blurAlpha * 0.98f);
                    break;
                }
                MsScreenOffset(0.0f, 0.0f);
                s5->blurAlpha = 1;
                g_sym_0b18++;
            }

        case 101:
            s5->rotationStep.v.y++;
            if (s5->rotationStep.v.y >= 0x80) {
                g_sym_0b18++;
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
            g_camera_mat.target = &g_sym_0de0;
            g_camera_mat.eye = &g_sym_0de0;
            g_camera_mat.damp = 1.0f;
            s5->blurAlpha = 0x70;
            s5->bufferOffset = 1;
            g_sym_0b18++;
            break;

        case 21:
            s5->targetOffset.v.x -= 0.05f;
            s5->eyeOffset.v.x += 0.05f;
            break;

        case 60:
            ego_se_init(
                &g_anima_reveal_se, &g_sym_0b20, &g_sym_08f0,
                &g_sym_0860, g_model_se_oef2, 3
            );
            g_anima_reveal_se.flags |= 6;
            ego_se_start(&g_anima_reveal_se, 0);

            TkSetVibrateStream(7, 2, op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_VIBRATIONS, 0));

            call_fn_01b08980(&s5->blur);

            MsCameraSetRoll(g_camera_mat.id, 0.0f);
            MsCameraSetScrDpt(g_camera_mat.id, 1024.0f);

            ego_std_mat_init(
                &s5->target, &g_sym_0b20, &g_sym_08f0,
                &g_sym_22f0, &g_anima_rot, &g_sym_0890
            );

            g_camera_mat.target = &s5->target;
            s5->eye.n1 = &g_anima_rot;
            g_camera_mat.eye = &s5->eye;
            s5->targetOffset.v.x = 0.0f;
            s5->targetOffset.v.y = 0.0f;
            s5->targetOffset.v.z = 0.0f;
            s5->eyeOffset.v.x = 60.0f;
            s5->eyeOffset.v.y = -90.0f;
            s5->eyeOffset.v.z = -50.0f;
            g_camera_mat.damp = 1.0f;
            g_sym_0b18++;
            break;

        case 61:
            g_sym_0b18 = 62;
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
            call_ego_color_scalar_fade_start(&g_screen_blur, 1, 0.05f, 0.05f);
            g_sym_0b18++;
            break;

        case 63:
            break;

        case 70:
            {
                float c30 = 30.0f;
                float cm20 = -20.0f;
                float cm80 = -80.0f;
                g_sym_0b18 = 71;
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
            call_EgoBgVal_start_fade_with_threshold(&g_bg_light, 0, 0.08f, 1.0f);

            call_EgoThTgt_clear_active(&g_screen_blur);
            call_fn_01b09018(&g_screen_blur);

            {
                s32 st = g_sym_0b18;
                g_camera_mat.target = &g_sym_0de0;
                g_camera_mat.eye = &g_sym_0de0;
                s5->targetOffset.v.x = 0.0f;
                s5->targetOffset.v.y = -90.0f;
                s5->targetOffset.v.z = 0.0f;
                s5->eyeOffset.v.x = 80.0f;
                s5->eyeOffset.v.y = 50.0f;
                s5->eyeOffset.v.z = -100.0f;
                g_sym_0b18 = st + 1;
            }
            break;

        case 81:
            g_sym_0b18 = 82;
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
            g_sym_0b18++;
            g_camera_mat.target = &g_sym_0de0;
            g_camera_mat.eye = &g_sym_0de0;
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
