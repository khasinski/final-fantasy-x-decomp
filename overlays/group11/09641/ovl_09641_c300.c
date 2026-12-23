/* Group 11 effect 09641 (Aerospark under water): the target, the hits of the sparks, their light and sound. */
#include "../../ego_camera.h"
#include "../../ego_objects.h"
#include "ovl_resident.h"

typedef struct SceneWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames;            /* 0x28 */
    s32 stateFrames;            /* 0x2C */
} SceneWork;

/* The work of aerospark_uw_camera_task, see ovl_09641_b828.c. */
typedef struct CameraWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
} CameraWork;

extern struct Oef2Hdr *D_01B00960;  /* resources of the effect */
extern int D_01B00B78[];        /* bones that are hit */
extern int D_01B00B84;          /* target */
extern EgoVec D_01B00CA0;       /* position 0 */
extern EgoVec D_01B00CD0;       /* scale 1 */
extern EgoIVec D_01B00D00;      /* rotation 0 */
extern EgoStdMat D_01B00D30;    /* world */
extern EgoNode D_01B00F70;      /* parent of the positions, matrices and sounds */
extern EgoNode D_01B00FB0;      /* parent of the blur and the particles */
extern BlurNode D_01B04330;
extern EgoBoneMat D_01B04810;
extern ModelLight D_01B04970;
extern EgoChr D_01B04AF0[];     /* caster, target */
extern SceneTranslation D_01B04C80[];
extern EgoVec D_01B04DF0;
extern EgoVec D_01B04EB0[];
extern EgoIVec D_01B05120[];
extern EgoStdMat D_01B05210[];
extern EgoNdPart D_01B061D0[];
extern EgoSe D_01B0AB50[];
extern CameraWork D_01B0ACA8;
extern struct HeapMgr D_01B1A040;
extern EgoPartRes *D_01B1A06C;

extern void op_et_bindeff(Chr *);
extern void Ch_MotionSetHokan(Chr *, int);
extern void EgoChr_set_pos(void *);
extern void EgoChr_set_hide(void *);
extern void EgoChr_set_draw_en_effect(void *);
extern void EgoChr_play_motion(void *);

static __inline__ void ego_chr_set_pos(EgoChr *chr, EgoFloat4 *position)
{
    struct { EgoChr *chr; EgoFloat4 *position; } m;
    m.chr = chr;
    m.position = position;
    EgoChr_set_pos(&m);
}

static __inline__ void ego_chr_set_hide(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide(&m);
}

static __inline__ void ego_chr_set_draw_en_effect(EgoChr *chr, int off)
{
    struct { EgoChr *chr; int off; } m;     /* the library passes off == 0 to Ch_DrawEnEffect */
    m.chr = chr;
    m.off = off;
    EgoChr_set_draw_en_effect(&m);
}

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion(&m);
}

void aerospark_uw_scene_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];        /* not used */
    EgoFloat4 position;
    EgoFloat4 vector;           /* not used */
    s32 i;
    EgoChr *caster = &D_01B04AF0[0];
    EgoChr *target = &D_01B04AF0[1];
    EgoStdMat *casterMat = &D_01B05210[3];
    SceneTranslation *focus = &D_01B04C80[1];
    EgoIVec *targetAngles = &D_01B05120[3];
    SceneWork *work = call->context;
    BlurNode *blur = &D_01B04330;

loop:
    switch (work->state) {
    case 0:
        ego_rt_pos2_init(&D_01B04C80[0], &D_01B00F70, casterMat);
        D_01B04C80[0].translation[0] = 0.0f;
        D_01B04C80[0].translation[1] = -50.0f;
        D_01B04C80[0].translation[2] = 70.0f;
        work->stateFrames = 0;
        work->state++;
        break;
    case 1:
        if (work->stateFrames >= 2) {
            work->state = 90;
        }
        break;
    case 90:
        TkSetVibrateStream(7, 2, op_oef2_a_get(D_01B00960, 5, 0));
        {
            EgoVec *targetPosition = &D_01B04EB0[4];
            EgoIVec *angles = &D_01B05120[3];
            EgoVec *scale = &D_01B04EB0[5];
            EgoStdMat *mat = &D_01B05210[4];
            SceneTranslation *start = &D_01B04C80[0];
            EgoFloat4 unused;

            ego_vec_init(targetPosition, &D_01B00F70);
            targetPosition->v.x = start->translation[0];
            targetPosition->v.y = start->translation[1] + 5.0f;
            targetPosition->v.z = start->translation[2] + 45.0f;
            targetPosition->v.w = 1.0f;
            ego_ivec_init(angles, &D_01B00F70);
            angles->v.x = -0x1800;
            angles->v.y = 0;
            angles->v.z = 0;
            ego_vec_init(scale, &D_01B00F70);
            ego_std_mat_init(mat, &D_01B00F70, casterMat, targetPosition, angles, scale);

            ego_chr_init(target, &D_01B00F70, D_01B00B84, 0);
            ego_chr_set_org_mtx(target, mat);
            ego_chr_play_motion(target, 176);
            ego_chr_get_scale(target, &scale->v);
            ego_chr_set_hide(target, 0);
            ego_chr_set_draw_en_effect(target, 1);
            op_et_bindeff(target->chr);
        }
        {
            EgoBoneMat *boneMat = &D_01B04810;

            ego_bone_mat_init(boneMat, &D_01B00F70, &D_01B00CA0, &D_01B00D00, &D_01B00CD0);
            /* DEBT(TYPE): retail loads chr before it stores bone, as if both had one type; the union does that. */
            ((P5Val *)&boneMat->bone)->i = 114;
            boneMat->chr = target->chr;
            ego_rt_pos2_init(focus, &D_01B00F70, &boneMat->base);
            focus->translation[0] = 0.5f;
            focus->translation[1] = 5.0f;
            focus->translation[2] = 0.0f;
            ego_se_init(&D_01B0AB50[0], &D_01B00F70, &D_01B04810.base, &D_01B00CA0, D_01B00960, 1);
            ego_se_start(&D_01B0AB50[0], 0);
        }
        ego_blur_init(blur, &D_01B00FB0, &D_01B00CA0, &D_01B00D30);
        blur->fade.currentColor[0] = blur->fade.currentColor[1] = blur->fade.currentColor[2] = 128.0f;
        blur->fade.currentColor[3] = 0.0f;
        blur->fade.targetColor[0] = blur->fade.targetColor[1] = blur->fade.targetColor[2] = 128.0f;
        blur->fade.targetColor[3] = 0.0f;
        blur->fade.currentScalar = 1.0f;
        blur->fade.targetScalar = 1.0f;
        ego_blur_start_fade(blur, 0, 1.0f, 1.0f);
        work->state++;
        break;
    case 91: {
        EgoVec *targetPosition = &D_01B04EB0[4];

        targetPosition->v.x = -10.0f;
        targetPosition->v.y = 0.0f;
        targetPosition->v.z = -60.0f;
        targetPosition->v.w = 1.0f;
        targetAngles->v.x = 0;
        MsEffectSetMotion(D_01B00B84, 179);
        Ch_MotionSetHokan(target->chr, 0);
        work->stateFrames = 0;
        work->state++;
        break;
    }
    case 92:
        if (work->stateFrames >= 32) {
            EgoVec *scale = &D_01B04EB0[3];

            ego_vec_init(scale, &D_01B00F70);
            scale->v.x = scale->v.y = scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            for (i = 0; i < 2; i++) {
                EgoVec *spark = &D_01B04EB0[7 + i];
                EgoStdMat *mat = &D_01B05210[8 + i];
                EgoNdPart *part = &D_01B061D0[5 + i];

                ego_vec_init(spark, &D_01B00F70);
                ego_chr_get_bone_pos(target, D_01B00B78[i], &spark->v);
                spark->v.w = 1.0f;
                ego_std_mat_init(mat, &D_01B00F70, &D_01B00D30, spark, &D_01B00D00, scale);
                mat->order = 1;
                ego_part_init(part, &D_01B00FB0, mat, D_01B1A06C, &D_01B1A040, 5);
            }
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 93:
        if (work->stateFrames >= 50) {
            blur->fade.currentColor[3] = 0.0f;
            blur->fade.targetColor[3] = 80.0f;
            blur->fade.currentScalar = 1.0f;
            blur->fade.targetScalar = 0.95f;
            blur->position = &focus->node;
            ego_blur_start_fade(blur, 0, 1.0f / 45.0f, 1.0f);
            work->state++;
        }
        break;
    case 94:
        if (work->stateFrames >= 53) {
            EgoVec *scale = &D_01B04DF0;
            EgoStdMat *mat = &D_01B05210[0];

            ego_vec_init(scale, &D_01B00F70);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.35f * 0.35f;
            ego_std_mat_init(mat, &D_01B00F70, &D_01B00D30, &focus->node, &D_01B00D00, scale);
            focus->translation[1] = 2.5f;
            ego_se_init(&D_01B0AB50[5], &D_01B00F70, mat, &D_01B00CA0, D_01B00960, 2);
            ego_se_start(&D_01B0AB50[5], 0);
            work->state++;
        }
        break;
    case 95:
        if (work->stateFrames >= 60) {
            EgoStdMat *mat = &D_01B05210[0];

            ego_part_init(&D_01B061D0[0], &D_01B00FB0, mat, D_01B1A06C, &D_01B1A040, 8);
            ego_se_init(&D_01B0AB50[4], &D_01B00F70, mat, &D_01B00CA0, D_01B00960, 0);
            ego_se_start(&D_01B0AB50[4], 0);
            work->state++;
        }
        break;
    case 96:
        if (work->stateFrames >= 100) {
            D_01B04970.factors[0] = D_01B04970.factors[1] = D_01B04970.factors[2] = D_01B04970.factors[3] = 1.0f;
            D_01B04970.color[0] = D_01B04970.color[1] = D_01B04970.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&D_01B04970, 0, 0.05f, 1.0f);
            work->state++;
        }
        break;
    case 97:
        if (work->stateFrames >= 125) {
            work->state = 10000;
            goto loop; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000:
        work->state = 10001;
        work->stateFrames = 0;
        /* fallthrough */
    case 10001:
        D_01B0ACA8.state = 10000;
        work->state++;
        break;
    case 10002:
        ego_node_detach(&blur->node);
        ego_part_free(&D_01B061D0[0]);
        ego_part_stop(&D_01B061D0[0]);
        ego_chr_get_btl_pos(caster, &position);
        ego_chr_set_pos(caster, &position);
        ego_chr_detach(caster);
        ego_chr_restore(caster);
        ego_chr_get_btl_pos(target, &position);
        ego_chr_set_pos(target, &position);
        target->i6C = 0;
        ego_chr_detach(target);
        ego_chr_restore(target);
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->totalFrames++;
}
