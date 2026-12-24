#define TARGET_GROUP_SPECIAL_CENTER
#include "ffx/oef2.h"
#include "ego_camera.h"
#include "ego_objects.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    u8 pad30[4];
    s32 totalFrames;/* 0x34 */
    s32 stateFrames;/* 0x38 */
    s32 roll;       /* 0x3C */
} ThorsHammerCamWork;

typedef struct {
    EgoVec position;
    u8 pad30[4];
    float f34;
    u32 flags;
} MotionNode_09208;

extern int MsGetChrModelID(int);
extern void ego_task_start_with_arg(void *, EgoChr *);
extern void EgoTgts_init_special_center(void *);
extern void func_01B11220(void *);
extern void func_01B11820(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void EgoChr_play_motion_thunk(void *);

extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern MotionNode_09208 g_camera_arc_tracker;
extern EgoCam g_ego_cam;
extern TargetGroup g_target_group;
extern EgoVec g_target_center;
extern BlurNode g_camera_blur;
extern EgoChr g_caster_ego_chr;
extern SceneTranslation g_camera_offset_positions[2];
extern EgoVec g_scene_vecs[10];
extern EgoIVec g_scene_rots[2];
extern EgoStdMat g_scene_mats[8];
extern u8 g_caster_task[];
extern float g_neg_zero;

static __inline__ void call_tgts_init(TargetGroup *group, EgoNode *parent, int sourceId, int unk0C, u8 flags)
{
    TargetGroupInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.w0C = unk0C;
    m.flags = flags;
    EgoTgts_init_special_center(&m);
}

static __inline__ void call_chr_138d8(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_blur_detach(BlurNode *blur)
{
    BlurNode *m = blur;
    func_01B125C0(&m);
}

static __inline__ void call_blur_free(BlurNode *blur)
{
    BlurNode *m = blur;
    func_01B11FF0(&m);
}

static __inline__ void call_cam_detach(EgoCam *cam)
{
    EgoCam *m = cam;
    func_01B11820(&m);
}

static __inline__ void call_cam_free(EgoCam *cam)
{
    EgoCam *m = cam;
    func_01B11220(&m);
}

void thors_hammer_camera_task(EgoTaskCall *call)
{
    EgoFloat4 inverse[4];
    EgoFloat4 vector;
    EgoFloat4 unused[2];
    int count;
    EgoIVec *casterRot = &g_scene_rots[0];
    EgoVec *position = &g_scene_vecs[9];
    SceneTranslation *target = &g_camera_offset_positions[0];
    EgoChr *caster = &g_caster_ego_chr;
    EgoCam *camera = &g_ego_cam;
    BlurNode *blur = &g_camera_blur;
    TargetGroup *group = &g_target_group;
    MotionNode_09208 *motion = &g_camera_arc_tracker;
    EgoIVec *rotation = &g_scene_rots[1];
    EgoVec *casterPos = &g_scene_vecs[4];
    ThorsHammerCamWork *obj = call->context;
    SceneTranslation *eye = &g_camera_offset_positions[1];
    EgoStdMat *transform = &g_scene_mats[7];
    EgoStdMat *casterMat = &g_scene_mats[6];
    EgoVec *groupPos = &g_target_center;

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        break;
    case 100: {
        u8 *p;
        int i, j;

        ego_chr_init(caster, &g_precam_scene_root, g_caster_id, 0);
        ego_task_start_with_arg(g_caster_task, caster);
        ego_vec_init(casterPos, &g_precam_scene_root);
        ego_chr_get_ground_pos(caster, &casterPos->v);
        casterPos->v.w = 1.0f;
        ego_ivec_init(casterRot, &g_precam_scene_root);
        ego_chr_get_yaw16(caster, &casterRot->v);
        ego_std_mat_init(casterMat, &g_precam_scene_root, &g_root_mat, casterPos, casterRot, &g_ego_unit_scale);
        call_chr_138d8(caster, 0xB8);
        call_tgts_init(group, &g_precam_scene_root, g_caster_id, 0, 0);

        p = MsGetBattleList(0x10, &count);
        for (i = 0; i < count; p++, i++) {
            if (*p != g_caster_id) {
                for (j = 0; j < group->count; j++) {
                    if (*p == group->targets[j].character.id) {
                        goto next_i; /* goto: search hit: continue outer loop from inner scan */
                    }
                }
                switch (MsGetChrModelID(*p)) {
                case 0x106A:
                case 0x10F8:
                case 0x10FA:
                    break;
                default:
                    MsSetChrVisible(*p, 0);
                    break;
                }
            }
        next_i:;
        }
        obj->state++;
    }
    /* fallthrough */
    case 101:
        ego_vec_init(position, &g_precam_scene_root);
        position->v.x = -10.0f;
        position->v.y = -18.0f;
        position->v.z = g_neg_zero;
        position->v.w = 1.0f;
        ego_ivec_init(rotation, &g_precam_scene_root);

        rotation->v.x = 0;
        if (MsGetBattleScene() == 0x024F000A) {
            rotation->v.y = -0x3000;
        } else {
            rotation->v.y = -0x2000;
        }
        rotation->v.z = 0;
        ego_std_mat_init(transform, &g_precam_scene_root, casterMat, position, rotation, &g_ego_unit_scale);
        ego_rt_pos2_init(eye, &g_precam_scene_root, casterMat);
        eye->translation[0] = position->v.x;
        eye->translation[1] = position->v.y;
        eye->translation[2] = position->v.z;
        ego_rt_pos2_init(target, &g_precam_scene_root, transform);

        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -40.0f;
        ego_cam_init(camera, &g_precam_scene_root, 600.0f);
        ego_cam_set_target_damp(camera, 0.0f);
        ego_cam_set_eye_src(camera, &eye->node);
        ego_cam_set_target_src(camera, &target->node);

        obj->stateFrames = 0;
        obj->state++;
    /* fallthrough */
    case 102:
        if (obj->stateFrames >= 16) {
            obj->f1C = target->translation[2];
            obj->f24 = 10.0f;
            obj->f20 = 10.0f;
            obj->stateFrames = 0;
            obj->state++;
        }
        break;
    case 103:
        eye->translation[1] -= 1.0f;
        target->translation[2] = (obj->f1C - obj->f20) + obj->f24;
        obj->f24 *= 0.9f;
        if (obj->stateFrames >= 20) {
            obj->stateFrames = 0;
            obj->state = 104;
        }
        break;
    case 104:
        if (obj->stateFrames >= 10) {
            obj->stateFrames = 0;
            obj->state++;
        }
        break;
    case 105:
        ego_blur_init(blur, &g_effect_root, &g_root_pos, &g_root_mat);
        blur->fade.currentColor[0] = blur->fade.currentColor[1] = blur->fade.currentColor[2] = 128.0f;
        blur->fade.currentColor[3] = 96.0f;
        blur->fade.targetColor[0] = blur->fade.targetColor[1] = blur->fade.targetColor[2] = 128.0f;
        blur->fade.targetColor[3] = 0.0f;
        blur->fade.currentScalar = 1.0f;
        blur->fade.targetScalar = 1.0f;
        ego_blur_start_fade(blur, 0, 1.0f / 29.0f, 1.0f / 29.0f);

        position->v.x = 0.0f;
        position->v.y = -1.0f;
        position->v.z = -10.0f;
        eye->translation[0] = position->v.x;
        eye->translation[1] = position->v.y;
        eye->translation[2] = position->v.z;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = position->v.z;
        rotation->v.x = 0;
        rotation->v.y = -0x1000;
        rotation->v.z = 0;
        obj->f1C = 60.0f;
        obj->f20 = 1.0f;
        vector.x = 0.0f;
        vector.y = obj->f1C;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        obj->state++;
        break;
    case 106:
        vector.x = 0.0f;
        vector.y = obj->f1C + (frnd() - 0.99f) * 10.0f * obj->f20;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        obj->f20 *= 0.98f;
        break;
    case 150:
        obj->state = 151;
    /* fallthrough */
    case 151:
        transform->order = 1;
        eye->translation[0] = 0.0f;
        eye->translation[1] = -20.0f;
        eye->translation[2] = 0.0f;
        position->v.x = 15.0f;
        position->v.y = -1.0f;
        position->v.z = 0.0f;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -50.0f;
        rotation->v.x = 0;
        rotation->v.y = -0x800;
        rotation->v.z = 0;
        obj->f24 = 0.0f;
        vector.x = 0.0f;
        vector.y = obj->f24;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        obj->roll = 0;
        obj->state++;
    /* fallthrough */
    case 152:
        rotation->v.x -= 0x14;
        rotation->v.y += 0x80;
        obj->roll -= 0x10;
        target->translation[2] -= 0.3f;
        ego_cam_set_roll(camera, obj->roll);
        vector.x = 0.0f;
        vector.y = obj->f24;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        break;
    case 160:
        obj->state = 161;
    /* fallthrough */
    case 161:
        obj->state++;
        break;
    case 162:
        break;
    case 200:
        eye->translation[0] = 0.0f;
        eye->translation[1] = -25.0f;
        eye->translation[2] = 0.0f;
        position->v.x = 0.0f;
        position->v.y = -4.0f;
        position->v.z = 0.0f;
        target->translation[0] = 10.0f;
        target->translation[1] = -10.0f;
        rotation->v.x = 0;
        rotation->v.y = 0;
        rotation->v.z = 0;
        obj->roll = 1000;
        obj->f1C = 200.0f;
        obj->f20 = 80.0f;
        vector.x = 0.0f;
        vector.y = 100.0f;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        ego_cam_set_roll(camera, obj->roll);
        ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        switch (MsGetBattleScene()) {
        case 0x024F000A:
            target->translation[2] = 70.0f;
            obj->f28 = 0.15f;
            obj->f2C = 0.4f;
            break;
        case 0x024B0005:
            target->translation[2] = 100.0f;
            obj->f28 = 0.15f;
            obj->f2C = 0.5f;
            break;
        default:
            target->translation[2] = 100.0f;
            obj->f2C = 0.8f;
            obj->f28 = 0.0f;
            break;
        }
        obj->stateFrames = 0;
        obj->state++;
        break;
    case 201:
        eye->translation[1] -= obj->f28;
        eye->translation[2] -= obj->f2C;
        target->translation[2] -= obj->f2C;
        break;
    case 202:
        break;
    case 180:
        obj->state = 181;
    /* fallthrough */
    case 181:
        obj->f1C += 1.5f;
        obj->f20 -= 1.0f;
        vector.x = obj->f1C;
        vector.y = obj->f20;
        vector.z = 0.0f;
        obj->roll -= 0x10;
        eye->translation[1] -= obj->f28;
        eye->translation[2] -= obj->f2C;
        position->v.z -= obj->f2C;
        break;
    case 410:
        transform->order = 0;
        eye->source = (ComponentTransformNode *)&g_root_mat;
        sceVu0CopyVector(eye->translation, &motion->position.v);
        position->v.x = 0.0f;
        position->v.y = -14.0f;
        position->v.z = 0.0f;
        rotation->v.x = -0x3000;
        rotation->v.y = 0x1000;
        rotation->v.z = 0;
        target->translation[0] = 0.0f;
        target->translation[1] = 0.0f;
        target->translation[2] = -40.0f;
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        ego_cam_set_roll(camera, 0);
        obj->state++;
        break;
    case 411:
        obj->stateFrames = 0;
        obj->state = 412;
    /* fallthrough */
    case 412:
        target->translation[2] -= 1.0f;
        if (obj->stateFrames >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        int id;
        rotation->v.x = -0x3000;
        rotation->v.y = 0x1000;
        rotation->v.z = 0;
        id = MsGetBattleScene();
        if (id == 0x024B0005 || id == 0x024F000A) {
            position->v.x = 0.0f;
            position->v.y = -14.0f;
            position->v.z = 0.0f;
            target->translation[0] = 0.0f;
            target->translation[1] = 0.0f;
            target->translation[2] = -40.0f;
            ego_cam_start_depth_ramp(camera, 400.0f, 0.0f, 0);
        } else {
            position->v.x = 0.0f;
            position->v.y = -14.0f;
            position->v.z = 0.0f;
            target->translation[0] = 0.0f;
            target->translation[1] = 0.0f;
            target->translation[2] = -80.0f;
            ego_cam_start_depth_ramp(camera, 786.0f, 0.0f, 0);
        }
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        ego_cam_set_screen_offset(camera, &vector);
        ego_cam_set_roll(camera, 0);
        ego_cam_set_eye_src(camera, &motion->position);
        obj->state++;
        break;
    }
    case 401:
        ego_cam_set_eye_damp(camera, 0.9f);
        obj->state++;
    /* fallthrough */
    case 402:
        motion->f34 += 13.0f;
        if (motion->flags & 1) {
            eye->source = (ComponentTransformNode *)&g_root_mat;
            sceVu0CopyVector(eye->translation, &motion->position.v);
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
        eye->source = (ComponentTransformNode *)casterMat;
        eye->translation[0] = 50.0f;
        eye->translation[1] = 0.0f;
        eye->translation[2] = -400.0f;
        target->source = (ComponentTransformNode *)casterMat;
        rotation->v.x = 0;
        rotation->v.y = 0;
        rotation->v.z = 0;
        switch (MsGetBattleScene()) {
        case 0x02370000:
            target->translation[0] = -20.0f;
            target->translation[1] = -100.0f;
            target->translation[2] = 200.0f;
            break;
        case 0x02380000:
            target->translation[0] = -200.0f;
            target->translation[1] = -100.0f;
            target->translation[2] = 200.0f;
            break;
        case 0x024F000A:
            target->translation[0] = -20.0f;
            target->translation[1] = -50.0f;
            target->translation[2] = 50.0f;
            break;
        default:
            target->translation[0] = -20.0f;
            target->translation[1] = -50.0f;
            target->translation[2] = 100.0f;
            break;
        }
        if (MsGetBattleScene() == 0x02380000) {
            ego_cam_set_roll(camera, 0x800);
        } else {
            ego_cam_set_roll(camera, 0x200);
        }
        obj->state++;
        break;
    case 701:
        break;
    case 10000:
        call_blur_detach(blur);
        call_blur_free(blur);
        call_cam_detach(camera);
        call_cam_free(camera);
        ego_task_unlink(call->task);
        break;
    }
    obj->stateFrames++;
    obj->totalFrames++;
}
