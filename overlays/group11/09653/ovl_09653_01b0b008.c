#include "ego_camera.h"
#include "thors_hammer.h"
#include "ovl_resident.h"

extern EgoCam D_01B05310;
extern float D_01B1B6E8;

extern void EgoTgts_init_height_offset(void *);

static __inline__ void ego_tgts_init(TargetGroup *group, EgoNode *parent, int sourceId, int unk0C, u8 flags, float height)
{
    TargetGroupInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.w0C = unk0C;
    m.flags = flags;
    m.heightOffset = height;
    EgoTgts_init_height_offset(&m);
}

/* Hides a character that is not a target; three models stay visible. */
static __inline__ void hide_bystander(TargetGroup *group, u8 *id)
{
    int i;

    for (i = 0; i < group->count; i++) {
        if (*id == group->targets[i].character.id) {
            return;
        }
    }
    switch (MsGetChrModelID(*id)) {
    case 0x106A:
    case 0x10F8:
    case 0x10FA:
        break;
    default:
        MsSetChrVisible(*id, 0);
        break;
    }
}

void thors_hammer_short_camera_task(EgoTaskCall *call)
{
    EgoFloat4 inverse[4];
    EgoFloat4 vector;
    EgoFloat4 unused[2]; /* DEBT(PADDING): 32 bytes of the stack, nothing uses them */
    EgoIVec *casterRot = &D_01B07760[0];
    EgoVec *position = &D_01B07280[9];
    SceneTranslation *target = &D_01B07190[1];
    EgoStdMat *transform = &D_01B077C0[7];
    EgoChr *caster = &D_01B070A0;
    EgoCam *camera = &D_01B05310;
    EgoVec *groupPos = &D_01B06E00;
    EgoIVec *rotation = &D_01B07760[1];
    EgoBoneMat *bone = &D_01B06BE0;
    EgoStdMat *casterMat = &D_01B077C0[6];
    EgoVec *casterPos = &D_01B07280[4];
    ModelLight *light = &D_01B06D40;
    SceneTranslation *eye = &D_01B07190[2];
    TargetGroup *group = &D_01B05450;
    ShortCamera *obj = call->context;
    ParticleTracker *head = &D_01B05290[1];
    SceneTranslation *bonePoint = &D_01B07190[0];
    int count;
    u8 *list;
    int i;

    switch (obj->state) {
    case 0:
        obj->state = 1;
        break;
    case 1:
        break;
    case 410:
        ego_chr_init(caster, &D_01B00D20, D_01B0090C, 0);
        thors_hammer_short_caster_start(&D_01B09DD0, caster);

        ego_vec_init(casterPos, &D_01B00D20);
        ego_chr_get_ground_pos(caster, &casterPos->v);
        casterPos->v.w = 1.0f;
        ego_ivec_init(casterRot, &D_01B00D20);
        ego_chr_get_yaw16(caster, &casterRot->v);
        ego_std_mat_init(casterMat, &D_01B00D20, &D_01B00AC0, casterPos, casterRot, &D_01B00A60);

        ego_bg_val_init(light, &D_01B00D60);
        light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = 0.5f;
        light->color[0] = light->color[1] = light->color[2] = 0.5f;
        ego_bg_val_start_fade(light, 0, 1.0f);

        ego_tgts_init(group, &D_01B00D20, D_01B0090C, 0, 0, -112.0f);
        thors_hammer_short_hits_start(&D_01B09BD8, group);
        ego_grp_pos_init(groupPos, &D_01B00D20, group);
        ego_rt_pos2_init(bonePoint, &D_01B00D00, (ComponentTransformNode *)bone);
        bonePoint->translation[0] = -0.55f;
        bonePoint->translation[1] = 15.0f;
        bonePoint->translation[2] = -0.1f;

        ego_vec_init(position, &D_01B00D20);
        position->v.x = -10.0f;
        position->v.y = -18.0f;
        position->v.z = D_01B1B6E8;
        position->v.w = 1.0f;
        ego_ivec_init(rotation, &D_01B00D20);
        rotation->v.x = 0;
        rotation->v.y = -0x2000;
        rotation->v.z = 0;
        ego_std_mat_init(transform, &D_01B00D20, casterMat, position, rotation, &D_01B00A60);
        ego_rt_pos2_init(eye, &D_01B00D20, (ComponentTransformNode *)casterMat);
        eye->translation[0] = position->v.x;
        eye->translation[1] = position->v.y;
        eye->translation[2] = position->v.z;
        ego_rt_pos2_init(target, &D_01B00D20, (ComponentTransformNode *)transform);
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -40.0f;

        ego_cam_init(camera, &D_01B00D20, 786.0f);
        ego_cam_set_target_damp(camera, 0.0f);
        ego_cam_set_eye_src(camera, &eye->node);
        ego_cam_set_target_src(camera, &target->node);

        transform->order = 0;
        eye->source = (ComponentTransformNode *)casterMat;
        eye->translation[0] = -2.0453100204467773f;
        eye->translation[1] = -35.29838562011719f;
        eye->translation[2] = 11.155029296875f;
        rotation->v.x = -0x3000;
        rotation->v.y = 0x1000;
        rotation->v.z = 0;
        position->v.x = 0.0f;
        position->v.y = -14.0f;
        position->v.z = 0.0f;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -40.0f;

        list = MsGetBattleList(16, &count);
        for (i = 0; i < count; list++, i++) {
            if (*list == D_01B0090C) {
                continue;
            }
            hide_bystander(group, list);
        }
        obj->state++;
        /* fallthrough */
    case 411:
        obj->stateFrames = 0;
        obj->state++;
        /* fallthrough */
    case 412:
        target->translation[2] -= 1.0f;
        if (obj->stateFrames >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;

    case 400:
        rotation->v.x = -0x3000;
        rotation->v.y = 0x1000;
        rotation->v.z = 0;
        position->v.x = 0.0f;
        position->v.y = -14.0f;
        position->v.z = 0.0f;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -80.0f;
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        ego_cam_set_roll(camera, 0);
        ego_cam_set_eye_src(camera, (EgoVec *)head);
        obj->state++;
        break;
    case 401:
        ego_cam_set_eye_damp(camera, 0.9f);
        obj->state++;
        /* fallthrough */
    case 402:
        head->sampleTime += 7.0f;
        if (head->flags & 1) {
            eye->source = (ComponentTransformNode *)&D_01B00AC0;
            sceVu0CopyVector(eye->translation, head->position);
            ego_cam_set_eye_src(camera, &eye->node);
            obj->state++;
        }
        break;
    case 403:
        break;

    case 700:
        ego_cam_set_eye_damp(camera, 0.0f);
        sceVu0CopyVector(eye->translation, &groupPos->v);
        ego_chr_get_ground_pos(caster, &vector);
        eye->translation[1] = vector.y - 20.0f;
        sceVu0InversMatrix(inverse, casterMat->mA0);
        sceVu0ApplyMatrix(&position->v, inverse, eye->translation);
        rotation->v.x = 0x2000;
        rotation->v.y = -0x1000;
        rotation->v.z = 0;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = 150.0f;
        obj->state++;
        break;
    case 701:
        break;

    case 10000:
        ego_node_detach(&camera->node);
        ego_node_free(&camera->node);
        ego_task_unlink(call->task);
        break;
    }

    obj->stateFrames++;
    obj->totalFrames++;
}
