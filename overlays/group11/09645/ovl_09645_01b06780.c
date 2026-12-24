#include "anima_summon.h"

#include "ovl_resident.h"

/* Camera of the summoning of Anima; no code of the overlay starts this version. */

extern struct Oef2Hdr *g_sound_oef2;
extern s32 g_caster_id;                  /* battle id of the caster */
extern u8 g_target_ids;
extern EgoVec g_root_pos;               /* default position */
extern EgoVec g_ego_unit_scale;               /* default scale */
extern EgoStdMat g_root_mat;            /* world */
extern s32 g_camera_state;                  /* state */
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;              /* parent of the drawn objects */
extern EgoNode g_precam_effect_root;
extern EgoCamMat g_camera_mat;
extern EgoStdMat g_scene_origin_pos_mat;
extern EgoStdMat g_scene_origin_mat;
extern EgoStdMat g_anima_mat;
extern EgoIVec g_caster_rot;
extern EgoVec g_caster_bone_pos;
extern EgoStdMat g_target_mat;
extern EgoChr g_target_ego_chr;               /* Anima */
extern ModelLight g_bg_light;
extern BlurNode g_screen_blur;

extern void anima_summon_viewport_start(void *, EgoStdMat *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur_detach(void *);
extern void EgdBlur2_free(void *);
extern void EgdBlur2_detach(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void dark_anima_summon_battle_effect_init(void *);

extern void MsEffectSetSpeed(s32, s32);
extern int MsSetChrVisibleAppear(s32, s32);
extern int MsSetChrShadow(s32, s32);
extern void MsScreenOffset(float, float);

static __inline__ void simple_blur_init(EgdBlur *blur, EgoNode *parent)
{
    struct { EgdBlur *blur; EgoNode *parent; } m;
    m.blur = blur;
    m.parent = parent;
    EgdBlur_init_zero_flag(&m);
}

static __inline__ void simple_blur_free(EgdBlur *blur)
{
    EgdBlur *m = blur;
    EgdBlur_detach(&m);
}

static __inline__ void blur_detach(BlurNode *blur)
{
    BlurNode *m = blur;
    EgdBlur2_detach(&m);
}

static __inline__ void blur_free(BlurNode *blur)
{
    BlurNode *m = blur;
    EgdBlur2_free(&m);
}

static __inline__ void chr_set_hide(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide_thunk(&m);
}

static __inline__ void cam_mat_init(EgoCamMat *cam, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                    EgoIVec *rotation, EgoVec *scale, EgoVec *eye, EgoStdMat *eyeFrame,
                                    EgoVec *target, EgoStdMat *targetFrame)
{
    struct {
        EgoCamMat *cam;
        EgoNode *parent;
        EgoStdMat *parentMat;
        EgoVec *position;
        EgoIVec *rotation;
        EgoVec *scale;
        EgoVec *eye;
        EgoStdMat *eyeFrame;
        EgoVec *target;
        EgoStdMat *targetFrame;
    } m;
    m.cam = cam;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    m.eye = eye;
    m.eyeFrame = eyeFrame;
    m.target = target;
    m.targetFrame = targetFrame;
    dark_anima_summon_battle_effect_init(&m);
}

void unused_anima_summon_camera_task(EgoTaskCall *call)
{
    AnimaCamera *camera = call->context;
    EgoChr *anima = &g_target_ego_chr;
    s32 count;

    camera->time += (1.0f / 30.0f);
    camera->phaseTime += (1.0f / 30.0f);
    camera->frames++;

    switch (g_camera_state) {
    case 60:
        MsEffectSetSpeed(g_caster_id, 0x100);
        TkSetVibrateStream(7, 2, op_oef2_a_get(g_sound_oef2, 5, 0));
        MsSetChrVisibleAppear(g_caster_id, 1);
        MsSetChrVisible(g_caster_id, 0);
        MsSetChrShadow(g_caster_id, 0);

        ego_chr_set_org_mtx(anima, &g_target_mat);
        ego_ivec_init(&camera->rotation, &g_precam_scene_root);
        camera->rotation.v.x = 0;
        camera->rotation.v.y = 0;
        camera->rotation.v.z = 0;
        ego_std_mat_init(&camera->frame, &g_precam_scene_root, &g_scene_origin_mat, &g_root_pos, &camera->rotation, &g_ego_unit_scale);
        camera->frame.order = 1;
        ego_vec_init(&camera->target, &g_precam_scene_root);
        camera->target.v.w = 1.0f;
        ego_vec_init(&camera->eye, &g_precam_scene_root);
        camera->eye.v.w = 1.0f;

        cam_mat_init(&g_camera_mat, &g_precam_scene_root, &g_root_mat, 0, 0, 0, &camera->eye, &g_anima_mat, &camera->target,
                     &g_root_mat);
        g_camera_mat.damp = 1.0f;
        MsCameraSetScrDpt(g_camera_mat.id, 900.0f);

        ego_bg_val_init(&g_bg_light, &g_precam_effect_root);
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
        ego_bg_val_start_fade(&g_bg_light, 0, 1.0f);

        ego_std_mat_init(&camera->casterFrame, &g_precam_scene_root, &g_scene_origin_pos_mat, &g_root_pos, &g_caster_rot, &g_ego_unit_scale);
        camera->frame.n1 = &g_caster_rot;
        camera->eye.v.x = 0.0f;
        camera->eye.v.y = 30.0f;
        camera->eye.v.z = 0.0f;
        g_camera_mat.eyeFrame = &camera->casterFrame;
        g_camera_mat.targetFrame = &g_scene_origin_mat;
        switch (MsGetBattleScene()) {
            case 0x01BE0000:
            case 0x01BE0001:
            case 0x01BE0002:
            case 0x01BE0003:
            case 0x01BE0004:
            case 0x01BE0005:
            case 0x01BE0006:
            case 0x01BE0007:
            case 0x02050000:
                camera->target.v.x = 30.0f;
                camera->target.v.y = -90.0f;
                camera->target.v.z = -70.0f;
                break;
            default:
                camera->target.v.x = 30.0f;
                camera->target.v.y = -70.0f;
                camera->target.v.z = -200.0f;
                break;
        }
        {
            u8 *list = MsGetBattleList(0xB, &count);
            s32 i;
            for (i = 0; i < count; i++) {
                MsSetChrVisible(*list++, 0);
            }
        }
        g_camera_mat.damp = 1.0f;
        g_camera_state++;
        break;

    case 61:
        simple_blur_init(&camera->blur, &g_effect_root);
        camera->blur.alpha = 0x30;
        camera->blur.scale = 1.0f;
        ego_blur_init(&g_screen_blur, &g_effect_root, &g_caster_bone_pos, &g_root_mat);
        g_camera_state++;
        break;

    case 62:
        camera->eye.v.y -= 0.5f;
        g_camera_state++;
        break;

    case 63:
        g_screen_blur.bufferOffset = 0;
        g_screen_blur.fade.currentColor[0] = g_screen_blur.fade.currentColor[1] = g_screen_blur.fade.currentColor[2] = 128.0f;
        g_screen_blur.fade.currentColor[3] = 0.0f;
        g_screen_blur.fade.targetColor[0] = g_screen_blur.fade.targetColor[1] = g_screen_blur.fade.targetColor[2] = 128.0f;
        g_screen_blur.fade.targetColor[3] = 78.0f;
        g_screen_blur.fade.currentScalar = 1.0f;
        g_screen_blur.fade.targetScalar = 0.975f;
        ego_blur_start_fade(&g_screen_blur, 1, 0.05f, 0.05f);
        camera->eye.v.y -= 0.5f;
        g_camera_state++;

    case 64:
        camera->eye.v.y -= 0.5f;
        break;

    case 70:
        /* DEBT(CAST): an ordinary pointer store. Through the union of EgoStdMat it moves the address registers of the
         * whole function; the declared type of `parent` is not known. */
        *(EgoStdMat **)&camera->casterFrame.u120.p.parent = &g_root_mat;
        camera->casterFrame.n0 = &g_caster_bone_pos;
        camera->target.v.x = 30.0f;
        camera->target.v.y = -20.0f;
        camera->target.v.z = -80.0f;
        camera->eye.v.y = 0.0f;
        camera->phaseTime = 0.0f;
        g_camera_state = 71;
        break;

    case 71:
        if (camera->phaseTime >= 2.0f) {
            chr_set_hide(anima, 0);
            MsEffectSetMotion(g_target_ids, 0xB8);
            anima_summon_viewport_start(camera->viewport, &g_target_mat);
            g_camera_state++;
        }
        break;

    case 72:
        break;

    case 80:
        g_screen_blur.fade.targetColor[0] = g_screen_blur.fade.targetColor[1] = g_screen_blur.fade.targetColor[2] = 128.0f;
        g_screen_blur.fade.targetColor[3] = 0.0f;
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
        camera->eye.v.x = 0.0f;
        camera->eye.v.y = -70.0f;
        camera->eye.v.z = 0.0f;
        camera->target.v.x = 50.0f;
        camera->target.v.y = -150.0f;
        camera->target.v.z = -100.0f;
        g_camera_mat.eyeFrame = &g_scene_origin_pos_mat;
        g_camera_mat.targetFrame = &g_scene_origin_mat;
        g_camera_mat.damp = 0.1f;
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
        ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.01f, 1.0f);
        g_camera_state++;
        break;

    case 111:
        g_screen_blur.fade.currentColor[3] = 32.0f;
        g_screen_blur.fade.targetColor[0] = g_screen_blur.fade.targetColor[1] = g_screen_blur.fade.targetColor[2] = 128.0f;
        g_screen_blur.fade.targetColor[3] = 60.0f;
        g_screen_blur.fade.currentScalar = 0.85f;
        g_screen_blur.fade.targetScalar = 0.97f;
        ego_blur_start_fade(&g_screen_blur, 1, 0.1f, 0.1f);
        camera->frames = 0;
        g_camera_state++;

    case 112:
        if (camera->frames >= 0x4B) {
            g_screen_blur.fade.targetScalar = 0.9f;
            g_screen_blur.fade.targetColor[3] = 0.0f;
            ego_blur_start_fade(&g_screen_blur, 1, (1.0f / 15.0f), (1.0f / 15.0f));
            camera->frames = 0;
            g_camera_state++;
        }
        break;

    case 113:
        break;

    case 10000:
        blur_detach(&g_screen_blur);
        blur_free(&g_screen_blur);
        simple_blur_free(&camera->blur);
        ego_task_unlink(call->task);
        break;
    }
}
