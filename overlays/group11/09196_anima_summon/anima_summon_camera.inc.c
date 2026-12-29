#include "shared/ego/objects.h"
#include "anima_scene.h"
#include "ffx/oef2.h"

/* Camera that looks from one matrix to another; both points have an offset. */
typedef struct EgoCamMat {
    EgoStdMat base;
    u8 pad150[0x10];
    EgoStdMat *target;          /* 0x160 */
    EgoStdMat *eye;             /* 0x164 */
    EgoVec *targetOffset;       /* 0x168 */
    EgoVec *eyeOffset;          /* 0x16C */
    float damp;                 /* 0x170 of the target, 1 = follows at once */
    int id;                     /* 0x174 of the battle camera */
} EgoCamMat;

/* Blur of the whole screen with the picture of the last frame. */
typedef struct EgdBlur {
    EgoNode node;
    u8 level;                   /* 0x1C */
    u8 pad1D[3];
    float zoom;                 /* 0x20 */
    int mode;                   /* 0x24 */
} EgdBlur;

/* Camera task of the summon scene. The scene moves the step g_camera_state to 10, 20 and so on. */
typedef struct {
    AnimaCameraTask clock;
    u32 frames;                 /* 0x20 */
    float shake;                /* 0x24 */
    float factor;               /* 0x28 */
    u8 pad2C[4];
    EgoStdMat viewFrame;        /* 0x030 */
    EgoStdMat eyeFrame;         /* 0x180 */
    EgoIVec rotation;           /* 0x2D0 */
    EgoIVec spin;               /* 0x300 added to `rotation` on every frame */
    EgoVec eyeOffset;           /* 0x330 */
    EgoVec targetOffset;        /* 0x360 */
    EgdBlur blur;               /* 0x390 */
    u8 pad3B8[8];
#ifndef SUMMON_CAMERA_DARK_ANIMA
    AnimaViewport viewport;     /* 0x3C0 */
#endif
} SummonCameraWork;

#if defined(__R5900__) && !defined(SUMMON_CAMERA_DARK_ANIMA)
/* In 09196 the camera occupies 0x01B02C50 up to g_scene_work at 0x01B032C0. */
typedef char SummonCameraLayout[
    sizeof(SummonCameraWork) == 0x670 &&
    offsetof(SummonCameraWork, viewport) == 0x3C0 ? 1 : -1];
#endif

extern struct Oef2Hdr *g_model_se_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern int g_camera_state;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoNode g_precam_effect_root;
extern EgoCamMat g_camera_mat;
extern float g_above_caster_pos_y;
extern EgoStdMat g_scene_origin_pos_mat;
extern EgoStdMat g_prop_pair_origin_mat_0;
extern EgoStdMat g_prop_pair_origin_mat_1;
extern EgoStdMat g_scene_origin_mat;
extern EgoStdMat g_prop_mat;
extern EgoIVec g_caster_rot;
extern EgoStdMat g_caster_mat;
extern EgoVec g_caster_bone_pos;
extern EgoStdMat g_target_mat;
extern EgoChr g_target_ego_chr;
extern ModelLight g_bg_light;
extern BlurNode g_screen_blur;

extern void EgoCamMat_init(void *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur_detach(void *);
extern void EgoChr_cloth_reset_thunk(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void anima_summon_viewport_start(AnimaViewport *, EgoStdMat *);

extern void MsEffectSetSpeed(int, int);
extern void MsCameraSetScrDpt(int, float);
extern void MsCameraSetRoll(int, float);
extern u32 yiGetDrawMask(void);
extern void yiSetDrawMask(u32);
extern int MsSetChrVisibleAppear(int, int);
extern int MsSetChrVisible(int, int);
extern int MsSetChrShadow(int, int);
extern int MsEffectSetMotion(int, int);
extern float frnd(void);
extern void MsScreenOffset(float, float);
extern void MsScreenOffsetID(int, float, float);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void TkSetVibrateStream(int a, int b, void *c);
extern int MsGetBattleScene(void);

static __inline__ void ego_cam_mat_init(EgoCamMat *cam, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                        EgoIVec *rotation, EgoVec *scale, EgoVec *targetOffset, EgoStdMat *target,
                                        EgoVec *eyeOffset, EgoStdMat *eye)
{
    struct {
        EgoCamMat *cam;
        EgoNode *parent;
        EgoStdMat *parentMat;
        EgoVec *position;
        EgoIVec *rotation;
        EgoVec *scale;
        EgoVec *targetOffset;
        EgoStdMat *target;
        EgoVec *eyeOffset;
        EgoStdMat *eye;
    } m;
    m.cam = cam;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    m.targetOffset = targetOffset;
    m.target = target;
    m.eyeOffset = eyeOffset;
    m.eye = eye;
    EgoCamMat_init(&m);
}

static __inline__ void ego_screen_blur_init(EgdBlur *blur, EgoNode *parent)
{
    struct { EgdBlur *blur; EgoNode *parent; } m;
    m.blur = blur;
    m.parent = parent;
    EgdBlur_init_zero_flag(&m);
}

static __inline__ void ego_screen_blur_detach(EgdBlur *blur)
{
    EgdBlur *m = blur;
    EgdBlur_detach(&m);
}

static __inline__ void ego_chr_cloth_reset(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_cloth_reset_thunk(&m);
}

#ifndef SUMMON_CAMERA_DARK_ANIMA
/* ego_chr_set_hide() of task_and_control_init.h through the forwarder of this overlay */
static __inline__ void ego_chr_set_hide_by_thunk(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide_thunk(&m);
}
#endif

void SUMMON_CAMERA_FUNC(EgoTaskCall *call)
{
    SummonCameraWork *work = call->context;
    EgoChr *aeon = &g_target_ego_chr;
    float time = work->clock.time + (1.0f / 30.0f);
    float stateTime = work->clock.stateTime + (1.0f / 30.0f);
    u32 frames = work->frames + 1;

    work->clock.time = time;
    work->clock.stateTime = stateTime;
    work->frames = frames;

    switch (g_camera_state) {
        case 0:
            MsEffectSetSpeed(g_caster_id, 0x100);
            ego_ivec_init(&work->rotation, &g_precam_scene_root);
            work->rotation.v.x = 0;
            work->rotation.v.y = 0;
            work->rotation.v.z = 0;
            ego_std_mat_init(&work->eyeFrame, &g_precam_scene_root, &g_scene_origin_mat, &g_root_pos, &work->rotation, &g_ego_unit_scale);
            work->eyeFrame.order = 1;
            ego_vec_init(&work->eyeOffset, &g_precam_scene_root);
            work->eyeOffset.v.w = 1.0f;

            ego_vec_init(&work->targetOffset, &g_precam_scene_root);
            work->targetOffset.v.w = 1.0f;

            ego_cam_mat_init(&g_camera_mat, &g_precam_scene_root, &g_root_mat, 0, 0, 0, &work->targetOffset, &g_prop_mat,
                             &work->eyeOffset, &g_root_mat);
            g_camera_mat.damp = 1.0f;
            MsCameraSetScrDpt(g_camera_mat.id, 900.0f);

            ego_screen_blur_init(&work->blur, &g_effect_root);
            work->blur.level = 0x30;
            work->blur.zoom = 1.0f;

            ego_blur_init(&g_screen_blur, &g_effect_root, &g_caster_bone_pos, &g_root_mat);

            yiSetDrawMask(yiGetDrawMask() & ~4U);

            ego_bg_val_init(&g_bg_light, &g_precam_effect_root);

            work->targetOffset.v.x = 0.0f;
            work->targetOffset.v.y = SUMMON_CAMERA_TARGET_Y;
            work->targetOffset.v.z = 0.0f;
            work->eyeOffset.v.x = 4000.0f;
            work->eyeOffset.v.y = SUMMON_CAMERA_EYE_Y;
            work->eyeOffset.v.z = -10000.0f;
            g_camera_mat.target = &g_target_mat;
            g_camera_mat.eye = &g_target_mat;
            g_camera_mat.damp = 1.0f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] =
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.0f;
            ego_bg_val_start_fade(&g_bg_light, 0, 0.02f);

            MsSetChrVisibleAppear(g_caster_id, 1);
            MsSetChrVisible(g_caster_id, 0);
            MsSetChrShadow(g_caster_id, 0);

            ego_chr_init(aeon, &g_scene_root, g_target_ids, 0);

            ego_chr_set_org_mtx(aeon, &g_target_mat);

            ego_chr_cloth_reset(aeon);

#ifndef SUMMON_CAMERA_DARK_ANIMA
            MsEffectSetMotion(g_target_ids, 0xB9);
#endif
            g_camera_state++;
            work->frames = 0;
            break;

        case 1:
            work->targetOffset.v.y += 50.0f;
            work->eyeOffset.v.z -= 600.0f;
            if (frames >= 0x28) {
                work->targetOffset.v.y = g_above_caster_pos_y * 1000.0f;
                g_camera_state = 2;
                g_camera_mat.target = &g_target_mat;
                g_camera_mat.damp = 0.003f;
            }
            break;

        case 2:
            break;

        case 90:
            work->blur.level = 1;
            MsCameraSetScrDpt(g_camera_mat.id, 650.0f);
            work->targetOffset.v.x = 0.0f;
            work->targetOffset.v.y = 90000.0f;
            work->targetOffset.v.z = 0.0f;
            work->eyeOffset.v.x = 35.0f;
            work->eyeOffset.v.y = -520.0f;
            work->eyeOffset.v.z = 35.0f;
            g_camera_mat.target = &g_prop_mat;
            g_camera_mat.eye = &g_scene_origin_pos_mat;
            g_camera_mat.damp = 1.0f;
            g_camera_state++;
            break;

        case 91:
            g_bg_light.factors[3] = 0.5f;
            g_bg_light.factors[2] = 0.5f;
            g_bg_light.factors[1] = 0.5f;
            g_bg_light.factors[0] = 0.5f;
            g_bg_light.color[2] = 0.5f;
            g_bg_light.color[1] = 0.5f;
            g_bg_light.color[0] = 0.5f;
            ego_bg_val_start_fade(&g_bg_light, 1, 0.02f);
            g_camera_mat.damp = 0.2f;
            work->clock.stateTime = 0.0f;
            MsCameraSetRoll(g_camera_mat.id, 0.47123894f);
            work->blur.zoom = 0.95f;
            g_camera_state++;
            break;

        case 92:
            work->eyeOffset.v.y += 2.2f;
            if (stateTime < 2.0f) {
                break;
            }
            work->blur.level = (int)((stateTime - 2.0f) * 37.0f);
            if (stateTime >= 3.0f) {
                g_camera_state++;
            }
            break;

        case 93:
            break;

        case 10:
            yiSetDrawMask(yiGetDrawMask() | 4U);
            MsCameraSetScrDpt(g_camera_mat.id, 330.0f);
            work->blur.level = 0;
            work->rotation.v.y -= 0x4000;
            work->targetOffset.v.y = -5.0f;
            work->targetOffset.v.x = 0.0f;
            work->targetOffset.v.z = 0.0f;
            work->eyeOffset.v.x = 0.0f;
            g_camera_mat.target = &g_scene_origin_mat;
            g_camera_mat.eye = &g_scene_origin_mat;
            g_camera_mat.damp = 1.0f;
            MsCameraSetRoll(g_camera_mat.id, 0.0f);
            work->blur.level = 0x55;
            work->shake = 30.0f;
            work->clock.stateTime = 0.0f;
            work->factor = 1.0f;
            work->blur.zoom = 1.0f;
            g_camera_state++;
        case 11:
            ego_add_ivec_init(&work->spin, &work->rotation);
            {
                float d = 1.0f - work->factor;
                work->spin.v.x = 0;
                work->spin.v.y = 0;
                work->spin.v.z = 0;
                g_camera_mat.eye = &work->eyeFrame;
                work->eyeOffset.v.y = -40.0f - d * 20.0f;
                work->eyeOffset.v.z = d * 40.0f + 30.0f;
                work->factor *= 0.85f;
                g_camera_state++;
            }
            break;

        case 12:
            break;

        case 100:
#ifdef SUMMON_CAMERA_DARK_ANIMA
            if (MsGetBattleScene() == 0x024B0005) {
                work->rotation.v.y = 0;
            }
            g_camera_state++;
#else
            g_camera_state = 101;
#endif
        case 101:
            {
                float d = 1.0f - work->factor;
                work->spin.v.y++;
                work->eyeOffset.v.y = -40.0f - d * 20.0f;
                work->eyeOffset.v.z = d * 40.0f + 30.0f;
                work->factor *= 0.9f;
                if (work->blur.level >= 3) {
                    float r = (frnd() - 1.49f) * work->shake;
                    MsScreenOffset(r, r);
                    work->shake *= 0.9f;
                    work->blur.level = (int)((float)work->blur.level * 0.98f);
                    break;
                }
                MsScreenOffset(0.0f, 0.0f);
                work->blur.level = 1;
                g_camera_state++;
            }
        case 102:
            work->spin.v.y++;
            if (work->spin.v.y >= 0x80) {
                g_camera_state++;
            }
            break;

        case 103:
            break;

        case 20:
            MsCameraSetScrDpt(g_camera_mat.id, 650.0f);
            work->targetOffset.v.y = -50.0f;
            work->eyeOffset.v.y = -55.0f;
            work->eyeOffset.v.z = 70.0f;
            work->targetOffset.v.x = 0.0f;
            work->targetOffset.v.z = 0.0f;
            work->eyeOffset.v.x = 0.0f;
            g_camera_mat.target = &g_scene_origin_pos_mat;
            g_camera_mat.eye = &g_scene_origin_pos_mat;
            g_camera_mat.damp = 1.0f;
            work->blur.level = 0x70;
            work->blur.mode = 1;
            g_camera_state++;
            break;

        case 21:
            break;

        case 30:
            {
                float c10 = -10.0f;
                float c7500 = -7500.0f;
                float c45000 = -45000.0f;
                work->eyeOffset.v.z = c45000;
                work->targetOffset.v.y = c10;
                work->eyeOffset.v.y = c7500;
                work->targetOffset.v.x = 0.0f;
                work->targetOffset.v.z = 0.0f;
                work->eyeOffset.v.x = 0.0f;
                g_camera_mat.damp = 1.0f;
                g_camera_mat.target = &g_scene_origin_pos_mat;
                g_camera_mat.eye = &g_caster_mat;
                work->blur.level = 1;
                work->blur.mode = 0;
                work->factor = 20.0f;
                MsScreenOffsetID(g_camera_mat.id, 20.0f, 0.0f);
                MsCameraSetScrDpt(g_camera_mat.id, 850.0f);
                g_camera_state++;
            }
            break;

        case 31:
            work->factor -= 0.5f;
            MsScreenOffsetID(g_camera_mat.id, work->factor, 0.0f);
            break;

        case 40:
            work->targetOffset.v.x = -100.0f;
            work->targetOffset.v.y = 0.0f;
            work->targetOffset.v.z = 120.0f;
            work->eyeOffset.v.x = 30.0f;
            work->eyeOffset.v.y = -10.0f;
            work->eyeOffset.v.z = 160.0f;
            work->blur.mode = 0;
            g_camera_mat.target = &g_prop_pair_origin_mat_1;
            g_camera_mat.eye = &g_prop_pair_origin_mat_1;
            g_camera_mat.damp = 1.0f;
            MsScreenOffset(0.0f, 0.0f);
            g_camera_state++;
            break;

        case 50:
            work->targetOffset.v.x = 100.0f;
            work->targetOffset.v.y = 0.0f;
            work->targetOffset.v.z = 100.0f;
            work->eyeOffset.v.x = -30.0f;
            work->eyeOffset.v.y = -10.0f;
            work->eyeOffset.v.z = 160.0f;
            g_camera_mat.target = &g_prop_pair_origin_mat_0;
            g_camera_mat.eye = &g_prop_pair_origin_mat_0;
            g_camera_mat.damp = 1.0f;
            g_camera_state = 51;
            break;

        case 41:
        case 51:
            work->targetOffset.v.z -= 4.0f;
            break;

        case 60:
            TkSetVibrateStream(7, 2, op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_VIBRATIONS, 0));
            g_camera_state++;
        case 61:
            ego_std_mat_init(&work->viewFrame, &g_precam_scene_root, &g_scene_origin_pos_mat, &g_root_pos, &g_caster_rot, &g_ego_unit_scale);
            work->targetOffset.v.x = 0.0f;
            work->targetOffset.v.y = 30.0f;
            work->targetOffset.v.z = 0.0f;
            g_camera_mat.target = &work->viewFrame;
            work->eyeFrame.rotationNode = &g_caster_rot;
            g_camera_mat.eye = &g_scene_origin_mat;
#ifdef SUMMON_CAMERA_DARK_ANIMA
            work->eyeOffset.v.x = 30.0f;
            work->eyeOffset.v.y = -70.0f;
            work->eyeOffset.v.z = -150.0f;
#else
            switch (MsGetBattleScene()) {
#ifndef FFX_EFFECT_JP
                case 0x01BE0000:
                case 0x01BE0001:
                case 0x01BE0002:
                case 0x01BE0003:
                case 0x01BE0004:
                case 0x01BE0005:
                case 0x01BE0006:
                case 0x01BE0007:
#endif
                case 0x02050000:
                    work->eyeOffset.v.x = 30.0f;
                    work->eyeOffset.v.y = -90.0f;
                    work->eyeOffset.v.z = -70.0f;
                    break;
                default:
                    work->eyeOffset.v.x = 30.0f;
                    work->eyeOffset.v.y = -70.0f;
                    work->eyeOffset.v.z = -200.0f;
                    break;
            }
#endif
            g_camera_mat.damp = 1.0f;
            g_camera_state++;
            break;

        case 62:
            g_camera_state = 63;
            work->targetOffset.v.y -= 0.5f;
            break;

        case 63:
            {
                float c128 = 128.0f;
                g_screen_blur.bufferOffset = 0;
                g_screen_blur.fade.currentColor[2] = c128;
                g_screen_blur.fade.currentColor[1] = c128;
                g_screen_blur.fade.currentColor[0] = c128;
                g_screen_blur.fade.currentColor[3] = 0.0f;
                g_screen_blur.fade.targetColor[2] = c128;
                g_screen_blur.fade.targetColor[1] = c128;
                g_screen_blur.fade.targetColor[0] = c128;
                g_screen_blur.fade.targetColor[3] = 78.0f;
                g_screen_blur.fade.currentScalar = 1.0f;
                g_screen_blur.fade.targetScalar = 0.975f;
            }
            ego_blur_start_fade(&g_screen_blur, 1, 0.05f, 0.05f);
            work->targetOffset.v.y -= 0.5f;
            g_camera_state++;
        case 64:
            work->targetOffset.v.y -= 0.5f;
            break;

        case 70:
            g_camera_state = 71;
            work->viewFrame.parent = &g_root_mat;
            work->viewFrame.positionNode = &g_caster_bone_pos;
            work->eyeOffset.v.x = 30.0f;
            work->eyeOffset.v.y = -20.0f;
            work->eyeOffset.v.z = -80.0f;
            work->targetOffset.v.y = 0.0f;
            work->clock.stateTime = 0.0f;
            break;

        case 71:
            if (stateTime >= 2.0f) {
#ifdef SUMMON_CAMERA_DARK_ANIMA
                g_camera_state = 72;
#else
                ego_chr_set_hide_by_thunk(aeon, 0);
                MsEffectSetMotion(g_target_ids, 0xB8);
                anima_summon_viewport_start(&work->viewport, &g_target_mat);
                g_camera_state++;
#endif
            }
            break;

        case 72:
            break;

        case 80:
            g_screen_blur.fade.targetColor[2] = 128.0f;
            g_screen_blur.fade.targetColor[1] = 128.0f;
            g_screen_blur.fade.targetColor[3] = 0.0f;
            g_screen_blur.fade.targetColor[0] = 128.0f;
            ego_blur_start_fade(&g_screen_blur, 1, 0.05f, 0.05f);
            g_camera_state++;
            break;

        case 81:
            g_camera_state = 82;
            break;

        case 82:
            break;

        case 110:
            MsCameraSetScrDpt(g_camera_mat.id, 1024.0f);
            MsScreenOffset(0.0f, 0.0f);
            work->targetOffset.v.x = 0.0f;
            work->targetOffset.v.y = -70.0f;
            work->targetOffset.v.z = 0.0f;
            work->eyeOffset.v.x = 50.0f;
            work->eyeOffset.v.y = -150.0f;
            work->eyeOffset.v.z = -100.0f;
            g_camera_mat.target = &g_scene_origin_pos_mat;
            g_camera_mat.eye = &g_scene_origin_mat;
            g_camera_mat.damp = 0.1f;
            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.01f, 1.0f);
            g_camera_state++;
            break;

        case 111:
            {
                float c128 = 128.0f;
                float c32 = 32.0f;
                float c60 = 60.0f;
                g_screen_blur.fade.currentColor[3] = c32;
                g_screen_blur.fade.targetColor[2] = c128;
                g_screen_blur.fade.targetColor[1] = c128;
                g_screen_blur.fade.targetColor[0] = c128;
                g_screen_blur.fade.targetColor[3] = c60;
                g_screen_blur.fade.currentScalar = 0.85f;
                g_screen_blur.fade.targetScalar = 0.97f;
            }
            ego_blur_start_fade(&g_screen_blur, 1, 0.1f, 0.1f);
            work->frames = 0;
            g_camera_state++;
        case 112:
            if (work->frames >= 0x4B) {
                g_screen_blur.fade.targetScalar = 0.9f;
                g_screen_blur.fade.targetColor[3] = 0.0f;
                ego_blur_start_fade(&g_screen_blur, 1, (1.0f / 15.0f), (1.0f / 15.0f));
                work->frames = 0;
                g_camera_state++;
            }
            break;

        case 113:
            break;

        case 10000:
            ego_blur_detach(&g_screen_blur);
            ego_blur_free(&g_screen_blur);
            ego_screen_blur_detach(&work->blur);
            ego_task_unlink(call->task);
            break;
    }
}
