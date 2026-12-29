struct Oef2Hdr;
#include "shared/ego/camera/camera.h"
#include "shared/ego/objects.h"
#include "shared/battle/resident_api.h"

#include "shared/ego/camera/camera_scene.h"

typedef struct {
    float matrix[4][4];
    u8 pad40[0x70];
    EgoStdMat second;
} SceneTransformSpan;

extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern ParticleTracker g_camera_arc_tracker;
extern EgoCam g_ego_cam;
extern BlurNode g_camera_blur;
extern EgoChr g_caster_ego_chr;
extern SceneTranslation g_camera_offset_positions[2];
extern struct {
    EgoVec scale;
    u8 pad30[0xC0];
    EgoVec position;
} g_caster_camera_vecs;
extern EgoIVec g_scene_rots[2];
extern SceneTransformSpan g_caster_mtx_and_camera_mat;
extern EgoStdMat g_caster_camera_mats[2];
extern float g_neg_zero;

extern void ixion_thors_hammer_caster_start(IxionActor *, EgoChr *);
extern void ixion_thors_hammer_hits_start(IxionHits *, TargetGroup *);
extern void EgoTgts_init(TargetGroupInit *);
extern void EgoChr_play_motion_thunk(void *);

static __inline__ void call_chr_play_motion(EgoChr *chr, s32 motion)
{
    IxionMotion m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_target_group_init(TargetGroup *group, EgoNode *parent, s32 sourceId, s32 context, u8 flags)
{
    TargetGroupInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static inline void hide_bystander(TargetGroup *group, u8 *list)
{
    s32 id = *list;
    if (id != g_caster_id) {
        s32 j;
        for (j = 0; j < group->count; j++) {
            if (id == group->targets[j].character.id) {
                return;
            }
        }
        switch (MsGetChrModelID(id)) {
        case 0x106A:
        case 0x10F8:
        case 0x10FA:
            break;
        default:
            MsSetChrVisible(*list, 0);
            break;
        }
    }
}

void ixion_thors_hammer_camera_task(EgoTaskCall *call)
{
    float inverse[16];
    EgoFloat4 screenOffset;
    u8 pad50[0x20];
    SceneTranslation *target = g_camera_offset_positions;
    EgoVec *position = &g_caster_camera_vecs.position;
    TargetGroup *group = &g_target_group;
    EgoStdMat *casterMat = g_caster_camera_mats;
    EgoIVec *casterRot = &g_scene_rots[0];
    EgoChr *caster = &g_caster_ego_chr;
    EgoCam *camera = &g_ego_cam;
    IxionCamera *work = call->context;
    BlurNode *blur = &g_camera_blur;
    EgoVec *groupPos = &g_target_center.position;
    ParticleTracker *tracker = &g_camera_arc_tracker;
    SceneTranslation *eye = target + 1;
    EgoVec *casterPos = &g_caster_camera_vecs.scale;
    EgoStdMat *transform = &g_caster_mtx_and_camera_mat.second;
    EgoIVec *rotation = casterRot + 1;

    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        break;

    case 100: {
        s32 count;
        u8 *list;
        s32 i;

        ego_chr_init(caster, &g_precam_scene_root, g_caster_id, 0);
        ixion_thors_hammer_caster_start(&g_caster_task, caster);

        ego_vec_init(casterPos, &g_precam_scene_root);
        ego_chr_get_ground_pos(caster, &casterPos->v);
        casterPos->v.w = 1.0f;

        ego_ivec_init(casterRot, &g_precam_scene_root);
        ego_chr_get_yaw16(caster, &casterRot->v);

        ego_std_mat_init(casterMat, &g_precam_scene_root, &g_root_mat.transform, casterPos, casterRot, &g_ego_unit_scale);
        call_chr_play_motion(caster, 0xB8);

        call_target_group_init(group, &g_scene_root, g_caster_id, 0, 0);
        ixion_thors_hammer_hits_start(&g_hits_task, group);

        list = MsGetBattleList(0x10, &count);
        for (i = 0; i < count; list++, i++) {
            hide_bystander(group, list);
        }
        work->state++;
        /* fallthrough */
    }
    case 101:
        ego_vec_init(position, &g_precam_scene_root);
        position->v.x = -10.0f;
        position->v.y = -18.0f;
        position->v.z = g_neg_zero;
        position->v.w = 1.0f;

        ego_ivec_init(rotation, &g_precam_scene_root);
        rotation->v.x = 0;
        rotation->v.y = -0x2000;
        rotation->v.z = 0;

        ego_std_mat_init(transform, &g_precam_scene_root, casterMat, position, rotation, &g_ego_unit_scale);

        ego_rt_pos2_init(eye, &g_precam_scene_root, casterMat);
        eye->translation[0] = position->v.x;
        eye->translation[1] = position->v.y;
        eye->translation[2] = position->v.z;

        ego_rt_pos2_init(target, &g_precam_scene_root, transform);
        target->translation[2] = -40.0f;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;

        ego_cam_init(camera, &g_precam_scene_root, 600.0f);
        ego_cam_set_target_damp(camera, 0.0f);
        ego_cam_set_eye_src(camera, &eye->node);
        ego_cam_set_target_src(camera, &target->node);
        work->timer = 0;
        work->state++;
        /* fallthrough */
    case 102:
        if (work->timer >= 16) {
            work->offset = target->translation[2];
            work->rest = 10.0f;
            work->amount = 10.0f;
            work->state++;
            work->timer = 0;
        }
        break;
    case 103:
        eye->translation[1] -= 1.0f;
        target->translation[2] = (work->offset - work->amount) + work->rest;
        work->rest *= 0.9f;
        if (work->timer >= 20) {
            work->timer = 0;
            work->state = 104;
        }
        break;
    case 104:
        if (work->timer >= 10) {
            work->timer = 0;
            work->state++;
        }
        break;
    case 105: {
        float z;
        ego_blur_init(blur, &g_effect_root, &g_root_pos, &g_root_mat.transform);
        blur->fade.currentColor[3] = 96.0f;
        blur->fade.currentColor[2] = 128.0f;
        blur->fade.currentColor[1] = 128.0f;
        blur->fade.currentColor[0] = 128.0f;
        blur->fade.targetColor[2] = 128.0f;
        blur->fade.targetColor[1] = 128.0f;
        blur->fade.targetColor[0] = 128.0f;
        blur->fade.targetColor[3] = 0.0f;
        blur->fade.currentScalar = 1.0f;
        blur->fade.targetScalar = 1.0f;
        ego_blur_start_fade(blur, 0, 1.0f / 29.0f, 1.0f / 29.0f);

        position->v.x = 0.0f;
        position->v.y = -1.0f;
        position->v.z = -10.0f;
        rotation->v.x = 0;
        rotation->v.y = -0x1000;
        rotation->v.z = 0;
        z = position->v.x;
        eye->translation[0] = z;
        eye->translation[1] = -1.0f;
        eye->translation[2] = -10.0f;
        target->translation[0] = z;
        target->translation[1] = z;
        target->translation[2] = -10.0f;
        work->offset = 60.0f;
        work->amount = 1.0f;
        screenOffset.x = z;
        screenOffset.y = work->offset;
        screenOffset.z = z;
        ego_cam_set_screen_offset(camera, &screenOffset);
        work->state++;
        break;
    }
    case 106: {
        float t;
        screenOffset.x = 0.0f;
        t = frnd();
        screenOffset.y = work->offset + (t - 0.99f) * 10.0f * work->amount;
        screenOffset.z = 0.0f;
        ego_cam_set_screen_offset(camera, &screenOffset);
        work->amount *= 0.98f;
        break;
    }

    case 150:
        work->state = 151;
        /* fallthrough */
    case 151:
        transform->order = 1;
        eye->translation[1] = -20.0f;
        eye->translation[0] = 0.0f;
        eye->translation[2] = 0.0f;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        position->v.x = 15.0f;
        position->v.y = -1.0f;
        position->v.z = 0.0f;
        target->translation[2] = -50.0f;
        work->rest = 0.0f;
        screenOffset.x = 0.0f;
        rotation->v.y = -0x800;
        screenOffset.y = work->rest;
        rotation->v.x = 0;
        rotation->v.z = 0;
        screenOffset.z = 0.0f;
        ego_cam_set_screen_offset(camera, &screenOffset);
        work->cameraAngle = 0;
        work->state++;
        /* fallthrough */
    case 152:
        rotation->v.x -= 0x14;
        rotation->v.y += 0x80;
        target->translation[2] -= 0.3f;
        work->cameraAngle -= 0x10;
        ego_cam_set_roll(camera, work->cameraAngle);
        screenOffset.x = 0.0f;
        screenOffset.y = work->rest;
        screenOffset.z = 0.0f;
        ego_cam_set_screen_offset(camera, &screenOffset);
        break;

    case 160:
        work->state = 161;
        /* fallthrough */
    case 161:
        work->state++;
        break;
    case 162:
        break;

    case 200:
        eye->translation[0] = 0.0f;
        eye->translation[1] = 0.0f;
        eye->translation[2] = 0.0f;
        rotation->v.x = 0x800;
        rotation->v.y = 0;
        rotation->v.z = 0;
        position->v.x = 0.0f;
        position->v.y = -2.0f;
        position->v.z = 0.0f;
        switch (MsGetBattleScene()) {
        case 0x016B0000:
        case 0x016B0001:
        case 0x016B0002:
        case 0x016B0003:
            target->translation[1] = 0.0f;
            target->translation[2] = 65.0f;
            target->translation[0] = 0.0f;
            break;
        default:
            target->translation[1] = 0.0f;
            target->translation[2] = 80.0f;
            target->translation[0] = 0.0f;
            break;
        }
        work->offset = 200.0f;
        work->cameraAngle = 0x3E8;
        work->amount = 40.0f;
        screenOffset.y = 100.0f;
        screenOffset.x = 0.0f;
        screenOffset.z = 0.0f;
        ego_cam_set_screen_offset(camera, &screenOffset);
        ego_cam_set_roll(camera, work->cameraAngle);
        ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        work->timer = 0;
        work->state++;
        break;
    case 201:
        rotation->v.x -= 1;
        rotation->v.y += 0x48;
        break;
    case 202:
        break;

    case 180:
        work->state = 181;
        /* fallthrough */
    case 181:
        work->offset += 1.5f;
        work->amount -= 1.0f;
        work->cameraAngle -= 0x10;
        screenOffset.x = work->offset;
        screenOffset.y = work->amount;
        screenOffset.z = 0.0f;
        eye->translation[1] -= 0.7f;
        eye->translation[2] -= 0.7f;
        rotation->v.x -= 1;
        rotation->v.y += 0x48;
        break;

    case 410:
        transform->order = 0;
        eye->source = &g_root_mat.components;
        sceVu0CopyVector(eye->translation, tracker->position);
        position->v.x = 0.0f;
        position->v.y = -14.0f;
        position->v.z = 0.0f;
        rotation->v.x = -0x3000;
        rotation->v.y = 0x1000;
        rotation->v.z = 0;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -40.0f;
        screenOffset.x = 0.0f;
        screenOffset.y = 0.0f;
        screenOffset.z = 0.0f;
        ego_cam_set_screen_offset(camera, &screenOffset);
        ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        ego_cam_set_roll(camera, 0);
        work->state++;
        break;
    case 411:
        work->timer = 0;
        work->state = 412;
        /* fallthrough */
    case 412:
        target->translation[2] -= 1.0f;
        if (work->timer >= 40) {
            work->state++;
        }
        break;
    case 413:
        break;

    case 400:
        position->v.x = 0.0f;
        position->v.y = -14.0f;
        position->v.z = 0.0f;
        rotation->v.x = -0x3000;
        rotation->v.y = 0x1000;
        rotation->v.z = 0;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -80.0f;
        screenOffset.x = 0.0f;
        screenOffset.y = 0.0f;
        screenOffset.z = 0.0f;
        ego_cam_set_screen_offset(camera, &screenOffset);
        ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        ego_cam_set_roll(camera, 0);
        ego_cam_set_eye_src(camera, (EgoVec *)tracker);
        work->state++;
        break;
    case 401:
        ego_cam_set_eye_damp(camera, 0.9f);
        work->state++;
        /* fallthrough */
    case 402:
        tracker->sampleTime += 7.0f;
        if (tracker->flags & 1) {
            eye->source = &g_root_mat.components;
            sceVu0CopyVector(eye->translation, tracker->position);
            ego_cam_set_eye_src(camera, &eye->node);
            work->state++;
        }
        break;
    case 403:
        break;

    case 700:
        ego_cam_set_eye_damp(camera, 0.0f);
        sceVu0CopyVector(eye->translation, &groupPos->v);
        ego_chr_get_ground_pos(caster, &screenOffset);
        eye->translation[1] = screenOffset.y - 20.0f;
        sceVu0InversMatrix(inverse, g_caster_mtx_and_camera_mat.matrix);
        sceVu0ApplyMatrix(&position->v, inverse, eye->translation);
        rotation->v.x = 0x2000;
        rotation->v.y = -0x1000;
        rotation->v.z = 0;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = 150.0f;
        work->state++;
        break;
    case 701:
        break;

    case 10000:
        ego_blur_detach(blur);
        ego_blur_free(blur);
        ego_cam_detach(camera);
        ego_cam_free(camera);
        ego_task_unlink(call->task);
        break;
    }

    work->timer++;
    work->updateCount++;
}
