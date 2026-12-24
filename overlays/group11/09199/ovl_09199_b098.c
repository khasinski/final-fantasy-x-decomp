struct Oef2Hdr;
#include "ego_init.h"
#include "blur_node.h"
#include "particle_tracker.h"
#include "camera_commands.h"
#include "target_group.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;       /* 0x18 */
    float f1C;       /* 0x1C */
    float f20;       /* 0x20 */
    float f24;       /* 0x24 */
    u8 pad28[0x0C];
    u32 updateCount; /* 0x34 */
    s32 timer;       /* 0x38 */
    s32 cameraAngle; /* 0x3C */
} ObjB098;

typedef struct {
    EgoVec node;
    float translation[4];
    EgoStdMat *source;
    u8 pad44[0x0C];
} SceneTrans;

typedef struct {
    float matrix[4][4];
    u8 pad40[0x70];
    EgoStdMat second;
} SceneTransformSpan;

extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoNode g_effect_root;
extern ParticleTracker g_camera_arc_tracker;
extern CameraTargetState g_ego_cam;
extern TargetGroup g_target_group;
extern EgoVec g_target_center;
extern BlurNode g_camera_blur;
extern EgoChr g_caster_ego_chr;
extern SceneTrans g_camera_offset_positions[2];
extern struct {
    EgoVec scale;
    u8 pad30[0xC0];
    EgoVec position;
} g_caster_camera_vecs;
extern EgoIVec g_scene_rots[2];
extern SceneTransformSpan g_caster_mtx_and_camera_mat;
extern EgoStdMat g_caster_camera_mats[2];
extern u8 g_hits_task[];
extern u8 g_caster_task[];
extern float g_neg_zero;

extern void ixion_thors_hammer_caster_start(void *, void *);
extern void ixion_thors_hammer_hits_start(void *, void *);
extern void EgoTgts_init(TargetGroupInit *);
extern void EgoCam_set_eye_src(CameraTarget *);
extern void EgoCam_set_target_src(CameraTarget *);
extern void EgoCam_set_target_damp(CameraValue *);
extern void EgoCam_set_eye_damp(CameraValue *);
extern void EgoCam_set_roll(CameraAngle *);
extern void EgoCam_set_screen_offset(CameraPosition *);
extern void EgoCam_start_depth_ramp(CameraRange *);
extern void EgoCam_init(CameraInit *);
extern void EgoCam_free(void *);
extern void EgoCam_detach(void *);
extern void EgdBlur2_init(void *);
extern void EgdBlur2_free(void *);
extern void EgdBlur2_detach(void *);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoChr_play_motion_thunk(void *);
extern void func_01B11998(void *);
extern void EgoRtPos2_init(void *);

static __inline__ void call_11998(EgoChr *chr, float *pos)
{
    struct { EgoChr *chr; float *pos; } m;
    m.chr = chr;
    m.pos = pos;
    func_01B11998(&m);
}

static __inline__ void call_116c0(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void call_target_group_init(TargetGroup *group, EgoNode *parent, s32 sourceId, s32 w0C, u8 flags)
{
    TargetGroupInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.w0C = w0C;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void call_scene_trans_init(SceneTrans *obj, EgoNode *parent, EgoStdMat *source)
{
    struct { SceneTrans *obj; EgoNode *parent; EgoStdMat *source; } m;
    m.obj = obj;
    m.parent = parent;
    m.source = source;
    EgoRtPos2_init(&m);
}

static __inline__ void call_cam_init(CameraTargetState *cam, EgoNode *parent, float dist)
{
    CameraInit m;
    m.parent = parent;
    m.distance = dist;
    m.object = cam;
    EgoCam_init(&m);
}

static __inline__ void call_cam_set_target_damp(CameraTargetState *cam, float val)
{
    CameraValue m;
    m.object = cam;
    m.value = val;
    EgoCam_set_target_damp(&m);
}

static __inline__ void call_cam_set_eye_damp(CameraTargetState *cam, float val)
{
    CameraValue m;
    m.object = cam;
    m.value = val;
    EgoCam_set_eye_damp(&m);
}

static __inline__ void call_cam_set_eye_src(CameraTargetState *cam, void *target)
{
    CameraTarget m;
    m.object = cam;
    m.target = target;
    EgoCam_set_eye_src(&m);
}

static __inline__ void call_cam_set_target_src(CameraTargetState *cam, void *target)
{
    CameraTarget m;
    m.object = cam;
    m.target = target;
    EgoCam_set_target_src(&m);
}

static __inline__ void call_cam_set_roll(CameraTargetState *cam, s32 angle)
{
    CameraAngle m;
    m.object = cam;
    m.angle = angle;
    EgoCam_set_roll(&m);
}

static __inline__ void call_cam_set_screen_offset(CameraTargetState *cam, const float *pos)
{
    CameraPosition m;
    m.object = cam;
    m.position = pos;
    EgoCam_set_screen_offset(&m);
}

static __inline__ void call_cam_start_depth_ramp(CameraTargetState *cam, float dist, float rate, u32 mode)
{
    CameraRange m;
    m.object = cam;
    m.distance = dist;
    m.rate = rate;
    m.mode = mode;
    EgoCam_start_depth_ramp(&m);
}

static __inline__ void call_blur_init(BlurNode *blur, EgoNode *parent, EgoVec *pos, EgoStdMat *transform)
{
    struct { BlurNode *blur; EgoNode *parent; EgoVec *pos; EgoStdMat *transform; } m;
    m.blur = blur;
    m.parent = parent;
    m.pos = pos;
    m.transform = transform;
    EgdBlur2_init(&m);
}

static __inline__ void call_blur_fade_start(BlurNode *blur, s32 mode, float colorRate, float scalarRate)
{
    ColorAndScalarFade m;
    m.object = blur;
    m.mode = mode;
    m.colorRate = colorRate;
    m.scalarRate = scalarRate;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void call_103a8(BlurNode *p) { BlurNode *m = p; EgdBlur2_detach(&m); }
static __inline__ void call_fdd8(BlurNode *p) { BlurNode *m = p; EgdBlur2_free(&m); }
static __inline__ void call_f608(CameraTargetState *p) { CameraTargetState *m = p; EgoCam_detach(&m); }
static __inline__ void call_f008(CameraTargetState *p) { CameraTargetState *m = p; EgoCam_free(&m); }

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

void ixion_thors_hammer_camera_task(EgoTaskCall *s0)
{
    float mat00[16];
    float vec40[4];
    u8 pad50[0x20];
    SceneTrans *p71d0 = g_camera_offset_positions;
    EgoVec *p7420 = &g_caster_camera_vecs.position;
    TargetGroup *p5440 = &g_target_group;
    EgoStdMat *p7f90 = g_caster_camera_mats;
    EgoIVec *p7750 = &g_scene_rots[0];
    EgoChr *p7090 = &g_caster_ego_chr;
    CameraTargetState *p5300 = &g_ego_cam;
    ObjB098 *s1 = s0->context;
    BlurNode *p6eb0 = &g_camera_blur;
    EgoVec *p6df0 = &g_target_center;
    ParticleTracker *p52c0 = &g_camera_arc_tracker;
    SceneTrans *p7220 = p71d0 + 1;
    EgoVec *p7330 = &g_caster_camera_vecs.scale;
    EgoStdMat *p80e0 = &g_caster_mtx_and_camera_mat.second;
    EgoIVec *p7780 = p7750 + 1;

    switch (s1->state) {
    case 0:
        s1->state++;
        break;
    case 1:
        break;

    case 100: {
        s32 cntA0;
        u8 *list;
        s32 i;

        ego_chr_init(p7090, &g_precam_scene_root, g_caster_id, 0);
        ixion_thors_hammer_caster_start(g_caster_task, p7090);

        ego_vec_init(p7330, &g_precam_scene_root);
        call_11998(p7090, &p7330->v.x);
        p7330->v.w = 1.0f;

        ego_ivec_init(p7750, &g_precam_scene_root);
        ego_chr_get_yaw16(p7090, &p7750->v);

        ego_std_mat_init(p7f90, &g_precam_scene_root, &g_root_mat, p7330, p7750, &g_ego_unit_scale);
        call_116c0(p7090, 0xB8);

        call_target_group_init(p5440, &g_scene_root, g_caster_id, 0, 0);
        ixion_thors_hammer_hits_start(g_hits_task, p5440);

        list = MsGetBattleList(0x10, &cntA0);
        for (i = 0; i < cntA0; list++, i++) {
            hide_bystander(p5440, list);
        }
        s1->state++;
        /* fallthrough */
    }
    case 101:
        ego_vec_init(p7420, &g_precam_scene_root);
        p7420->v.x = -10.0f;
        p7420->v.y = -18.0f;
        p7420->v.z = g_neg_zero;
        p7420->v.w = 1.0f;

        ego_ivec_init(p7780, &g_precam_scene_root);
        p7780->v.x = 0;
        p7780->v.y = -0x2000;
        p7780->v.z = 0;

        ego_std_mat_init(p80e0, &g_precam_scene_root, p7f90, p7420, p7780, &g_ego_unit_scale);

        call_scene_trans_init(p7220, &g_precam_scene_root, p7f90);
        p7220->translation[0] = p7420->v.x;
        p7220->translation[1] = p7420->v.y;
        p7220->translation[2] = p7420->v.z;

        call_scene_trans_init(p71d0, &g_precam_scene_root, p80e0);
        p71d0->translation[2] = -40.0f;
        p71d0->translation[0] = 0.0f;
        p71d0->translation[1] = 0.0f;

        call_cam_init(p5300, &g_precam_scene_root, 600.0f);
        call_cam_set_target_damp(p5300, 0.0f);
        call_cam_set_eye_src(p5300, p7220);
        call_cam_set_target_src(p5300, p71d0);
        s1->timer = 0;
        s1->state++;
        /* fallthrough */
    case 102:
        if (s1->timer >= 16) {
            s1->f1C = p71d0->translation[2];
            s1->f24 = 10.0f;
            s1->f20 = 10.0f;
            s1->state++;
            s1->timer = 0;
        }
        break;
    case 103:
        p7220->translation[1] -= 1.0f;
        p71d0->translation[2] = (s1->f1C - s1->f20) + s1->f24;
        s1->f24 *= 0.9f;
        if (s1->timer >= 20) {
            s1->timer = 0;
            s1->state = 104;
        }
        break;
    case 104:
        if (s1->timer >= 10) {
            s1->timer = 0;
            s1->state++;
        }
        break;
    case 105: {
        float z;
        call_blur_init(p6eb0, &g_effect_root, &g_root_pos, &g_root_mat);
        p6eb0->fade.currentColor[3] = 96.0f;
        p6eb0->fade.currentColor[2] = 128.0f;
        p6eb0->fade.currentColor[1] = 128.0f;
        p6eb0->fade.currentColor[0] = 128.0f;
        p6eb0->fade.targetColor[2] = 128.0f;
        p6eb0->fade.targetColor[1] = 128.0f;
        p6eb0->fade.targetColor[0] = 128.0f;
        p6eb0->fade.targetColor[3] = 0.0f;
        p6eb0->fade.currentScalar = 1.0f;
        p6eb0->fade.targetScalar = 1.0f;
        call_blur_fade_start(p6eb0, 0, 1.0f / 29.0f, 1.0f / 29.0f);

        p7420->v.x = 0.0f;
        p7420->v.y = -1.0f;
        p7420->v.z = -10.0f;
        p7780->v.x = 0;
        p7780->v.y = -0x1000;
        p7780->v.z = 0;
        z = p7420->v.x;
        p7220->translation[0] = z;
        p7220->translation[1] = -1.0f;
        p7220->translation[2] = -10.0f;
        p71d0->translation[0] = z;
        p71d0->translation[1] = z;
        p71d0->translation[2] = -10.0f;
        s1->f1C = 60.0f;
        s1->f20 = 1.0f;
        vec40[0] = z;
        vec40[1] = s1->f1C;
        vec40[2] = z;
        call_cam_set_screen_offset(p5300, vec40);
        s1->state++;
        break;
    }
    case 106: {
        float t;
        vec40[0] = 0.0f;
        t = frnd();
        vec40[1] = s1->f1C + (t - 0.99f) * 10.0f * s1->f20;
        vec40[2] = 0.0f;
        call_cam_set_screen_offset(p5300, vec40);
        s1->f20 *= 0.98f;
        break;
    }

    case 150:
        s1->state = 151;
        /* fallthrough */
    case 151:
        p80e0->order = 1;
        p7220->translation[1] = -20.0f;
        p7220->translation[0] = 0.0f;
        p7220->translation[2] = 0.0f;
        p71d0->translation[0] = 0.0f;
        p71d0->translation[1] = 0.0f;
        p7420->v.x = 15.0f;
        p7420->v.y = -1.0f;
        p7420->v.z = 0.0f;
        p71d0->translation[2] = -50.0f;
        s1->f24 = 0.0f;
        vec40[0] = 0.0f;
        p7780->v.y = -0x800;
        vec40[1] = s1->f24;
        p7780->v.x = 0;
        p7780->v.z = 0;
        vec40[2] = 0.0f;
        call_cam_set_screen_offset(p5300, vec40);
        s1->cameraAngle = 0;
        s1->state++;
        /* fallthrough */
    case 152:
        p7780->v.x -= 0x14;
        p7780->v.y += 0x80;
        p71d0->translation[2] -= 0.3f;
        s1->cameraAngle -= 0x10;
        call_cam_set_roll(p5300, s1->cameraAngle);
        vec40[0] = 0.0f;
        vec40[1] = s1->f24;
        vec40[2] = 0.0f;
        call_cam_set_screen_offset(p5300, vec40);
        break;

    case 160:
        s1->state = 161;
        /* fallthrough */
    case 161:
        s1->state++;
        break;
    case 162:
        break;

    case 200:
        p7220->translation[0] = 0.0f;
        p7220->translation[1] = 0.0f;
        p7220->translation[2] = 0.0f;
        p7780->v.x = 0x800;
        p7780->v.y = 0;
        p7780->v.z = 0;
        p7420->v.x = 0.0f;
        p7420->v.y = -2.0f;
        p7420->v.z = 0.0f;
        switch (MsGetBattleScene()) {
        case 0x016B0000:
        case 0x016B0001:
        case 0x016B0002:
        case 0x016B0003:
            p71d0->translation[1] = 0.0f;
            p71d0->translation[2] = 65.0f;
            p71d0->translation[0] = 0.0f;
            break;
        default:
            p71d0->translation[1] = 0.0f;
            p71d0->translation[2] = 80.0f;
            p71d0->translation[0] = 0.0f;
            break;
        }
        s1->f1C = 200.0f;
        s1->cameraAngle = 0x3E8;
        s1->f20 = 40.0f;
        vec40[1] = 100.0f;
        vec40[0] = 0.0f;
        vec40[2] = 0.0f;
        call_cam_set_screen_offset(p5300, vec40);
        call_cam_set_roll(p5300, s1->cameraAngle);
        call_cam_start_depth_ramp(p5300, 786.0f, 0.0f, 0);
        s1->timer = 0;
        s1->state++;
        break;
    case 201:
        p7780->v.x -= 1;
        p7780->v.y += 0x48;
        break;
    case 202:
        break;

    case 180:
        s1->state = 181;
        /* fallthrough */
    case 181:
        s1->f1C += 1.5f;
        s1->f20 -= 1.0f;
        s1->cameraAngle -= 0x10;
        vec40[0] = s1->f1C;
        vec40[1] = s1->f20;
        vec40[2] = 0.0f;
        p7220->translation[1] -= 0.7f;
        p7220->translation[2] -= 0.7f;
        p7780->v.x -= 1;
        p7780->v.y += 0x48;
        break;

    case 410:
        p80e0->order = 0;
        p7220->source = &g_root_mat;
        sceVu0CopyVector(p7220->translation, p52c0->position);
        p7420->v.x = 0.0f;
        p7420->v.y = -14.0f;
        p7420->v.z = 0.0f;
        p7780->v.x = -0x3000;
        p7780->v.y = 0x1000;
        p7780->v.z = 0;
        p71d0->translation[0] = 0.0f;
        p71d0->translation[1] = 0.0f;
        p71d0->translation[2] = -40.0f;
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        call_cam_set_screen_offset(p5300, vec40);
        call_cam_start_depth_ramp(p5300, 786.0f, 0.0f, 0);
        call_cam_set_roll(p5300, 0);
        s1->state++;
        break;
    case 411:
        s1->timer = 0;
        s1->state = 412;
        /* fallthrough */
    case 412:
        p71d0->translation[2] -= 1.0f;
        if (s1->timer >= 40) {
            s1->state++;
        }
        break;
    case 413:
        break;

    case 400:
        p7420->v.x = 0.0f;
        p7420->v.y = -14.0f;
        p7420->v.z = 0.0f;
        p7780->v.x = -0x3000;
        p7780->v.y = 0x1000;
        p7780->v.z = 0;
        p71d0->translation[0] = 0.0f;
        p71d0->translation[1] = 0.0f;
        p71d0->translation[2] = -80.0f;
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        call_cam_set_screen_offset(p5300, vec40);
        call_cam_start_depth_ramp(p5300, 786.0f, 0.0f, 0);
        call_cam_set_roll(p5300, 0);
        call_cam_set_eye_src(p5300, p52c0);
        s1->state++;
        break;
    case 401:
        call_cam_set_eye_damp(p5300, 0.9f);
        s1->state++;
        /* fallthrough */
    case 402:
        p52c0->sampleTime += 7.0f;
        if (p52c0->flags & 1) {
            p7220->source = &g_root_mat;
            sceVu0CopyVector(p7220->translation, p52c0->position);
            call_cam_set_eye_src(p5300, p7220);
            s1->state++;
        }
        break;
    case 403:
        break;

    case 700:
        call_cam_set_eye_damp(p5300, 0.0f);
        sceVu0CopyVector(p7220->translation, &p6df0->v);
        call_11998(p7090, vec40);
        p7220->translation[1] = vec40[1] - 20.0f;
        sceVu0InversMatrix(mat00, g_caster_mtx_and_camera_mat.matrix);
        sceVu0ApplyMatrix(&p7420->v, mat00, p7220->translation);
        p7780->v.x = 0x2000;
        p7780->v.y = -0x1000;
        p7780->v.z = 0;
        p71d0->translation[0] = 0.0f;
        p71d0->translation[1] = 0.0f;
        p71d0->translation[2] = 150.0f;
        s1->state++;
        break;
    case 701:
        break;

    case 10000:
        call_103a8(p6eb0);
        call_fdd8(p6eb0);
        call_f608(p5300);
        call_f008(p5300);
        ego_task_unlink(s0->task);
        break;
    }

    s1->timer++;
    s1->updateCount++;
}
