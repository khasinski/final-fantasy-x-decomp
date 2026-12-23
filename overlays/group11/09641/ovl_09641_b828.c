/* Group 11 effect 09641 (Aerospark under water): the camera, the anchors of the caster and the light. */
#include "../../ego_camera.h"
#include "../../ego_objects.h"
#include "ovl_resident.h"

typedef struct CameraWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
} CameraWork;

extern int D_01B00B84;          /* target */
extern u8 D_01B00B90;           /* caster */
extern EgoVec D_01B00CD0;       /* scale 1 */
extern EgoStdMat D_01B00D30;    /* world */
extern u8 D_01B00F6C;           /* mark of the current pass */
extern EgoNode D_01B00F90;
extern EgoNode D_01B00FD0;
extern EgoVec D_01B00FF0;
extern EgoVec D_01B01020;
extern EgoIVec D_01B01050;
extern EgoStdMat D_01B01080;
extern BlurNode D_01B04330;
extern EgoCam D_01B043B0;
extern ModelLight D_01B04970;
extern EgoChr D_01B04AF0;
extern SceneTranslation D_01B04C80[];
extern EgoVec D_01B04EB0[];
extern EgoIVec D_01B05120[];
extern EgoStdMat D_01B05210[];

extern void MsGetMapCenter(void *);
extern void Ch_MotionSetHokan(Chr *, int);
extern void EgoCam_start_screen_offset(void *);
extern void EgoCam_start_eye_ramp(void *);
extern void EgoCam_free(void *);     /* empty in retail, name from its use only */
extern void EgoChr_cloth_reset(void *);
extern void EgoChr_set_pos(void *);
extern void EgoChr_set_rot(void *);
extern void EgoChr_visit(void *);

/* The camera moves to `position`. */
static __inline__ void ego_cam_start_eye_ramp(EgoCam *cam, EgoFloat4 *position, float rate)
{
    struct { EgoCam *cam; EgoFloat4 *position; float rate; } m;
    m.cam = cam;
    m.position = position;
    m.rate = rate;
    EgoCam_start_eye_ramp(&m);
}

static __inline__ void ego_cam_start_screen_offset(EgoCam *cam, EgoFloat4 *offset, EgoFloat4 *rate, int mode)
{
    struct { EgoCam *cam; EgoFloat4 *offset, *rate; int mode; } m;
    m.cam = cam;
    m.offset = offset;
    m.rate = rate;
    m.mode = mode;
    EgoCam_start_screen_offset(&m);
}

static __inline__ void ego_cam_free(EgoCam *cam)
{
    struct { EgoCam *cam; } m;
    m.cam = cam;
    EgoCam_free(&m);
}

static __inline__ void ego_chr_set_pos(EgoChr *chr, EgoFloat4 *position)
{
    struct { EgoChr *chr; EgoFloat4 *position; } m;
    m.chr = chr;
    m.position = position;
    EgoChr_set_pos(&m);
}

static __inline__ void ego_chr_set_rot(EgoChr *chr, float yaw)
{
    struct { EgoChr *chr; float yaw; } m;
    m.chr = chr;
    m.yaw = yaw;
    EgoChr_set_rot(&m);
}

static __inline__ void ego_chr_visit(EgoChr *chr, u8 mark)
{
    struct { EgoChr *chr; u8 done, mark; } m;
    m.chr = chr;
    m.mark = mark;
    EgoChr_visit(&m);
}

static __inline__ void ego_chr_cloth_reset(EgoChr *chr)
{
    struct { EgoChr *chr; } m;
    m.chr = chr;
    EgoChr_cloth_reset(&m);
}

void aerospark_uw_camera_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];        /* not used */
    EgoFloat4 position;
    EgoFloat4 rate;
    EgoFloat4 vector;           /* not used */
    s32 count;
    CameraWork *work = call->context;
    EgoIVec *casterAngles = &D_01B05120[0];
    EgoCam *cam = &D_01B043B0;
    SceneTranslation *focus = &D_01B04C80[3];
    EgoChr *caster = &D_01B04AF0;
    EgoVec *eye = &D_01B04EB0[9];
    EgoIVec *eyeAngles = &D_01B05120[4];
    EgoStdMat *eyeMat = &D_01B05210[7];
    EgoStdMat *casterMat = &D_01B05210[3];
    BlurNode *blur = &D_01B04330;

    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        break;
    case 900: {
        EgoVec *casterPosition = &D_01B04EB0[0];

        ego_chr_init(caster, &D_01B00F90, D_01B00B90, 0);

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
        ego_chr_visit(caster, D_01B00F6C);

        ego_vec_init(casterPosition, &D_01B00F90);
        ego_chr_get_ground_pos(caster, &casterPosition->v);
        casterPosition->v.w = 1.0f;
        ego_ivec_init(casterAngles, &D_01B00F90);
        ego_chr_get_yaw16(caster, &casterAngles->v);
        if (MsGetBattleScene() == 0x02370000) {
            casterAngles->v.y -= 0x4000;
        }
        ego_std_mat_init(casterMat, &D_01B00F90, &D_01B00D30, casterPosition, casterAngles, &D_01B00CD0);
        ego_std_mat_visit(casterMat, D_01B00F6C);

        ego_vec_init(&D_01B00FF0, &D_01B00F90);
        D_01B00FF0.v.x = 0.0f;
        D_01B00FF0.v.y = 0.0f;
        D_01B00FF0.v.z = 0.0f;
        D_01B00FF0.v.w = 1.0f;
        ego_vec_init(&D_01B01020, &D_01B00F90);
        ego_chr_get_scale(caster, &D_01B01020.v);
        ego_ivec_init(&D_01B01050, &D_01B00F90);
        D_01B01050.v.x = 0;
        D_01B01050.v.y = 0;
        D_01B01050.v.z = 0;
        ego_std_mat_init(&D_01B01080, &D_01B00F90, casterMat, &D_01B00FF0, &D_01B01050, &D_01B01020);
        ego_chr_set_org_mtx(caster, &D_01B01080);
        ego_chr_cloth_reset(caster);
        D_01B00FF0.v.x = 0.0f;
        D_01B00FF0.v.y = 0.0f;
        D_01B00FF0.v.z = 30.0f;
        MsEffectSetMotion(D_01B00B90, 0xDF);
        Ch_MotionSetHokan(caster->chr, 0);

        ego_cam_init(&D_01B043B0, &D_01B00F90, 700.0f);
        position.x = -2.0f;
        position.y = -20.0f;
        position.z = -70.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        ego_cam_start_eye_ramp(cam, &position, 0.01f);

        ego_vec_init(eye, &D_01B00F90);
        eye->v.x = -7.0f;
        eye->v.y = -10.0f;
        eye->v.z = -70.0f;
        ego_ivec_init(eyeAngles, &D_01B00F90);
        eyeAngles->v.x = 0;
        eyeAngles->v.y = 0;
        eyeAngles->v.z = 0;
        ego_std_mat_init(eyeMat, &D_01B00F90, casterMat, eye, eyeAngles, &D_01B00CD0);
        eyeMat->order = 2;
        ego_rt_pos2_init(focus, &D_01B00F90, eyeMat);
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
                if (*id != D_01B00B90 && *id != D_01B00B84 && *id != 0xFF) {
                    MsSetChrVisible(*id, 0);
                }
            }
        }

        ego_bg_val_init(&D_01B04970, &D_01B00FD0);
        D_01B04970.factors[0] = D_01B04970.factors[1] = D_01B04970.factors[2] = D_01B04970.factors[3] = 0.5f;
        D_01B04970.color[0] = D_01B04970.color[1] = D_01B04970.color[2] = 0.5f;
        ego_bg_val_start_fade(&D_01B04970, 0, 1.0f);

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
