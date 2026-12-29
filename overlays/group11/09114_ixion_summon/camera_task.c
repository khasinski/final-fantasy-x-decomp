/* Group 11 effect 09114 (summon of Ixion): the camera, the anchors of the caster, blur and flash. */
#include "ego_scene_calls.h"
#include "shared/ego/camera/screen_blur.h"
#include "shared/battle/resident_api.h"
#include "ixion_summon_scene_globals.h"

typedef struct IxionCamera {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
    s32 angularStep;            /* 0x3C */
} IxionCamera;

extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern EgoVec g_target_org_pos;
extern EgoVec g_target_org_scale;
extern EgoIVec g_target_org_rot;
extern EgoStdMat g_target_org_mat;
extern EgdBlur g_opening_blur;
extern BlurNode g_camera_blur;
extern EgoCam g_ego_cam;
extern ColorTransition g_camera_flash;
extern EgoChr g_target_ego_chr;
extern SceneTranslation g_offset_positions[];
extern EgoVec g_camera_vecs[];
extern EgoIVec g_scene_rots[];
extern EgoStdMat g_scene_mats[];

extern void Ch_MotionSetHokan(sptr, int);
extern void MsGetMapCenter(void *);
extern int MsSetChrVisible(s32, s32);
extern u8 *MsGetBattleList(s32, s32 *);

extern void EgoCam_visit(void *);
extern void EgoChr_set_pos_thunk(void *);
extern void EgoChr_set_rot_thunk(void *);
extern void EgoChr_visit_thunk(void *);

static __inline__ void ego_chr_cloth_reset_t(EgoChr *chr)
{
    struct { EgoChr *chr; } m;
    m.chr = chr;
    EgoChr_cloth_reset_thunk(&m);
}

static __inline__ void ego_chr_set_pos_t(EgoChr *chr, EgoFloat4 *position)
{
    struct { EgoChr *chr; EgoFloat4 *position; } m;
    m.chr = chr;
    m.position = position;
    EgoChr_set_pos_thunk(&m);
}

static __inline__ void ego_chr_set_rot_t(EgoChr *chr, float yaw)
{
    struct { EgoChr *chr; float yaw; } m;
    m.chr = chr;
    m.yaw = yaw;
    EgoChr_set_rot_thunk(&m);
}

static __inline__ void ego_chr_visit_t(EgoChr *chr, u8 mark)
{
    struct { EgoChr *chr; u8 done, mark; } m;
    m.chr = chr;
    m.mark = mark;
    EgoChr_visit_thunk(&m);
}

static __inline__ void ego_cam_visit(EgoCam *cam, u8 mark)
{
    struct { EgoNode *cur; u8 done, mark; } m;
    m.cur = &cam->node;
    m.mark = mark;
    EgoCam_visit(&m);
}

void ixion_summon_camera_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];        /* DEBT(PADDING): nothing uses it, but the frame has its 64 bytes */
    EgoFloat4 position;
    EgoFloat4 rate;
    EgoInt4 turn;
    EgoCam *cam = &g_ego_cam;
    EgoIVec *eyeAngles = &g_scene_rots[4];
    SceneTranslation *focus = &g_offset_positions[3];
    EgoStdMat *eyeMat = &g_scene_mats[7];
    EgdBlur *picture = &g_opening_blur;
    ColorTransition *flash = &g_camera_flash;
    EgoVec *eye = &g_camera_vecs[9];
    SceneTranslation *blurPoint = focus - 2;
    EgoStdMat *casterMat = &g_scene_mats[3];
    BlurNode *blur = &g_camera_blur;
    IxionCamera *work = call->context;

    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        break;
    case 150: {
        s32 count;
        s32 i;
        u8 *id;
        {
            EgoChr *caster = &g_target_ego_chr;
            EgoVec *casterPosition = eye - 9;
            EgoIVec *casterAngles = eyeAngles - 4;

            ego_chr_init(caster, &g_precam_scene_root, g_target_ids, 0);

        MsGetMapCenter(&position);
        switch (MsGetBattleScene()) {
        case 0x02350000:
            position.x -= 40.0f;
            position.z += 60.0f;
            break;
        case 0x02360000:
            position.x -= 40.0f;
            position.z += 60.0f;
            break;
        case 0x02370000:
            position.z -= 135.0f;
            break;
        case 0x02380000:
            position.x -= 40.0f;
            break;
#ifndef FFX_EFFECT_EARLY
        case 0x018B0046:
            position.x -= 40.0f;
            break;
#endif
        }
        ego_chr_set_pos_t(caster, &position);
        ego_chr_set_rot_t(caster, 0.0f);
        ego_chr_visit_t(caster, g_tick_0964);

        ego_vec_init(casterPosition, &g_precam_scene_root);
        ego_chr_get_ground_pos(caster, &casterPosition->v);
        casterPosition->v.w = 1.0f;
        ego_ivec_init(casterAngles, &g_precam_scene_root);
        ego_chr_get_yaw16(caster, &casterAngles->v);
        if (MsGetBattleScene() == 0x02370000) {
            casterAngles->v.y -= 0x4000;
        }
        ego_std_mat_init(casterMat, &g_precam_scene_root, &g_root_mat, casterPosition, casterAngles, &g_ego_unit_scale);
        ego_std_mat_visit(casterMat, g_tick_0964);

        ego_vec_init_origin(&g_target_org_pos, &g_precam_scene_root);
        ego_vec_init(&g_target_org_scale, &g_precam_scene_root);
        ego_chr_get_scale(caster, &g_target_org_scale.v);
        ego_ivec_init_zero(&g_target_org_rot, &g_precam_scene_root);
        ego_std_mat_init(&g_target_org_mat, &g_precam_scene_root, casterMat, &g_target_org_pos, &g_target_org_rot, &g_target_org_scale);
        ego_std_mat_visit(&g_target_org_mat, g_tick_0964);
        ego_chr_set_org_mtx(caster, &g_target_org_mat);
        ego_chr_cloth_reset_t(caster);
        MsEffectSetMotion(g_target_ids, 0xD8);
            Ch_MotionSetHokan(caster->chr, 0);
        }

        {
            EgoFloat4 vector;
            SceneTranslation *eyePoint = &g_offset_positions[2];

            ego_rt_pos2_init(eyePoint, &g_precam_scene_root, &g_scene_mats[3]);
            eyePoint->translation[1] = -14.0f;
            ego_cam_init(&g_ego_cam, &g_precam_scene_root, 700.0f);
            ego_cam_set_target_damp(&g_ego_cam, 0.0f);
            ego_cam_set_eye_src(&g_ego_cam, &eyePoint->node);
            vector.x = 0.0f;
            vector.y = -16.0f;
            vector.z = -4.0f;
            vector.w = 1.0f;
            sceVu0ApplyMatrix(&vector, g_scene_mats[3].worldMatrix, &vector);
            ego_cam_set_target(&g_ego_cam, &vector);
            vector.x = 10.0f;
            vector.y = 0.0f;
            vector.z = 0.0f;
            ego_cam_set_screen_offset(&g_ego_cam, &vector);
        }

        if (MsGetBattleScene() != 0x02370000) {
            id = MsGetBattleList(16, &count);
            for (i = 0; i < count; i++, id++) {
                if (*id != g_target_ids && *id != g_caster_id && *id != 0xFF) {
                    MsSetChrVisible(*id, 0);
                }
            }
        }
        work->stateFrames = 0;
        work->state++;
    }
        /* fallthrough */
    case 151:
        position.x = 0.0f;
        position.y = -1.0f;
        position.z = -50.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        ego_cam_set_target_goal(cam, &position);
        ego_cam_set_target_damp(cam, 0.985f);
        ego_screen_blur_init(picture, &g_effect_root);
        picture->bufferOffset = 0;
        picture->zoom = 1.0f;
        picture->alpha = 0;
        ego_cam_visit(&g_ego_cam, g_tick_0964);
        work->stateFrames = 0;
        work->state++;
        break;

    case 152:
        g_opening_blur.alpha = (float)(70 - work->stateFrames) / 70.0f * 110.0f;
        if (g_opening_blur.alpha == 0) {
            work->state++;
        }
        break;

    case 153:
        break;

    case 160:
        work->state++;
        work->stateFrames = 0;
        break;

    case 161:
        if (work->stateFrames >= 25) {
            ego_flash_init(flash, &g_effect_root);
            flash->current.r = flash->current.g = flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 255.0f;
            flash->target.a = 0.0f;
            ego_flash_start_fade_and_detach(flash, 1.0f / 30.0f, 1);
            position.x = -45.0f;
            position.y = -30.0f;
            position.z = -43.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
            ego_cam_set_target_goal(cam, &position);
            ego_cam_set_target_damp(cam, 0.0f);
            work->state = 200;
        }
        break;

    case 162:
        break;

    /* A turn or an offset has three parts. In the states 200, 411 and 900 only x and y of some of them are set, z
     * keeps an earlier value of the stack. */
    case 200:
        ego_ivec_init(eyeAngles, &g_precam_scene_root);
        eyeAngles->v.x = 0;
        eyeAngles->v.y = 0x6000;
        eyeAngles->v.z = 0;
        ego_vec_init_origin(eye, &g_precam_scene_root);
        ego_std_mat_init(eyeMat, &g_precam_scene_root, casterMat, eye, eyeAngles, &g_ego_unit_scale);
        eyeMat->order = 2;
        ego_rt_pos2_init(focus, &g_precam_scene_root, eyeMat);
        focus->translation[0] = 0.0f;
        focus->translation[1] = -10.0f;
        focus->translation[2] = 120.0f;
        focus->translation[3] = 1.0f;
        ego_cam_set_target_src(cam, &focus->node);
        turn.x = 0;
        position.x = 0.0f;
        turn.y = 0;
        position.y = 0.0f;
        turn.z = 0xE000;
        position.z = 0.98f;
        ego_cam_start_orbit(cam, &turn, &position, CAM_ORBIT_START);
        position.x = 160.0f;
        position.y = 0.0f;
        rate.x = 0.98f;
        rate.y = 0.0f;
        ego_cam_start_screen_offset(cam, &position, &rate, 0);
        work->speed = 3.0f;
        work->state++;
        break;

    case 201:
        focus->translation[2] -= work->speed;
        work->speed *= 0.975f;
        if (focus->translation[2] <= 23.0f) {
            focus->translation[2] = 23.0f;
            work->state = 202;
        }
        break;

    case 202:
        break;

    case 180:
        work->state = 181;
        break;

    case 181:
        break;

    case 410:
        ego_blur_init(blur, &g_effect_root, &g_root_pos, &g_root_mat);
        blur->fade.currentColor[0] = blur->fade.currentColor[1] = blur->fade.currentColor[2] = 128.0f;
        blur->fade.currentColor[3] = 0.0f;
        blur->fade.targetColor[0] = blur->fade.targetColor[1] = blur->fade.targetColor[2] = 128.0f;
        blur->fade.targetColor[3] = 90.0f;
        blur->fade.currentScalar = 1.0f;
        blur->fade.targetScalar = 1.0f;
        ego_blur_start_fade(blur, 0, 0.1f, 1.0f);
        work->stateFrames = 0;
        work->state++;
        break;

    case 411:
        if (work->stateFrames >= 10) {
            position.x = -200.0f;
            position.y = -20.0f;
            rate.x = 0.98f;
            rate.y = 0.98f;
            ego_cam_start_screen_offset(cam, &position, &rate, 0);
            turn.x = 0;
            position.x = 0.0f;
            turn.y = 0;
            position.y = 0.0f;
            turn.z = 0x2000;
            position.z = 0.025f;
            ego_cam_start_orbit(cam, &turn, &position, CAM_ORBIT_CHANGE);
            ego_cam_set_target_damp(cam, 0.0f);
            work->state++;
        }
        break;

    case 412:
        if (work->stateFrames >= 25) {
            work->angularStep = 0x10;
            work->speed = 0.0f;
            work->state++;
        }
        /* fallthrough */
    case 413:
        work->speed += 0.05f;
        if (focus->translation[2] < 30.0f) {
            focus->translation[2] += work->speed;
        }
        work->angularStep += 8;
        eyeAngles->v.y += work->angularStep;
        break;

    case 400:
        work->state++;
        work->stateFrames = 0;
        /* fallthrough */
    case 401:
        if (work->stateFrames >= 4) {
            blur->fade.targetColor[3] = 0.0f;
            ego_blur_start_fade(blur, 0, 0.05f, 1.0f);
            work->state++;
        }
        /* fallthrough */
    case 402:
        work->speed += 0.05f;
        if (focus->translation[2] < 30.0f) {
            focus->translation[2] += work->speed;
        }
        work->angularStep += 8;
        if (eyeAngles->v.x >= -0x7FF) {
            eyeAngles->v.x -= work->angularStep;
        }
        if (eyeAngles->v.y < 0x5800) {
            eyeAngles->v.y += work->angularStep;
        }
        break;

    case 700:
        g_opening_blur.zoom = 1.0f;
        g_opening_blur.alpha = 0;
        ego_cam_set_flag(cam, 0, 1);
        ego_cam_set_flag(cam, 1, 0);
        cam->flags &= ~8;
        position.x = 30.0f;
        position.y = -9.0f;
        position.z = -25.0f;
        position.w = 0.0f;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        sceVu0AddVector(&position, &g_offset_positions[0].node.v, &position);
        ego_cam_set_target_goal(cam, &position);
        ego_cam_set_target_damp(cam, 0.0f);
        ego_cam_set_target_src(cam, 0);
        ego_cam_set_eye_src(cam, 0);
        position.x = 0.0f;
        position.y = 2.5f;
        position.z = 0.0f;
        position.w = 0.0f;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        sceVu0AddVector(&position, &blurPoint->node.v, &position);
        ego_cam_set_eye(cam, &position);
        position.x = 60.0f;
        position.y = -10.0f;
        position.z = 0.0f;
        ego_cam_set_screen_offset(cam, &position);
        work->state++;
        break;

    case 701:
        break;

    case 702:
        position.x = 10.0f;
        position.y = 0.0f;
        position.z = -70.0f;
        position.w = 0.0f;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        sceVu0AddVector(&position, &g_offset_positions[0].node.v, &position);
        ego_cam_set_target_goal(cam, &position);
        ego_cam_set_target_damp(cam, 0.95f);
        ego_cam_start_depth_ramp(cam, 400.0f, 0.95f, 0);
        work->state++;
        break;

    case 703:
        break;

    case 704:
        work->state++;
        break;

    case 705:
        break;

    case 170:
        position.x = 0.0f;
        position.y = -14.0f;
        position.z = 0.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        ego_cam_start_eye_ramp(cam, &position, 0.01f);
        eye->v.x = 0.0f;
        eye->v.y = -14.0f;
        eye->v.z = 0.0f;
        eyeMat->order = 3;
        eyeAngles->v.x = 0x1400;
        eyeAngles->v.y = 0x1000;
        eyeAngles->v.z = 0;
        focus->translation[0] = 0.0f;
        focus->translation[1] = 0.0f;
        focus->translation[2] = 50.0f;
        focus->translation[3] = 1.0f;
        ego_cam_set_target_damp(cam, 0.0f);
        ego_cam_set_target_src(cam, &focus->node);
        position.x = -2000.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        ego_cam_set_screen_offset(cam, &position);
        work->speed = -100.0f;
        work->state++;
        /* fallthrough */
    case 171:
        work->state++;
        /* fallthrough */
    case 172:
        eyeAngles->v.y += 0x60;
        position.x = work->speed;
        position.y = 0.0f;
        position.z = 0.0f;
        ego_cam_set_screen_offset(cam, &position);
        work->speed += 3.0f;
        work->speed -= 1.0f;
        focus->translation[2] -= 0.45f;
        break;

    case 1000:
        ego_cam_set_flag(cam, 0, 1);
        ego_cam_set_flag(cam, 1, 0);
        cam->flags &= ~8;
        ego_cam_set_eye_src(cam, 0);
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, g_offset_positions[0].translation);
        ego_cam_set_eye_damp(cam, 0.0f);
        ego_cam_set_eye(cam, &position);
        sceVu0CopyVector(&eye->v, g_offset_positions[0].translation);
        eyeAngles->v.x = 0;
        eyeAngles->v.y = 0;
        eyeAngles->v.z = 0;
        focus->translation[0] = 15.0f;
        focus->translation[1] = -7.5f;
        focus->translation[2] = -22.5f;
        focus->translation[3] = 1.0f;
        ego_cam_set_target_damp(cam, 0.0f);
        ego_cam_set_target_src(cam, &focus->node);
        position.x = 160.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        ego_cam_set_screen_offset(cam, &position);
        work->stateFrames = 0;
        work->speed = 0.05f;
        work->state++;
        break;

    case 1001:
        work->state++;
        /* fallthrough */
    case 1002:
        if (work->stateFrames >= 10) {
            blur->fade.currentColor[3] = 0.0f;
            blur->fade.targetColor[3] = 80.0f;
            ego_blur_start_fade(blur, 0, 0.05f, 1.0f);
            work->state++;
        }
        /* fallthrough */
    case 1003:
        work->speed += 1.0f;
        focus->translation[0] += 2.0f;
        focus->translation[1] += 1.5f;
        focus->translation[2] -= 2.5f;
        if (work->stateFrames >= 30) {
            work->state++;
        }
        /* fallthrough */
    case 1004: {
        SceneTranslation *start = &g_offset_positions[0];

        sceVu0CopyVector(&position, start->translation);
        position.z += 2.0f;
        position.y -= work->speed;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        ego_cam_set_eye(cam, &position);
        break;
    }

    case 800:
        work->state = 801;
        break;

    case 801:
        break;

    case 900:
        blur->fade.targetColor[3] = 0.0f;
        ego_blur_start_fade(blur, 0, 1.0f, 1.0f);
        position.x = -2.0f;
        position.y = -20.0f;
        position.z = -70.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
        ego_cam_start_eye_ramp(cam, &position, 0.01f);
        eye->v.x = -7.0f;
        eye->v.y = -10.0f;
        eye->v.z = -70.0f;
        eyeAngles->v.x = 0;
        eyeAngles->v.y = 0;
        eyeAngles->v.z = 0;
        focus->translation[0] = 0.0f;
        focus->translation[1] = 0.0f;
        focus->translation[2] = 130.0f;
        focus->translation[3] = 1.0f;
        ego_cam_set_target_damp(cam, 0.0f);
        ego_cam_set_target_src(cam, &focus->node);
        position.x = 0.0f;
        position.y = 0.0f;
        rate.x = 0.0f;
        rate.y = 0.0f;
        ego_cam_start_screen_offset(cam, &position, &rate, 0);
        ego_cam_start_depth_ramp(cam, 400.0f, 0.0f, 0);
        work->stateFrames = 0;
        work->state++;
        break;

    case 901:
        focus->translation[2] -= 1.2f;
        if (work->stateFrames >= 70) {
            position.x = -12.0f;
            position.y = -25.0f;
            position.z = -70.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
            ego_cam_start_eye_ramp(cam, &position, 0.01f);
            eye->v.x = 0.0f;
            eye->v.y = -5.0f;
            eye->v.z = -70.0f;
            eyeAngles->v.x = 0;
            eyeAngles->v.y = 0x4400;
            eyeAngles->v.z = 0;
            focus->translation[0] = 0.0f;
            focus->translation[1] = 0.0f;
            focus->translation[2] = 35.0f;
            focus->translation[3] = 1.0f;
            ego_cam_start_depth_ramp(cam, 800.0f, 0.0f, 0);
            ego_cam_set_roll(cam, -0x800);
            blur->fade.currentColor[3] = 0.0f;
            blur->fade.targetColor[3] = 80.0f;
            blur->fade.currentScalar = 1.0f;
            blur->fade.targetScalar = 0.95f;
            blur->position = &blurPoint->node;
            ego_blur_start_fade(blur, 0, 1.0f / 45.0f, 1.0f);
            work->speed = 0.0f;
            work->stateFrames = 0;
            work->state++;
        }
        break;

    case 902:
        focus->translation[2] += work->speed;
        work->speed += 0.1f;
        if (work->stateFrames >= 20) {
            position.x = -7.0f;
            position.y = -40.0f;
            position.z = -70.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
            ego_cam_start_eye_ramp(cam, &position, 1.0f);
            work->state++;
        }
        break;

    case 903:
        if (work->stateFrames >= 65) {
            position.x = -7.0f;
            position.y = -20.0f;
            position.z = -70.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->worldMatrix, &position);
            ego_cam_start_eye_ramp(cam, &position, 0.4f);
            blur->fade.targetColor[3] = 0.0f;
            ego_blur_start_fade(blur, 0, 0.05f, 1.0f);
            work->state++;
        }
        break;

    case 904:
        break;

    case 10000:
        ego_blur_detach(blur);
        ego_screen_blur_detach(&g_opening_blur);
        ego_cam_detach(cam);
        ego_cam_free(cam);
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->totalFrames++;
}
