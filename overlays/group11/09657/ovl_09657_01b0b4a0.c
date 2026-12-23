#include "ffx/oef2.h"
#include "controller.h"
#include "ego_objects.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames;            /* 0x28 */
    s32 stateFrames;            /* 0x2C */
    EgoFloat4 chrPos;           /* 0x30 position to restore */
    EgoFloat4 groupCenter;      /* 0x40 the same of the target group */
} ThorsHammerScene;

/* Lightning along the arcs. */
typedef struct {
    EgoTask task;
    u32 state;
} ShortArcs;

struct Pool;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];               /* bones of the hands */
extern ParticlePathTiming D_01B00860;
extern ParticlePathTiming D_01B008B0;
extern s32 D_01B00908;                  /* battle id of the caster */
extern u8 D_01B00918;
extern EgoVec D_01B00A30;               /* origin */
extern EgoStdMat D_01B00AC0;            /* world */
extern EgoNode D_01B00D40;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290[2];
extern EgoBoneMat D_01B06BF0;
extern BlurNode D_01B06E50;
extern ColorTransition D_01B06F50;
extern EgoChr D_01B07010;
extern SceneTranslation D_01B07150;
extern SceneTranslation D_01B071A0;
extern EgoVec D_01B07290[10];           /* positions and scales */
extern EgoIVec D_01B07770[2];
extern EgoStdMat D_01B077D0[8];
extern EgoNdPart D_01B08CD0[6];
extern EgoSe D_01B09B40[3];
extern ShortArcs D_01B09C20;
extern struct HeapMgr D_01B1B400;
extern EgoPartRes *D_01B1B42C;

extern int MsSetChrPos(int, EgoFloat4 *);
extern void MsEffectEndMotion(s32, s32);
extern int MsGetSummonerNum(int);

extern void thors_hammer_short_arcs_start(ShortArcs *, ParticleNode *, ParticleNode *, LinkedEffectNode *,
                                          LinkedEffectNode *, ParticleTracker *);

void thors_hammer_uw_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused[5]; /* DEBT(PADDING): 80 bytes of the stack, nothing uses them */
    EgoStdMat *impactMat = &D_01B077D0[5];
    EgoVec *chargeScale = &D_01B07290[0];
    BlurNode *blur = &D_01B06E50;
    TargetGroup *targets = &D_01B05450;
    struct Pool *pool = &D_01B00D80;
    EgoVec *leftPos = &D_01B07290[5];
    EgoNdPart *impactPart = &D_01B08CD0[5];
    EgoVec *handScale = &D_01B07290[7];
    ThorsHammerScene *w = call->context;
    EgoVec *burstScale = &D_01B07290[3];
    EgoVec *rightPos = &D_01B07290[6];
    EgoIVec *casterRot = &D_01B07770[0];
    EgoStdMat *chargeMat = &D_01B077D0[0];
    ColorTransition *flash = &D_01B06F50;
    EgoStdMat *leftMat = &D_01B077D0[3];
    EgoStdMat *rightMat = &D_01B077D0[4];
    EgoChr *summoner = &D_01B07010;
    EgoNdPart *chargePart = &D_01B08CD0[0];
    ParticleNode *arc = &D_01B05130;
    EgoVec *impactScale = &D_01B07290[8];
    EgoNdPart *burstPart = &D_01B08CD0[2];
    ParticleNode *thinArcs = &D_01B05190;
    struct Pool *thinPool = &D_01B01FE0;
    EgoVec *groupPos = &D_01B06E10;
    EgoNdPart *rightPart = &D_01B08CD0[4];
    ParticleTracker *head = &D_01B05290[0];
    EgoChr *caster = &D_01B070B0;
    ModelLight *light = &D_01B06D50;
    EgoStdMat *glowMat = &D_01B077D0[1];
    EgoVec *glowScale = &D_01B07290[1];
    EgoBoneMat *bone = &D_01B06BF0;
    EgoNdPart *leftPart = &D_01B08CD0[3];
    SceneTranslation *hammerPos = &D_01B07150;
    EgoStdMat *burstMat = &D_01B077D0[2];
    LinkedEffectNode *lastTarget = &D_01B051F0[1];
    EgoVec *burstPos = &D_01B07290[2];
    SceneTranslation *bonePoint = &D_01B071A0;
    ParticleTracker *cameraHead = &D_01B05290[1];
    LinkedEffectNode *firstTarget = &D_01B051F0[0];
    ParticlePathTiming *timing = &D_01B00860;
    ParticlePathTiming *thinTiming = &D_01B008B0;

retry:
    switch (w->state) {
    case 0:
        if (MsGetSummonerNum(D_01B00908) == 0xFF) {
            ego_chr_init(summoner, &D_01B00D00, 1, 0);
        } else {
            ego_chr_init(summoner, &D_01B00D00, MsGetSummonerNum(D_01B00908), 0);
        }
        {
            EgoFloat4 pos;
            EgoFloat4 offset;

            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            offset.w = 0.0f;
            MsGetChrPos(D_01B00918, &w->chrPos);
            sceVu0CopyVector(&w->groupCenter, &targets->center.v);
            if (MsGetBattleScene() == 0x01590000) {
                offset.z += 80.0f;
                sceVu0AddVector(&pos, &w->chrPos, &offset);
                MsSetChrPos(D_01B00918, &pos);
                sceVu0AddVector(&targets->center.v, &targets->center.v, &offset);
            }
        }
        w->state = 10;
        /* fallthrough */
    case 10:
        ego_bone_mat_init(bone, &D_01B00D20, &D_01B00A30, casterRot, &D_01B00A60);
        bone->chr = caster->chr;
        bone->bone = 114;
        ego_rt_pos2_init(hammerPos, &D_01B00D20, &bone->base);
        hammerPos->translation[0] = -0.25f;
        hammerPos->translation[1] = 4.0f;
        hammerPos->translation[2] = -0.1f;
        ego_th_tgt_init(firstTarget, &D_01B00D00, groupPos, 0);
        ego_th_tgt_init(lastTarget, &D_01B00D00, &bonePoint->node, firstTarget);
        KeThResHd_Init(pool, 1, 96);
        KeThResHd_Init(thinPool, 4, 64);
        ego_th_cst_init(arc, &D_01B00D40, lastTarget, &hammerPos->node, pool, timing, bone);
        ego_th_cst_init(thinArcs, &D_01B00D40, lastTarget, &hammerPos->node, thinPool, thinTiming, bone);
        ego_th_line_init(head, &D_01B00D40, arc);
        ego_th_line_init(cameraHead, &D_01B00D40, arc);
        thors_hammer_short_arcs_start(&D_01B09C20, arc, thinArcs, firstTarget, lastTarget, head);
        w->stateFrames = 0;
        w->state++;
        /* fallthrough */
    case 11:
        ego_vec_init(chargeScale, &D_01B00D00);
        chargeScale->v.x = 1.0f;
        chargeScale->v.y = 1.0f;
        chargeScale->v.z = 1.0f;
        chargeScale->v.w = 0.080000006f;
        ego_std_mat_init(chargeMat, &D_01B00D00, &D_01B00AC0, &hammerPos->node, casterRot, chargeScale);
        w->state++;
        /* fallthrough */
    case 12:
        ego_vec_init(handScale, &D_01B00D00);
        handScale->v.x = 1.0f;
        handScale->v.y = 1.0f;
        handScale->v.z = 1.0f;
        handScale->v.w = 0.05f;
        ego_vec_init(rightPos, &D_01B00D00);
        ego_chr_get_bone_pos(caster, D_01B00850[1], &rightPos->v);
        rightPos->v.w = 1.0f;
        ego_std_mat_init(rightMat, &D_01B00D00, &D_01B00AC0, rightPos, casterRot, handScale);
        w->state++;
        /* fallthrough */
    case 13:
        ego_vec_init(leftPos, &D_01B00D00);
        ego_chr_get_bone_pos(caster, D_01B00850[0], &leftPos->v);
        leftPos->v.w = 1.0f;
        ego_std_mat_init(leftMat, &D_01B00D00, &D_01B00AC0, leftPos, casterRot, handScale);
        w->state = 20;
        goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */

    case 20:
        w->stateFrames = 0;
        w->state = 21;
        /* fallthrough */
    case 21:
        w->state++;
        /* fallthrough */
    case 22:
        ego_vec_init(glowScale, &D_01B00D00);
        glowScale->v.x = 1.0f;
        glowScale->v.y = 1.0f;
        glowScale->v.z = 1.0f;
        glowScale->v.w = 0.03f;
        ego_std_mat_init(glowMat, &D_01B00D00, &D_01B00AC0, &hammerPos->node, casterRot, glowScale);
        w->stateFrames = 0;
        w->state++;
        /* fallthrough */
    case 23:
        w->state++;
        /* fallthrough */
    case 24:
        w->state = 30;
        goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */

    case 30:
        w->stateFrames = 0;
        w->state = 31;
        /* fallthrough */
    case 31:
        w->stateFrames = 0;
        w->state++;
        /* fallthrough */
    case 32:
        ego_flash_init(flash, &D_01B00D40);
        flash->current.r = flash->current.g = flash->current.b = 255.0f;
        flash->current.a = 128.0f;
        flash->target.r = flash->target.g = flash->target.b = 255.0f;
        flash->target.a = 0.0f;
        ego_vec_init(burstPos, &D_01B00D00);
        sceVu0CopyVector(&burstPos->v, &hammerPos->node.v);
        ego_vec_init(burstScale, &D_01B00D00);
        burstScale->v.x = 1.0f;
        burstScale->v.y = 1.0f;
        burstScale->v.z = 1.0f;
        burstScale->v.w = 0.048f;
        ego_std_mat_init(burstMat, &D_01B00D00, &D_01B00AC0, &hammerPos->node, casterRot, burstScale);
        ego_part_init(burstPart, &D_01B00D40, burstMat, D_01B1B42C, &D_01B1B400, 10);
        D_01B09C20.state = 10;
        handScale->v.x = 1.0f;
        handScale->v.y = 1.0f;
        handScale->v.z = 1.0f;
        handScale->v.w = 0.4f;
        leftMat->n0 = &hammerPos->node;
        w->stateFrames = 0;
        w->state++;
        /* fallthrough */
    case 33:
        w->state = 40;
        goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */

    case 40:
        ego_vec_init(impactScale, &D_01B00D00);
        impactScale->v.x = 1.0f;
        impactScale->v.y = 1.0f;
        impactScale->v.z = 1.0f;
        impactScale->v.w = 0.12f;
        ego_std_mat_init(impactMat, &D_01B00D00, &D_01B00AC0, groupPos, casterRot, impactScale);
        ego_std_mat_visit(impactMat, 0xFF);
        ego_part_init(impactPart, &D_01B00D40, impactMat, D_01B1B42C, &D_01B1B400, 3);
        D_01B09BE8.state = 50;
        w->stateFrames = 0;
        w->state++;
        /* fallthrough */
    case 41:
        w->state++;
        /* fallthrough */
    case 42:
        w->state++;
        /* fallthrough */
    case 43:
        w->stateFrames = 0;
        w->state++;
        /* fallthrough */
    case 44:
        w->state = 50;
        goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */

    case 50:
        w->state = 51;
        /* fallthrough */
    case 51:
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00848, 5, 0));
        chargeScale->v.x = 1.0f;
        chargeScale->v.y = 1.0f;
        chargeScale->v.z = 1.0f;
        chargeScale->v.w = 0.0385f;
        ego_part_init(chargePart, &D_01B00D40, chargeMat, D_01B1B42C, &D_01B1B400, 4);
        ego_se_init(&D_01B09B40[0], &D_01B00D00, &D_01B00AC0, &hammerPos->node, D_01B00848, 2);
        ego_se_start(&D_01B09B40[0], 0);
        w->stateFrames = 0;
        w->state++;
        break;
    case 52:
        if (burstScale->v.w > 0.03f) {
            burstScale->v.w -= 0.001f;
        }
        if (w->stateFrames >= 67) {
            D_01B09BE8.state = 60;
            D_01B09C20.state = 30;
            D_01B09C68.state = 400;
            handScale->v.x = 1.0f;
            handScale->v.y = 1.0f;
            handScale->v.z = 1.0f;
            handScale->v.w = 0.044999998f;
            rightMat->n0 = (EgoVec *)head;
            ego_part_stop(rightPart);
            ego_part_init(rightPart, &D_01B00D40, rightMat, D_01B1B42C, &D_01B1B400, 6);
            ego_se_init(&D_01B09B40[2], &D_01B00D00, &D_01B00AC0, (EgoVec *)head, D_01B00848, 5);
            ego_se_start(&D_01B09B40[2], 0);
            w->state++;
        }
        break;
    case 53:
        if (head->flags & 1) {
            ego_part_free(rightPart);
            ego_part_stop(rightPart);
            ego_std_mat_detach(rightMat);
            ego_std_mat_free(rightMat);
            w->state = 60;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;

    case 60:
        w->state = 61;
        /* fallthrough */
    case 61:
        handScale->v.x = 1.0f;
        handScale->v.y = 1.0f;
        handScale->v.z = 1.0f;
        handScale->v.w = 0.28f;
        sceVu0CopyVector(&leftPos->v, head->position);
        leftMat->n0 = leftPos;
        ego_part_stop(leftPart);
        ego_part_init(leftPart, &D_01B00D40, leftMat, D_01B1B42C, &D_01B1B400, 0);
        ego_se_init(&D_01B09B40[1], &D_01B00D00, leftMat, &D_01B00A30, D_01B00848, 3);
        ego_se_start(&D_01B09B40[1], 0);
        w->stateFrames = 0;
        w->state++;
        break;
    case 62:
        if (w->stateFrames >= 8) {
            ego_blur_init(blur, &D_01B00D40, leftPos, &D_01B00AC0);
            initBlurFade(blur);
            ego_blur_start_fade(blur, 0, 1.0f / 29.0f, 1.0f / 29.0f);
            w->stateFrames = 0;
            w->state++;
        }
        /* fallthrough */
    case 63:
        if (w->stateFrames >= 30) {
            flash->current.r = flash->current.g = flash->current.b = 255.0f;
            flash->current.a = 0.0f;
            flash->target.r = flash->target.g = flash->target.b = 255.0f;
            flash->target.a = 128.0f;
            ego_flash_start_fade_and_detach(flash, 1.0f / 30.0f, 1);
            w->state++;
        }
        break;
    case 64:
        if (w->stateFrames >= 58) {
            MsSetChrPos(D_01B00918, &w->chrPos);
            sceVu0CopyVector(&targets->center.v, &w->groupCenter);
            ego_part_free(burstPart);
            ego_part_stop(burstPart);
            w->state = 70;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;

    case 70:
        MsEffectEndMotion(caster->id, 0);
        D_01B09C68.state = 700;
        w->stateFrames = 0;
        w->state++;
        break;
    case 71:
        if (w->stateFrames > 0) {
            ego_node_detach(&blur->node);
            ego_node_free(&blur->node);
            ego_part_free(impactPart);
            ego_part_stop(impactPart);
            ego_part_free(leftPart);
            ego_part_stop(leftPart);
            ego_th_line_detach(head);
            ego_th_line_free(head);
            ego_th_line_detach(cameraHead);
            ego_th_line_free(cameraHead);
            ego_th_cst_detach(arc);
            ego_th_cst_free(arc);
            ego_th_cst_detach(thinArcs);
            ego_th_cst_free(thinArcs);
            ego_th_tgt_detach(firstTarget);
            ego_th_tgt_free(firstTarget);
            ego_th_tgt_detach(lastTarget);
            ego_th_tgt_free(lastTarget);
            w->state++;
        }
        break;
    case 72:
        if (w->stateFrames >= 2) {
            flash->current.r = flash->current.g = flash->current.b = 255.0f;
            flash->current.a = 128.0f;
            flash->target.r = flash->target.g = flash->target.b = 255.0f;
            flash->target.a = 0.0f;
            ego_flash_start_fade_and_detach(flash, 0.1f, 1);
            MsSetDamage(D_01B00908, -5, 0);
            light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = 1.0f;
            light->color[0] = light->color[1] = light->color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(light, 0, 0.02f, 1.0f);
            w->state++;
        }
        break;
    case 73:
        if (w->stateFrames >= 50) {
            w->state = 10000;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;

    case 10000:
        D_01B09BE8.state = 10000;
        D_01B09C20.state = 10000;
        D_01B09C68.state = 10000;
        ego_chr_detach(summoner);
        ego_chr_restore(summoner);
        ego_task_unlink(call->task);
        break;
    }

    w->stateFrames++;
    w->totalFrames++;
}
