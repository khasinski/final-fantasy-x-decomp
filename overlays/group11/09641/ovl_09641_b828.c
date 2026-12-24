/* Group 11 effect 09641 (Aerospark under water): the camera, the anchors of the caster and the light. */
#include "../../ego_scene_calls.h"
#include "ovl_resident.h"

typedef struct CameraWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
} CameraWork;

extern int g_caster_id;          /* target */
extern u8 g_target_ids;           /* caster */
extern EgoVec g_ego_unit_scale;       /* scale 1 */
extern EgoStdMat g_root_mat;    /* world */
extern u8 g_ego_visit_mark;           /* mark of the current pass */
extern EgoNode g_precam_scene_root;
extern EgoNode g_precam_effect_root;
extern EgoVec g_target_org_pos;
extern EgoVec g_target_org_scale;
extern EgoIVec g_target_org_rot;
extern EgoStdMat g_target_org_mat;
extern BlurNode g_scene_blur;
extern EgoCam g_ego_cam;
extern ModelLight g_bg_light;
extern EgoChr g_target_ego_chr;
extern SceneTranslation g_offset_positions[];
extern EgoVec g_scene_vecs_tail[];
extern EgoIVec g_scene_rots[];
extern EgoStdMat g_scene_mats[];

extern void MsGetMapCenter(void *);
extern void Ch_MotionSetHokan(Chr *, int);

void aerospark_uw_camera_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];        /* not used */
    EgoFloat4 position;
    EgoFloat4 rate;
    EgoFloat4 vector;           /* not used */
    s32 count;
    CameraWork *work = call->context;
    EgoIVec *casterAngles = &g_scene_rots[0];
    EgoCam *cam = &g_ego_cam;
    SceneTranslation *focus = &g_offset_positions[3];
    EgoChr *caster = &g_target_ego_chr;
    EgoVec *eye = &g_scene_vecs_tail[9];
    EgoIVec *eyeAngles = &g_scene_rots[4];
    EgoStdMat *eyeMat = &g_scene_mats[7];
    EgoStdMat *casterMat = &g_scene_mats[3];
    BlurNode *blur = &g_scene_blur;

    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        break;
    case 900: {
        EgoVec *casterPosition = &g_scene_vecs_tail[0];

        ego_chr_init(caster, &g_precam_scene_root, g_target_ids, 0);

        MsGetMapCenter(&position);
        switch (MsGetBattleScene()) {
        case 0x02350000:
        case 0x02360000:
            position.x -= 40.0f;
            position.z += 60.0f;
            break;
        case 0x02370000:
            position.z -= 135.0f;
            break;
        case 0x018B0046:
        case 0x02380000:
            position.x -= 40.0f;
            break;
        }
        ego_chr_set_pos(caster, &position);
        ego_chr_set_rot(caster, 0.0f);
        ego_chr_visit(caster, g_ego_visit_mark);

        ego_vec_init(casterPosition, &g_precam_scene_root);
        ego_chr_get_ground_pos(caster, &casterPosition->v);
        casterPosition->v.w = 1.0f;
        ego_ivec_init(casterAngles, &g_precam_scene_root);
        ego_chr_get_yaw16(caster, &casterAngles->v);
        if (MsGetBattleScene() == 0x02370000) {
            casterAngles->v.y -= 0x4000;
        }
        ego_std_mat_init(casterMat, &g_precam_scene_root, &g_root_mat, casterPosition, casterAngles, &g_ego_unit_scale);
        ego_std_mat_visit(casterMat, g_ego_visit_mark);

        ego_vec_init(&g_target_org_pos, &g_precam_scene_root);
        g_target_org_pos.v.x = 0.0f;
        g_target_org_pos.v.y = 0.0f;
        g_target_org_pos.v.z = 0.0f;
        g_target_org_pos.v.w = 1.0f;
        ego_vec_init(&g_target_org_scale, &g_precam_scene_root);
        ego_chr_get_scale(caster, &g_target_org_scale.v);
        ego_ivec_init(&g_target_org_rot, &g_precam_scene_root);
        g_target_org_rot.v.x = 0;
        g_target_org_rot.v.y = 0;
        g_target_org_rot.v.z = 0;
        ego_std_mat_init(&g_target_org_mat, &g_precam_scene_root, casterMat, &g_target_org_pos, &g_target_org_rot, &g_target_org_scale);
        ego_chr_set_org_mtx(caster, &g_target_org_mat);
        ego_chr_cloth_reset(caster);
        g_target_org_pos.v.x = 0.0f;
        g_target_org_pos.v.y = 0.0f;
        g_target_org_pos.v.z = 30.0f;
        MsEffectSetMotion(g_target_ids, 0xDF);
        Ch_MotionSetHokan(caster->chr, 0);

        ego_cam_init(&g_ego_cam, &g_precam_scene_root, 700.0f);
        position.x = -2.0f;
        position.y = -20.0f;
        position.z = -70.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        ego_cam_start_eye_ramp(cam, &position, 0.01f);

        ego_vec_init(eye, &g_precam_scene_root);
        eye->v.x = -7.0f;
        eye->v.y = -10.0f;
        eye->v.z = -70.0f;
        ego_ivec_init(eyeAngles, &g_precam_scene_root);
        eyeAngles->v.x = 0;
        eyeAngles->v.y = 0;
        eyeAngles->v.z = 0;
        ego_std_mat_init(eyeMat, &g_precam_scene_root, casterMat, eye, eyeAngles, &g_ego_unit_scale);
        eyeMat->order = 2;
        ego_rt_pos2_init(focus, &g_precam_scene_root, eyeMat);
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

        if (MsGetBattleScene() != 0x02370000) {
            u8 *id = MsGetBattleList(16, &count);
            s32 i;
            for (i = 0; i < count; i++, id++) {
                if (*id != g_target_ids && *id != g_caster_id && *id != 0xFF) {
                    MsSetChrVisible(*id, 0);
                }
            }
        }

        ego_bg_val_init(&g_bg_light, &g_precam_effect_root);
        g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
        ego_bg_val_start_fade(&g_bg_light, 0, 1.0f);

        work->stateFrames = 0;
        work->state++;
    }
        /* fallthrough */
    case 901:
        work->stateFrames = 0;
        work->state++;
        /* fallthrough */
    case 902:
        focus->translation[2] -= 1.2f;
        if (work->stateFrames >= 70) {
            position.x = -12.0f;
            position.y = -25.0f;
            position.z = -70.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
            ego_cam_start_eye_ramp(cam, &position, 0.01f);
            eye->v.w = 1.0f;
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
            ego_cam_set_roll(cam, -2048);
            work->speed = 0.0f;
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 903:
        focus->translation[2] += work->speed;
        work->speed += 0.1f;
        if (work->stateFrames >= 20) {
            position.x = -7.0f;
            position.y = -40.0f;
            position.z = -70.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
            ego_cam_start_eye_ramp(cam, &position, 1.0f);
            work->state++;
        }
        break;
    case 904:
        if (work->stateFrames >= 65) {
            position.x = -7.0f;
            position.y = -20.0f;
            position.z = -70.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
            ego_cam_start_eye_ramp(cam, &position, 0.4f);
            blur->fade.targetColor[3] = 0.0f;
            ego_blur_start_fade(blur, 0, 0.05f, 1.0f);
            work->state++;
        }
        break;
    case 905:
        break;
    case 10000:
        ego_node_detach(&cam->node);
        ego_cam_free(cam);
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->totalFrames++;
}
