/* tu_089 0x150550-0x1508a0: low; unk_150550 (config/tu_map.tsv) */
/* Script functions 4001, 403a to 4046, 5000, 5002 and 5003 of the Atel scripts. The first group changes settings of
 * the scene and the player: water surface height, shadow direction, player control angle, fixed direction and diving;
 * 4041, 4042 and 4044 do nothing. The 50xx functions start a motion sequence on the character of the calling actor
 * and wait until its motion is over. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_event_assert.h"

int Native_403a_AccSetDrawChr(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_AccEnableBG(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_403b_FootSetMaterial(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Sg_IdSetEffectTable(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_403c_SetWaterLimit(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetWaterLimit(AtelPopStackFloat(a, ctx));
    return 0;
}

int Native_4001_SetSuimen(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    EE_PROTO(int (*)(), Sg_SetSuimen)(AtelPopStackFloat(a, ctx)); /* DEBT(CAST): called unprototyped in the original (float promoted to double) */
    return 0;
}

int Native_403d_SgMemSetFast(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_MemSetFast(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_403e_PlayerSetDirFix(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v1;

    v1 = AtelPopStackFloat(a, ctx);
    Sg_PlayerSetDirFix(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_403f_CameraGetYaw(void) {
    Sg_CameraYawStore();
    return 0;
}

int Native_4040_SetControlAngle(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_PlayerSetControlAngle(AtelPopStackFloat(a, ctx));
    return 0;
}

int Native_4041_Empty(void) {
    return 0;
}

int Native_4042_Empty(void) {
    return 0;
}

int Native_4043_SetShadowDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Ch_DrawSetShadowDir(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_4044_DropThree(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    AtelPopStackInteger(a, ctx);
    return 0;
}

int Native_4045_PlayerSetDiving(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_PlayerSetDiving(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_4046_SetShadowSemi(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_SetMovieGomiAvoid(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_5000_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 0);
    return 0;
}

int Native_5002_ChrSetSequence(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Atel_ChrSetSequence(a, ctx, 0);
    return 0;
}

void Native_5003_ChrWaitMotion(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    CHR_EVENT_ASSERT(c, 66);
}

int Native_5003_ChrWaitMotion_Poll(Actor *a)
{
    Chr *c = AtelGetCharHandle(a);

    if (c == 0) {
        return 0;
    }
    return c->vm.waitMotion != 0 ? 0 : ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

#ifndef FFX_PARTIAL_EE
#include "../atel/native_table.h"

extern int Native_5001_ChrLoadMotionGroup(Actor *, int *, ScriptCtx *);
extern int Native_5001_ChrLoadMotionGroup_Result(Actor *, int *, ScriptCtx *);
extern int Native_5004_ChrMotionActive(Actor *), Native_5005_ChrReleaseMotion(Actor *);
extern AtelIntHandler Native_5006_ChrSetScaleAll, Native_5007_ChrSetScale;
extern AtelFloatHandler Native_5009_ChrSetPushWeight;
extern AtelIntHandler Native_500a_ChrSetHiju, Native_500b_ChrSetGroundHeight, Native_500c_DropArg;
extern int Native_5010_ChrLoadSystemMgrp(Actor *, int *, ScriptCtx *);
extern int Native_5010_ChrLoadSystemMgrp_Result(Actor *, int *, ScriptCtx *);
extern AtelIntHandler Native_5011_ChrDisposeSystemMgrp, Native_5013_ChrSetFieldMode, Native_5014_ChrSetShade;
extern AtelIntHandler Native_5015_ChrSetShadeColor, Native_5016_ChrSetOffset, Native_5017_chSetGravMode;
extern AtelIntHandler Native_5018_ChrSetMotionSpeed;
extern int Native_501e_ChrWaitMotion_Poll(Actor *), Native_501f_ChrMotionActive(Actor *), Native_5020_ChrReleaseMotion2(Actor *);
extern AtelIntHandler Native_5021_ChrSetMotionSpeed, Native_5022_ChrSetMotionSeqLevel, Native_5023_NoOp, Native_5024_NoOp;
extern AtelIntHandler Native_5026_ChrGetElemPos, Native_5027_ChrElemPosOffset, Native_5029_ChrSetShadowMode;
extern AtelFloatHandler Native_5028_ChrSetChgRun;
extern AtelIntHandler Native_502c_ChrAttachDirect, Native_502d_ChrAttach;
extern int Native_5032_ChrPlayDefaultMotion(Actor *);
extern AtelIntHandler Native_5033_ChrFadeAlpha;
extern AtelFloatHandler Native_5039_ChrSetHitRadiusScale, Native_503a_ChrSetClipZ;
extern void Native_5049_ChrWaitMotionOf(Actor *, Chr **, ScriptCtx *);
extern int Native_5049_ChrWaitMotionOf_Poll(Actor *, Chr **);
extern AtelIntHandler Native_504a_ChrMotionActiveOf, Native_504b_ChrResetMotionOf, Native_504c_ChrMotionSpeedOf;
extern AtelFloatHandler Native_504d_ChrAllSetThickness;
extern int Native_504f_ChrDataReadSync(Actor *, int *, ScriptCtx *);
extern AtelIntHandler Native_5050_ChrSetMotionSeqLevelOf, Native_5052_ChrAttachDirectOffset, Native_505f_ChrSetMotionLoop;
extern void Native_5062_ChrSyncSystemMgrp(Actor *, int *, ScriptCtx *);
extern int Native_5062_ChrSyncSystemMgrp_Poll(int, int *);
extern int Native_5063_ChrSyncSystemMgrp(Actor *, int *, ScriptCtx *);
extern int Native_5063_ChrSyncSystemMgrp_Poll(int, int *);
extern int Native_5064_ChrDataReadSync(Actor *, int *, ScriptCtx *);
extern int Native_5066_ChrSyncEventMgrp(Actor *, int *, ScriptCtx *);
extern int Native_5066_ChrSyncEventMgrp_Poll(Actor *, int *, ScriptCtx *);
extern AtelIntHandler Native_506a_ChrSetPlightEnable, Native_506d_ChrSetRotX, Native_506e_ChrSetBindScale;
extern AtelIntHandler Native_506f_ChrSetHideCalc, Native_5076_ChrSetAutoTalk, Native_507b_ChrNeckTargetPos;
extern int Native_507c_ChrNeckTargetCam(Actor *);
extern AtelIntHandler Native_507d_ChrSetNeckRot, Native_507e_ChrSetAutoTalkOf, Native_507f_ChrSetModelAlpha;
extern AtelIntHandler Native_5080_ChrSetHitHeight, Native_5084_ChrSetNeckSpeed, Native_5085_ChrSetShadowHeight;
extern int Native_5086_ChrRequestBoneUpdate(Actor *);
extern AtelIntHandler Native_5088_ChrSetShadeId;

AtelOperation g_AtelNativeTableId5[143] __attribute__((section(".data.atel5"))) = {
    ATEL_INT(Native_5000_ChrSetSequence),
    ATEL_WAIT_RESULT(Native_5001_ChrLoadMotionGroup),
    ATEL_INT(Native_5002_ChrSetSequence),
    ATEL_WAIT(Native_5003_ChrWaitMotion),
    ATEL_INT(Native_5004_ChrMotionActive),
    ATEL_INT(Native_5005_ChrReleaseMotion),
    ATEL_INT(Native_5006_ChrSetScaleAll),
    ATEL_INT(Native_5007_ChrSetScale),
    ATEL_INT(Native_5008_ChrHide),
    ATEL_FLOAT(Native_5009_ChrSetPushWeight),
    ATEL_INT(Native_500a_ChrSetHiju),
    ATEL_INT(Native_500b_ChrSetGroundHeight),
    ATEL_INT(Native_500c_DropArg),
    ATEL_INT(Native_500d_ChrSetHideEvent),
    ATEL_INT(Native_500e_ChrSetGroundFollow),
    ATEL_INT(Native_500f_ChrSetBodyHit),
    ATEL_WAIT_RESULT(Native_5010_ChrLoadSystemMgrp),
    ATEL_INT(Native_5011_ChrDisposeSystemMgrp),
    { 0 }, /* 5012 */
    ATEL_INT(Native_5013_ChrSetFieldMode),
    ATEL_INT(Native_5014_ChrSetShade),
    ATEL_INT(Native_5015_ChrSetShadeColor),
    ATEL_INT(Native_5016_ChrSetOffset),
    ATEL_INT(Native_5017_chSetGravMode),
    ATEL_INT(Native_5018_ChrSetMotionSpeed),
    ATEL_INT(Native_5019_ChrPlayMotionMarks),
    ATEL_INT(Native_501a_ChrPlayMotion),
    ATEL_INT(Native_501b_ChrSetSequence),
    { 0 }, /* 501c */
    ATEL_INT(Native_501d_ChrSetSequence),
    ATEL_WAIT(Native_501e_ChrWaitMotion),
    ATEL_INT(Native_501f_ChrMotionActive),
    ATEL_INT(Native_5020_ChrReleaseMotion2),
    ATEL_INT(Native_5021_ChrSetMotionSpeed),
    ATEL_INT(Native_5022_ChrSetMotionSeqLevel),
    ATEL_INT(Native_5023_NoOp),
    ATEL_INT(Native_5024_NoOp),
    ATEL_INT(Native_5025_ChrSetAutoMotion),
    ATEL_INT(Native_5026_ChrGetElemPos),
    ATEL_INT(Native_5027_ChrElemPosOffset),
    ATEL_FLOAT(Native_5028_ChrSetChgRun),
    ATEL_INT(Native_5029_ChrSetShadowMode),
    ATEL_INT(Native_502a_ChrSetDistanceCull),
    ATEL_INT(Native_502b_NoOp),
    ATEL_INT(Native_502c_ChrAttachDirect),
    ATEL_INT(Native_502d_ChrAttach),
    ATEL_INT(Native_502e_ChrGetMapId),
    ATEL_INT(Native_502f_ChrMapIdOf),
    ATEL_INT(Native_5030_ChrGetSoundId),
    ATEL_INT(Native_5031_ChrSoundIdOf),
    ATEL_INT(Native_5032_ChrPlayDefaultMotion),
    ATEL_INT(Native_5033_ChrFadeAlpha),
    ATEL_INT(Native_5034_ChrSetMotionBlend),
    ATEL_INT(Native_5035_ChrGetSeqFrame),
    ATEL_INT(Native_5036_ChrGetOptPos),
    ATEL_INT(Native_5037_ChrGetOptPos0),
    ATEL_INT(Native_5038_ChrCamRefPos),
    ATEL_FLOAT(Native_5039_ChrSetHitRadiusScale),
    ATEL_FLOAT(Native_503a_ChrSetClipZ),
    ATEL_INT(Native_503b_ChrDisposeSystemMgrp),
    ATEL_INT(Native_503c_ChrDisposeMgrp),
    ATEL_INT(Native_503d_ChrDisposeData),
    ATEL_INT(Native_503e_ChrDisposeData),
    ATEL_INT(Native_503f_ChrSetSequence),
    ATEL_INT(Native_5040_ChrSetSequence),
    ATEL_INT(Native_5041_ChrPlayMotionMarks),
    ATEL_INT(Native_5042_ChrPlayMotion2),
    ATEL_INT(Native_5043_ChrPlayMarksOf),
    ATEL_INT(Native_5044_ChrPlayMotionOf),
    ATEL_INT(Native_5045_ChrPlayMarksOf),
    ATEL_INT(Native_5046_ChrPlayMotionOf),
    ATEL_INT(Native_5047_ChrSetSequenceOf),
    ATEL_INT(Native_5048_ChrSetSequenceOf),
    ATEL_WAIT(Native_5049_ChrWaitMotionOf),
    ATEL_INT(Native_504a_ChrMotionActiveOf),
    ATEL_INT(Native_504b_ChrResetMotionOf),
    ATEL_INT(Native_504c_ChrMotionSpeedOf),
    ATEL_FLOAT(Native_504d_ChrAllSetThickness),
    ATEL_INT(Native_504e_ChrLoad),
    ATEL_WAIT_RESULT(Native_504f_ChrDataReadSync),
    ATEL_INT(Native_5050_ChrSetMotionSeqLevelOf),
    ATEL_INT(Native_5051_ChrGetMotionFrame),
    ATEL_INT(Native_5052_ChrAttachDirectOffset),
    ATEL_INT(Native_5053_ChrGetElemDirect),
    ATEL_INT(Native_5054_ChrSetPartHide),
    ATEL_INT(Native_5055_ChrGetPartHide),
    ATEL_INT(Native_5056_ChrSetBoneUpdate),
    ATEL_INT(Native_5057_ChrSetBoneUpdate),
    ATEL_INT(Native_5058_ChrAllBoneUpdate),
    ATEL_INT(Native_5059_ChrSetSysMotion),
    ATEL_INT(Native_505a_ChrSetClutBase),
    ATEL_INT(Native_505b_ChrSetImageBase),
    ATEL_INT(Native_505c_ChrSetNextMotionBlend),
    ATEL_INT(Native_505d_ChrGetMotion),
    ATEL_FLOAT(Native_505e_ChrGetSpeed),
    ATEL_INT(Native_505f_ChrSetMotionLoop),
    ATEL_INT(Native_5060_ChrEnableShade),
    ATEL_INT(Native_5061_ChrReadMgrp),
    ATEL_WAIT_RESULT(Native_5062_ChrSyncSystemMgrp),
    ATEL_WAIT_RESULT(Native_5063_ChrSyncSystemMgrp),
    ATEL_WAIT_RESULT(Native_5064_ChrDataReadSync),
    ATEL_INT(Native_5065_ChrReadEventMgrp),
    ATEL_WAIT_RESULT(Native_5066_ChrSyncEventMgrp),
    ATEL_INT(Native_5067_ChrSetDrawCull),
    { 0, (AtelPoll)Native_5068_WaitCdIdle, 0, 0 },
    ATEL_INT(Native_5069_ChrSetKeepFps),
    ATEL_INT(Native_506a_ChrSetPlightEnable),
    ATEL_INT(Native_506b_ChrGetPlightEnable),
    ATEL_INT(Native_506c_ChrSetPlightMask),
    ATEL_INT(Native_506d_ChrSetRotX),
    ATEL_INT(Native_506e_ChrSetBindScale),
    ATEL_INT(Native_506f_ChrSetHideCalc),
    ATEL_INT(Native_5070_ChrGetHideCalc),
    ATEL_INT(Native_5071_ChrLoadTextureImage),
    ATEL_INT(Native_5072_ChrGetPNum),
    ATEL_INT(Native_5073_ChrSetOverlapHit),
    ATEL_INT(Native_5074_ChrGetOverlapHit),
    ATEL_INT(Native_5075_ChrGetMotionFrameOf),
    ATEL_INT(Native_5076_ChrSetAutoTalk),
    ATEL_INT(Native_5077_ChrGetAutoTalk),
    ATEL_INT(Native_5078_ChrSetTextureAnim),
    ATEL_INT(Native_5079_ChrSetNeckEnable),
    ATEL_INT(Native_507a_ChrSetNeckTarget),
    ATEL_INT(Native_507b_ChrNeckTargetPos),
    ATEL_INT(Native_507c_ChrNeckTargetCam),
    ATEL_INT(Native_507d_ChrSetNeckRot),
    ATEL_INT(Native_507e_ChrSetAutoTalkOf),
    ATEL_INT(Native_507f_ChrSetModelAlpha),
    ATEL_INT(Native_5080_ChrSetHitHeight),
    ATEL_INT(Native_5081_ChrSetChocobo),
    ATEL_INT(Native_5082_ChrSetClothEnable),
    ATEL_INT(Native_5083_ChrSetClipMode),
    ATEL_INT(Native_5084_ChrSetNeckSpeed),
    ATEL_INT(Native_5085_ChrSetShadowHeight),
    ATEL_INT(Native_5086_ChrRequestBoneUpdate),
    ATEL_INT(Native_5087_ChrRefreshAllBones),
    ATEL_INT(Native_5088_ChrSetShadeId),
    ATEL_INT(Native_5089_ChrPlayMotionIncl),
    ATEL_INT(Native_508a_ChrPlayInclOf),
    ATEL_INT(Native_508b_ChrPlayMotionIncl),
    ATEL_INT(Native_508c_ChrPlayInclOf),
    ATEL_INT(Native_508d_ChrTexAnimTimer),
    ATEL_INT(Native_508e_ChrSetClothGravity),
};
#endif
