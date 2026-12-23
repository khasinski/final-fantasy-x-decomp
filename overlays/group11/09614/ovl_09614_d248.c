/* Group 11 effect 09614 (summon of Dark Ixion): the target, the particles, their sounds, blur, flash and light. */
#include "../../ego_scene_calls.h"
#include "../../directional_sprite_emitter.h"
#include "ovl_resident.h"

typedef struct SceneWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speedZ;               /* 0x1C of the target */
    float speedY;               /* 0x20 */
    u8 pad24[4];
    s32 totalFrames;            /* 0x28 */
    s32 stateFrames;            /* 0x2C */
} SceneWork;

/* The work of dark_ixion_summon_camera_task, see ovl_09614_b6f8.c. */
typedef struct CameraWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
    s32 angularStep;            /* 0x3C */
} CameraWork;

/* Draws the characters while the scene runs. */
typedef struct EgoChrDraw {
    EgoNode node;
    int w1C;
} EgoChrDraw;

extern struct Oef2Hdr *D_01B00960;  /* resources of the effect */
extern PartCallback D_01B009C0[];
extern int D_01B00B78[];        /* bones that are hit */
extern int D_01B00B84;          /* target */
extern u8 D_01B00B90;           /* caster */
extern EgoVec D_01B00CA0;       /* position 0 */
extern EgoVec D_01B00CD0;       /* scale 1 */
extern EgoIVec D_01B00D00;      /* rotation 0 */
extern EgoStdMat D_01B00D30;    /* world */
extern u8 D_01B00F6C;           /* mark of the current pass */
extern EgoNode D_01B00F70;      /* parent of the positions, matrices and sounds */
extern EgoNode D_01B00FB0;      /* parent of the light, blur, flash and particles */
extern BlurNode D_01B042B0;
extern EgoChrDraw D_01B044F0;
extern EgoBoneMat D_01B04810;
extern ModelLight D_01B04970;
extern ColorTransition D_01B04A30;
extern EgoChr D_01B04AF0[];     /* caster, target */
extern SceneTranslation D_01B04C80[];
extern EgoVec D_01B04DC0[];
extern EgoIVec D_01B05120[];
extern EgoStdMat D_01B05210[];
extern EgoNdPart D_01B061D0[];
extern EgoAncBldDirectional D_01B06AD0;
extern EgoSe D_01B0AB50[];
extern CameraWork D_01B0ACA8;
extern struct HeapMgr D_01B1D5C0;
extern EgoPartRes *D_01B1D5EC;

extern void op_et_bindeff(Chr *);
extern int op_oef2_tex_clut_cue_check(int);
extern void Ch_MotionSetHokan(Chr *, int);
extern int MsEffectCheckMotion(int);
extern void EgdBlur2_free(void *);      /* empty in retail, name from its use only */
extern void EgoAncBld_init_directional(void *);
extern void EgoChr_get_center_pos(void *);
extern void EgoChr_set_gravity(void *);
extern void EgoChrDraw_detach(void *);
extern void EgoChrDraw_free(void *);    /* empty in retail, name from its use only */
extern void EgoChrDraw_init_simple(void *);
extern void EgoFlash_start_fade(void *);
extern void EgoNdPart_set_active(void *);
extern void EgoThTgt_clear_active(void *);

static __inline__ void ego_blur_clear_active(BlurNode *blur)
{
    BlurNode *m = blur;
    EgoThTgt_clear_active(&m);
}

static __inline__ void ego_blur_free(BlurNode *blur)
{
    BlurNode *m = blur;
    EgdBlur2_free(&m);
}

static __inline__ void ego_flash_start_fade(ColorTransition *flash, float rate, int repetitions)
{
    struct { ColorTransition *flash; float rate; int repetitions; } m;
    m.flash = flash;
    m.rate = rate;
    m.repetitions = repetitions;
    EgoFlash_start_fade(&m);
}

/* Sprites that leave `origin` along `velocity`. The library replaces storage, capacity and stride by its own. */
static __inline__ void ego_anc_bld_init_directional(EgoAncBldDirectional *sprites, EgoNode *parent,
                                                    SpriteParticle *storage, u16 capacity, u16 stride,
                                                    EgoFloat4 *origin, EgoFloat4 *velocity)
{
    EgoAncBldDirectionalInit m;
    m.object = sprites;
    m.parent = parent;
    m.storage = storage;
    m.capacity = capacity;
    m.stride = stride;
    m.origin = origin;
    m.velocity = velocity;
    EgoAncBld_init_directional(&m);
}

static __inline__ void ego_chr_get_center_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos(&m);
}

static __inline__ void ego_chr_set_gravity(EgoChr *chr, int gravity)
{
    struct { EgoChr *chr; int gravity; } m;
    m.chr = chr;
    m.gravity = gravity;
    EgoChr_set_gravity(&m);
}

static __inline__ void ego_chr_draw_init_simple(EgoChrDraw *draw, EgoNode *parent, int w1C)
{
    struct { EgoChrDraw *draw; EgoNode *parent; int w1C; } m;
    m.draw = draw;
    m.parent = parent;
    m.w1C = w1C;
    EgoChrDraw_init_simple(&m);
}

static __inline__ void ego_chr_draw_detach(EgoChrDraw *draw)
{
    EgoChrDraw *m = draw;
    EgoChrDraw_detach(&m);
}

static __inline__ void ego_chr_draw_free(EgoChrDraw *draw)
{
    EgoChrDraw *m = draw;
    EgoChrDraw_free(&m);
}

static __inline__ void ego_part_set_active(EgoNdPart *part, int active)
{
    EgoPartControl m;
    m.obj = part;
    m.val = active;
    EgoNdPart_set_active(&m);
}

/* As ego_part_set_delay of ego_init.h, but here retail stores the value first. */
static __inline__ void ego_part_delay(EgoNdPart *part, int delay)
{
    EgoPartControl m;
    m.val = delay;
    m.obj = part;
    EgoNdPart_set_delay(&m);
}

void dark_ixion_summon_scene_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];
    EgoFloat4 position;
    EgoFloat4 vector;           /* not used */
    s32 i;
    SceneWork *work = call->context;
    EgoNdPart *casterPart = &D_01B061D0[1];
    EgoChr *target = &D_01B04AF0[1];
    EgoChrDraw *chrDraw = &D_01B044F0;
    EgoVec *groundPosition = &D_01B04DC0[9];
    EgoChr *caster = &D_01B04AF0[0];
    EgoIVec *targetAngles = &D_01B05120[3];
    EgoNdPart *targetPart = &D_01B061D0[7];
    EgoStdMat *casterMat = &D_01B05210[3];
    SceneTranslation *focus = &D_01B04C80[1];
    EgoNdPart *trailPart = &D_01B061D0[3];
    ColorTransition *flash = &D_01B04A30;
    EgoIVec *casterAngles = &D_01B05120[0];
    EgoStdMat *partMat = &D_01B05210[0];

loop:
    switch (work->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00960, 5, 0));
        ego_rt_pos2_init(&D_01B04C80[0], &D_01B00F70, casterMat);
        D_01B04C80[0].translation[0] = 0.0f;
        D_01B04C80[0].translation[1] = -50.0f;
        D_01B04C80[0].translation[2] = 70.0f;
        {
            EgoFloat4 unused;

            ego_se_init(&D_01B0AB50[0], &D_01B00F70, &D_01B00D30, &D_01B00CA0, D_01B00960, 0);
        }
        D_01B0AB50[0].flags |= 6;
        ego_se_start(&D_01B0AB50[0], 0);
        ego_bg_val_init(&D_01B04970, &D_01B00FB0);
        work->state = 10;
        /* fallthrough */
    case 10:
        D_01B04970.factors[0] = D_01B04970.factors[1] = D_01B04970.factors[2] = D_01B04970.factors[3] = 0.5f;
        D_01B04970.color[0] = D_01B04970.color[1] = D_01B04970.color[2] = 0.5f;
        ego_bg_val_start_fade(&D_01B04970, 0, 0.02f);
        work->state++;
        break;
    case 11:
        work->stateFrames = 0;
        work->state = 12;
        break;
    case 12:
        if (work->stateFrames >= 10) {
            {
                EgoVec *targetPosition = &D_01B04DC0[9];
                EgoVec *scale = &D_01B04DC0[10];
                EgoIVec *angles = &D_01B05120[3];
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
                ego_chr_set_draw_situation(target, 0xFF);
                ego_chr_set_draw_en_effect(target, 0);
                ego_chr_get_scale(target, &scale->v);
            }
            {
                EgoVec *center = &D_01B04DC0[0];
                EgoVec *scale = &D_01B04DC0[1];
                EgoNdPart *part = &D_01B061D0[0];

                ego_vec_init(center, &D_01B00F70);
                ego_chr_get_center_pos(caster, &center->v);
                center->v.y -= 5.0f;
                center->v.w = 1.0f;
                position.x = 0.0f;
                position.y = 0.0f;
                position.z = 0.0f;
                position.w = 1.0f;
                sceVu0CopyMatrix(matrix, casterMat->mA0);
                sceVu0CopyVector(&matrix[3], &D_01B00CA0.v);
                sceVu0ApplyMatrix(&position, matrix, &position);
                center->v.x += position.x;
                center->v.z += position.z;
                ego_vec_init(scale, &D_01B00F70);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = 0.175f;
                ego_std_mat_init(partMat, &D_01B00F70, &D_01B00D30, center, casterAngles, scale);
                partMat->order = 1;
                ego_part_init(part, &D_01B00FB0, partMat, D_01B1D5EC, &D_01B1D5C0, 0);
            }
            work->stateFrames = 0;
            work->state = 30;
        }
        break;
    case 30:
        if (work->stateFrames >= 80) {
            EgoVec *casterPosition = &D_01B04DC0[2];
            EgoVec *scale = &D_01B04DC0[3];
            EgoStdMat *mat = &D_01B05210[1];
            EgoNdPart *part = &D_01B061D0[1];

            D_01B0ACA8.state = 160;
            ego_vec_init(casterPosition, &D_01B00F70);
            ego_chr_get_pos(caster, &casterPosition->v);
            casterPosition->v.y -= 3.0f;
            casterPosition->v.w = 1.0f;
            ego_vec_init(scale, &D_01B00F70);
            scale->v.x = scale->v.y = scale->v.z = 1.0f;
            scale->v.w = 0.35f;
            ego_std_mat_init(mat, &D_01B00F70, &D_01B00D30, casterPosition, casterAngles, scale);
            mat->order = 1;
            ego_part_init(part, &D_01B00FB0, mat, D_01B1D5EC, &D_01B1D5C0, 1);
            ego_se_init(&D_01B0AB50[1], &D_01B00F70, mat, &D_01B00CA0, D_01B00960, 1);
            ego_se_start(&D_01B0AB50[1], 0);
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 31:
        if (work->stateFrames >= 80) {
            work->state = 32;
        }
        break;
    case 32:
        if (work->stateFrames >= 90) {
            EgoVec *center = &D_01B04DC0[0];
            BlurNode *blur = &D_01B042B0;

            ego_blur_init(blur, &D_01B00FB0, center, &D_01B00D30);
            initBlurFade(blur);
            ego_blur_start_fade(blur, 0, 0.05f, 0.05f);
            work->state = 60;
        }
        break;
    case 60:
        if (work->stateFrames >= 117) {
            ego_flash_init(flash, &D_01B00FB0);
            flash->current.r = flash->current.g = flash->current.b = 0.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 255.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade(flash, 0.125f, 1);
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 61:
        if (work->stateFrames >= 7) {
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
            }
            ego_chr_draw_init_simple(chrDraw, &D_01B00FB0, 255);
            {
                EgoVec *offset = &D_01B04DC0[6];
                EgoVec *scale = &D_01B04DC0[7];
                EgoNdPart *part = &D_01B061D0[3];
                EgoIVec *angles = &D_01B05120[1];
                EgoStdMat *mat = &D_01B05210[5];
                EgoStdMat *parentMat = &D_01B05210[1];
                EgoNdPart *lastPart = &D_01B061D0[8];

                ego_vec_init(offset, &D_01B00F70);
                offset->v.x = 0.0f;
                offset->v.y = 0.0f;
                offset->v.z = 5.0f;
                offset->v.w = 1.0f;
                ego_ivec_init(angles, &D_01B00F70);
                angles->v.x = 0x4000;
                angles->v.y = 0;
                angles->v.z = 0;
                ego_vec_init(scale, &D_01B00F70);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = 1.08f;
                ego_std_mat_init(mat, &D_01B00F70, parentMat, offset, angles, scale);
                mat->order = 1;
                ego_part_init(part, &D_01B00FB0, mat, D_01B1D5EC, &D_01B1D5C0, 7);
                part->partCallbacks = D_01B009C0;
                ego_part_delay(part, 33);
                parentMat->n0 = &D_01B04C80[0].node;
                parentMat->n1 = casterAngles;
                parentMat->n2->v.w = 0.126f;
                ego_std_mat_visit(parentMat, D_01B00F6C);
                ego_part_init(lastPart, &D_01B00FB0, parentMat, D_01B1D5EC, &D_01B1D5C0, 4);
            }
            D_01B0ACA8.state = 700;
            work->state++;
        }
        break;
    case 62:
        if (work->stateFrames >= 8) {
            flash->current.r = flash->current.g = flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 0.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade(flash, 0.05f, 1);
            ego_blur_clear_active(&D_01B042B0);
            {
                SceneTranslation *start = &D_01B04C80[0];

                ego_se_init(&D_01B0AB50[2], &D_01B00F70, &D_01B00D30, &start->node, D_01B00960, 2);
            }
            ego_se_start(&D_01B0AB50[2], 0);
            ego_part_free(&D_01B061D0[0]);
            work->stateFrames = 0;
            work->state = 50;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 50:
        work->state++;
        /* fallthrough */
    case 51:
        work->stateFrames = 0;
        work->state++;
        /* fallthrough */
    case 52:
        work->state = 40;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 40:
        if (op_oef2_tex_clut_cue_check(2) == 0) {
            work->state++;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 41:
        work->stateFrames = 0;
        work->state = 70;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 70:
        if (work->stateFrames >= 34) {
            op_et_bindeff(target->chr);
            work->state++;
        }
        break;
    case 71:
        ego_chr_set_hide(target, 0);
        ego_chr_set_draw_en_effect(target, 1);
        work->speedZ = 1.0f;
        work->speedY = 0.01f;
        work->state++;
        break;
    case 72:
        work->state++;
        /* fallthrough */
    case 73: {
        EgoVec *targetPosition = &D_01B04DC0[9];

        work->speedZ *= 0.95f;
        targetPosition->v.z -= work->speedZ;
        if (work->stateFrames >= 116) {
            work->stateFrames = 0;
            work->state = 100;
        }
        break;
    }
    case 20:
        ego_chr_play_motion(caster, 222);
        D_01B0ACA8.state = 170;
        work->stateFrames = 0;
        work->state++;
        break;
    case 21:
        if (work->stateFrames >= 2) {
            ego_part_set_active(casterPart, 0);
            ego_part_set_active(trailPart, 0);
            work->state++;
        }
        break;
    case 22:
        if (work->stateFrames >= 89) {
            D_01B0ACA8.state = 1000;
            work->state = 100;
        }
        break;
    case 100:
        D_01B0ACA8.state = 1000;
        work->stateFrames = 0;
        work->state++;
        break;
    case 101:
        if (work->stateFrames >= 1) {
            position.x = 0.0f;  /* retail does not set y */
            position.z = -50.0f;
            position.w = 1.0f;
            sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
            position.y -= 50.0f;
            ego_chr_set_gravity(caster, 0);
            ego_chr_set_pos(caster, &position);
            ego_part_set_active(casterPart, 1);
            ego_part_set_active(trailPart, 1);
            MsEffectSetMotion(D_01B00B84, 177);
            work->state++;
        }
        break;
    case 102:
        if (work->stateFrames >= 12) {
            SceneTranslation *start = &D_01B04C80[0];

            ego_anc_bld_init_directional(&D_01B06AD0, &D_01B00FB0, 0, 0, 0, &start->node.v, &casterMat->mA0[2]);
            D_01B06AD0.anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            D_01B06AD0.anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            flash->current.r = flash->current.g = flash->current.b = 180.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 0.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade_and_detach(flash, 1.0f / 30.0f, 1);
            ego_se_init(&D_01B0AB50[3], &D_01B00F70, &D_01B00D30, &start->node, D_01B00960, 3);
            ego_se_start(&D_01B0AB50[3], 0);
            work->state++;
        }
        break;
    case 103:
        if (work->stateFrames >= 12) {
            work->speedZ = 2.0f;
            work->speedY = -0.5f;
            work->stateFrames = 0;
            work->state = 104;
        }
        break;
    case 104: {
        EgoVec *targetPosition = &D_01B04DC0[9];

        targetPosition->v.y += work->speedY;
        targetPosition->v.z -= work->speedZ;
        if (work->stateFrames >= 30) {
            work->state = 90;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }
    case 80:
        ego_chr_get_ground_pos(caster, &groundPosition->v);
        D_01B0ACA8.state = 800;
        groundPosition->v.y -= 60.0f;
        groundPosition->v.z += 160.0f;
        targetAngles->v.x = 0;
        work->stateFrames = 0;
        work->state++;
        break;
    case 81:
        groundPosition->v.z -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            work->state = 90;
        }
        break;
    case 90:
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00960, 5, 0));
        D_01B0ACA8.state = 900;
        work->state++;
        break;
    case 91: {
        EgoVec *targetPosition;

        ego_part_free(casterPart);
        ego_part_stop(casterPart);
        ego_part_free(targetPart);
        ego_part_stop(targetPart);
        ego_part_free(&D_01B061D0[4]);
        ego_part_stop(&D_01B061D0[4]);
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 30.0f;
        position.w = 1.0f;
        sceVu0ApplyMatrix(&position, casterMat->mA0, &position);
        ego_chr_set_pos(caster, &position);
        Ch_MotionSetHokan(caster->chr, 0);
        targetPosition = &D_01B04DC0[9];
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
            EgoVec *scale = &D_01B04DC0[8];

            ego_vec_init(scale, &D_01B00F70);
            scale->v.x = scale->v.y = scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            for (i = 0; i < 2; i++) {
                EgoVec *spark = &D_01B04DC0[12 + i];
                EgoStdMat *mat = &D_01B05210[8 + i];
                EgoNdPart *part = &D_01B061D0[5 + i];

                ego_vec_init(spark, &D_01B00F70);
                ego_chr_get_bone_pos(target, D_01B00B78[i], &spark->v);
                spark->v.w = 1.0f;
                ego_std_mat_init(mat, &D_01B00F70, &D_01B00D30, spark, &D_01B00D00, scale);
                mat->order = 1;
                ego_part_init(part, &D_01B00FB0, mat, D_01B1D5EC, &D_01B1D5C0, 5);
            }
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 93:
        if (work->stateFrames >= 53) {
            EgoStdMat *mat = &D_01B05210[0];

            ego_se_init(&D_01B0AB50[5], &D_01B00F70, mat, &D_01B00CA0, D_01B00960, 5);
            ego_se_start(&D_01B0AB50[5], 0);
            work->state++;
        }
        break;
    case 94:
        if (work->stateFrames >= 60) {
            EgoNdPart *part = &D_01B061D0[0];
            EgoStdMat *mat = &D_01B05210[0];
            EgoVec *scale = &D_01B04DC0[1];

            mat->n0 = &focus->node;
            focus->translation[1] = 2.5f;
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.35f * 0.35f;
            ego_part_init(part, &D_01B00FB0, mat, D_01B1D5EC, &D_01B1D5C0, 8);
            ego_se_init(&D_01B0AB50[4], &D_01B00F70, mat, &D_01B00CA0, D_01B00960, 4);
            ego_se_start(&D_01B0AB50[4], 0);
            work->state++;
        }
        break;
    case 95:
        if (work->stateFrames >= 100) {
            D_01B04970.factors[0] = D_01B04970.factors[1] = D_01B04970.factors[2] = D_01B04970.factors[3] = 1.0f;
            D_01B04970.color[0] = D_01B04970.color[1] = D_01B04970.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&D_01B04970, 0, 0.05f, 1.0f);
            work->state++;
        }
        break;
    case 96:
        if (work->stateFrames >= 125) {
            work->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        ego_part_free(&D_01B061D0[0]);
        ego_part_stop(&D_01B061D0[0]);
        ego_chr_draw_detach(chrDraw);
        ego_chr_draw_free(chrDraw);
        ego_blur_detach(&D_01B042B0);
        ego_blur_free(&D_01B042B0);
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
