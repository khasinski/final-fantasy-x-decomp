/* Group 11 effect 09614 (summon of Dark Ixion): the camera, the anchors of the caster, blur and flash. */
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
    s32 angularStep;            /* 0x3C */
} CameraWork;

/* Blur of the previous picture; `alpha` 0 ends it. The member names are inferred from their use. */
typedef struct EgdBlur {
    EgoNode node;
    u8 alpha;                   /* 0x1C */
    u8 pad1D[3];
    float scale;                /* 0x20 */
    s32 w24;
} EgdBlur;

/* The members of EgoCam that the scene changes itself. */
typedef struct CameraSources {
    EgoNode node;
    u8 pad1C[0x10C];
    EgoVec *eyeSource;          /* 0x128 */
    EgoVec *targetSource;       /* 0x12C */
    s32 flags;                  /* 0x130 */
} CameraSources;

extern int D_01B00B84;          /* target */
extern u8 D_01B00B90;           /* caster */
extern EgoVec D_01B00CA0;       /* position 0 */
extern EgoVec D_01B00CD0;       /* scale 1 */
extern EgoStdMat D_01B00D30;    /* world */
extern u8 D_01B00F6C;           /* mark of the current pass */
extern EgoNode D_01B00F90;
extern EgoNode D_01B00FB0;
extern EgoVec D_01B00FF0;
extern EgoVec D_01B01020;
extern EgoIVec D_01B01050;
extern EgoStdMat D_01B01080;
extern EgdBlur D_01B04280;
extern BlurNode D_01B04330;
extern EgoCam D_01B043B0;
extern ColorTransition D_01B04A90;
extern EgoChr D_01B04AF0;
extern SceneTranslation D_01B04C80[];
extern EgoVec D_01B04EB0[];
extern EgoIVec D_01B05120[];
extern EgoStdMat D_01B05210[];

extern void MsGetMapCenter(void *);
extern void EgdBlur_init_zero_flag(void *);
extern void EgdBlur_detach(void *);     /* these two: names inferred, the same code as EgoNode_detach, one copy per class */
extern void EgdBlur2_detach(void *);
extern void EgoCam_start_screen_offset(void *);
extern void EgoCam_start_eye_ramp(void *);
extern void EgoCam_start_orbit(void *);
extern void EgoCam_set_target(void *);
extern void EgoCam_set_target_goal(void *);
extern void EgoCam_set_eye(void *);
extern void EgoCam_set_flag(void *);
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

static __inline__ void ego_cam_set_target(EgoCam *cam, EgoFloat4 *position)
{
    struct { EgoCam *cam; EgoFloat4 *position; } m;
    m.cam = cam;
    m.position = position;
    EgoCam_set_target(&m);
}

static __inline__ void ego_cam_set_target_goal(EgoCam *cam, EgoFloat4 *position)
{
    struct { EgoCam *cam; EgoFloat4 *position; } m;
    m.cam = cam;
    m.position = position;
    EgoCam_set_target_goal(&m);
}

static __inline__ void ego_cam_set_eye(EgoCam *cam, EgoFloat4 *position)
{
    struct { EgoCam *cam; EgoFloat4 *position; } m;
    m.cam = cam;
    m.position = position;
    EgoCam_set_eye(&m);
}

/* Only these two values occur here. The names are inferred, but the member has a type other than int: retail does not
 * keep its store in order with the stores to the angles. */
enum CamOrbitMode {
    CAM_ORBIT_START = 0,
    CAM_ORBIT_CHANGE = 1
};

/* The camera turns by `angles`, damped by `rates`. */
static __inline__ void ego_cam_start_orbit(EgoCam *cam, EgoInt4 *angles, EgoFloat4 *rates, int mode)
{
    struct { EgoCam *cam; EgoInt4 *angles; EgoFloat4 *rates; enum CamOrbitMode mode; } m;
    m.cam = cam;
    m.angles = angles;
    m.rates = rates;
    m.mode = mode;
    EgoCam_start_orbit(&m);
}

static __inline__ void ego_cam_set_flag(EgoCam *cam, u32 shift, u32 set)
{
    struct { EgoCam *cam; u32 shift; u32 set; } m;
    m.cam = cam;
    m.shift = shift;
    m.set = set;
    EgoCam_set_flag(&m);
}

static __inline__ void egd_blur_init(EgdBlur *blur, EgoNode *parent)
{
    struct { EgdBlur *blur; EgoNode *parent; } m;
    m.blur = blur;
    m.parent = parent;
    EgdBlur_init_zero_flag(&m);
}

static __inline__ void egd_blur_detach(EgdBlur *blur)
{
    struct { EgdBlur *blur; } m;
    m.blur = blur;
    EgdBlur_detach(&m);
}

static __inline__ void ego_blur_detach(BlurNode *blur)
{
    struct { BlurNode *blur; } m;
    m.blur = blur;
    EgdBlur2_detach(&m);
}

void dark_ixion_summon_camera_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];        /* not used */
    EgoFloat4 position;
    EgoFloat4 rate;
    EgoInt4 turn;
    SceneTranslation *focus = &D_01B04C80[3];
    EgoIVec *eyeAngles = &D_01B05120[4];
    EgdBlur *picture = &D_01B04280;
    EgoVec *eye = &D_01B04EB0[9];
    EgoChr *caster = &D_01B04AF0;
    ColorTransition *flash = &D_01B04A90;
    SceneTranslation *eyePoint = &D_01B04C80[2];
    EgoStdMat *eyeMat = &D_01B05210[7];
    SceneTranslation *blurPoint = &D_01B04C80[1];
    /* DEBT(REG): without the pin the address of the message blocks gets $23 and work $fp, nothing else changes. */
    register CameraWork *work __asm__("$23") = call->context;
    EgoCam *cam = &D_01B043B0;
    BlurNode *blur = &D_01B04330;
    EgoStdMat *casterMat = &D_01B05210[3];

    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        break;
    case 150: {
        EgoVec *casterPosition = &D_01B04EB0[0];
        EgoIVec *casterAngles = &D_01B05120[0];
        s32 count;
        s32 i;
        u8 *id;

        ego_chr_init(caster, &D_01B00F90, D_01B00B90, 0);

        MsGetMapCenter(&position);
        ego_chr_set_pos(caster, &position);
        ego_chr_set_rot(caster, 0.0f);
        ego_chr_visit(caster, D_01B00F6C);

        ego_vec_init(casterPosition, &D_01B00F90);
        ego_chr_get_ground_pos(caster, &casterPosition->v);
        casterPosition->v.w = 1.0f;
        ego_ivec_init(casterAngles, &D_01B00F90);
        ego_chr_get_yaw16(caster, &casterAngles->v);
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
        ego_std_mat_visit(&D_01B01080, D_01B00F6C);
        ego_chr_set_org_mtx(caster, &D_01B01080);
        ego_chr_cloth_reset(caster);

        {
            EgoFloat4 vector;

            ego_rt_pos2_init(eyePoint, &D_01B00F90, &D_01B05210[3]);
            eyePoint->translation[1] = -14.0f;
            ego_cam_init(cam, &D_01B00F90, 700.0f);
            ego_cam_set_target_damp(cam, 0.0f);
            ego_cam_set_eye_src(cam, &eyePoint->node);
            vector.x = 0.0f;
            vector.y = -16.0f;
            vector.z = -4.0f;
            vector.w = 1.0f;
            sceVu0ApplyMatrix(&vector, casterMat->mA0, &vector);
            ego_cam_set_target(cam, &vector);
            vector.x = 10.0f;
            vector.y = 0.0f;
            vector.z = 0.0f;
            ego_cam_set_screen_offset(cam, &vector);
        }

        id = MsGetBattleList(16, &count);
        for (i = 0; i < count; i++, id++) {
            if (*id != D_01B00B90 && *id != D_01B00B84 && *id != 0xFF) {
                MsSetChrVisible(*id, 0);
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
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        ego_cam_set_target_goal(cam, &position);
        ego_cam_set_target_damp(cam, 0.985f);
        egd_blur_init(picture, &D_01B00FB0);
        picture->w24 = 0;
        picture->scale = 1.0f;
        picture->alpha = 0;
        work->stateFrames = 0;
        work->state++;
        break;

    case 152:
        picture->alpha = (float)(70 - work->stateFrames) / 70.0f * 110.0f;
        if (picture->alpha == 0) {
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
            ego_flash_init(flash, &D_01B00FB0);
            flash->current.r = flash->current.g = flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 255.0f;
            flash->target.a = 0.0f;
            ego_flash_start_fade_and_detach(flash, 1.0f / 30.0f, 1);
            position.x = -45.0f;
            position.y = -30.0f;
            position.z = -43.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
            ego_cam_set_target_goal(cam, &position);
            ego_cam_set_target_damp(cam, 0.0f);
            work->state = 200;
        }
        break;

    case 162:
        break;

    /* A turn or an offset has three parts. In the states 200, 411, 700 and 900 only x and y of some of them are set, z
     * keeps an earlier value of the stack. */
    case 200:
        ego_ivec_init(eyeAngles, &D_01B00F90);
        eyeAngles->v.x = 0;
        eyeAngles->v.y = 0x6000;
        eyeAngles->v.z = 0;
        ego_vec_init(eye, &D_01B00F90);
        eye->v.x = 0.0f;
        eye->v.y = 0.0f;
        eye->v.z = 0.0f;
        eye->v.w = 1.0f;
        ego_std_mat_init(eyeMat, &D_01B00F90, casterMat, eye, eyeAngles, &D_01B00CD0);
        eyeMat->order = 2;
        ego_rt_pos2_init(focus, &D_01B00F90, eyeMat);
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
        ego_blur_init(blur, &D_01B00FB0, &D_01B00CA0, &D_01B00D30);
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
        position.x = -200.0f;
        position.y = -20.0f;
        rate.x = 0.0f;
        rate.y = 0.0f;
        ego_cam_start_screen_offset(cam, &position, &rate, 0);
        turn.x = 0;
        position.x = 0.0f;
        turn.y = 0;
        position.y = 0.0f;
        turn.z = 0x2000;
        position.z = 0.0f;
        ego_cam_start_orbit(cam, &turn, &position, CAM_ORBIT_CHANGE);
        picture->alpha = 0;
        picture->scale = 1.0f;
        ego_cam_set_flag(cam, 0, 1);
        ego_cam_set_flag(cam, 1, 0);
        ((CameraSources *)cam)->flags &= ~8;
        position.x = 30.0f;
        position.y = -9.0f;
        position.z = -25.0f;
        position.w = 0.0f;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        sceVu0AddVector(&position, &D_01B04C80[0].node.v, &position);
        ego_cam_set_target_goal(cam, &position);
        ego_cam_set_target_damp(cam, 0.0f);
        ego_cam_set_target_src(cam, 0);
        ego_cam_set_eye_src(cam, 0);
        position.x = 0.0f;
        position.y = 2.5f;
        position.z = 0.0f;
        position.w = 0.0f;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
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
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        sceVu0AddVector(&position, &D_01B04C80[0].node.v, &position);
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
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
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
        ((CameraSources *)cam)->flags &= ~8;
        ego_cam_set_eye_src(cam, 0);
        sceVu0ApplyMatrix(&position, casterMat->mA0, D_01B04C80[0].translation);
        ego_cam_set_eye_damp(cam, 0.0f);
        ego_cam_set_eye(cam, &position);
        sceVu0CopyVector(&eye->v, D_01B04C80[0].translation);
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
        SceneTranslation *start = &D_01B04C80[0];

        sceVu0CopyVector(&position, start->translation);
        position.z += 2.0f;
        position.y -= work->speed;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        ego_cam_set_eye(cam, &position);
        break;
    }

    case 800:
        work->state = 801;
        break;

    case 801:
        break;

    case 900:
        ego_blur_init(blur, &D_01B00FB0, &D_01B00CA0, &D_01B00D30);
        blur->fade.currentColor[0] = blur->fade.currentColor[1] = blur->fade.currentColor[2] = 128.0f;
        blur->fade.currentColor[3] = 0.0f;
        blur->fade.targetColor[0] = blur->fade.targetColor[1] = blur->fade.targetColor[2] = 128.0f;
        blur->fade.currentScalar = 1.0f;
        blur->fade.targetScalar = 1.0f;
        blur->fade.targetColor[3] = 0.0f;
        ego_blur_start_fade(blur, 0, 1.0f, 1.0f);
        position.x = -2.0f;
        position.y = -20.0f;
        position.z = -70.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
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
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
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
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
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
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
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
        egd_blur_detach(picture);
        ego_node_detach(&cam->node);
        ego_cam_free(cam);
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->totalFrames++;
}
