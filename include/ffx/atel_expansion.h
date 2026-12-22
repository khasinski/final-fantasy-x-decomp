#ifndef FFX_Q1_H
#define FFX_Q1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/actor_resources.h"

/* ======== 0x130AD8-0x145148: script-VM opcode handlers (continued) ======== */

void TkBackupEventJump(SaveData *r);
void AtelSetEffectFlag(int v);
void AtelClearEffectFlag(int v);
void SndMusicCrossStart(u32 id, int v);
void SndMusicTempoDirect(int v);
void SndMusicTempoTranslate(int a, int v);
void SndMusicPitchDirect(int a, int b);

void AtelSetVagStreamVolume(int v);
void AtelSetVoicePan(int v);
void SndVagStreamPanDirect(int v);
void SndVagStreamPanTranslate(int a, int b);
void AtelSetAlternatePortrait(int v);
int AtelGetEffectState(void);
void AtelBindFp(Actor *a, int v, int h);
void AtelSetMapIdPage(int v);
void AtelSetEffectFlags2Bit(int v);
void AtelClearEffectFlags2Bit(int v);

void SndMusicPitchTranslate(int a, int b, int c);

#define CLAMP_S8(v) ((v) < -128 ? -128 : ((v) < 128 ? (v) : 127))
#define CLAMP_U8(v) ((v) < 0 ? 0 : ((v) < 256 ? (v) : 255))

int yiAttachAnimDObj(int a, int b, int c);
int yiDisposeAnimDObj(int a, int b);
void yiAttachChrDObj(int a, sptr b, int c);
void yiSetMIMeParamDObj(int a, Vec4 *v);

int Atel_CtrlRunning(int v);

/* DEBT(CAST): funcs.h declares the byte parameters as s8, the original callers pass them unextended (int) */
#define CALL_SndSePitchDirect ((void (*)(int, int, int))SndSePitchDirect)
#define CALL_SndSePitchTranslate ((void (*)(int, int, int, int))SndSePitchTranslate)

void yiTexSwapSetFrame(int a, int b);
void MsBtlGetInit(void);
void Atel_SetMovieTexture(int a, int b);
void AtelReleaseMovie(void);
int AtelMovieStartPlay(void);
int MsChangeWeaponWakka(int v);
void AtelSetForcePlaceId(u16 v);
void AtelSetWaterBattleEffect(int v);
int AtelGetWaterBattleEffect(void);
void AtelSetNotAuronPatchFlag(void);
void AtelSetEffectParam(int a, int b);
void AtelMovieStopKeepBuffers(void);
void AtelMovieReload(void);
void AtelSetBattleEnd(int v);
void AtelSetDispatchBattleEndSignals(int v);



int MsAddEquipment(SaveEquipment *p);

extern s8 D_005661F4;

int TkTakeFirstCallFlag(void);
int TkCdSizeKBCached(void);
void AtelBindEff2OffSome(Actor *a, int v);
char *Msg_TextAlt(int v);
int func_002F05E8(const void *a, const void *b);
void SndSetReverbPlaySwitch(int v);
void Ch_Vu1SetClipmode(Chr *chr, int v);

void Vibrate_StartLevel(int a, int b, int c, int d, int e);
void TkStopVibrate(int v);
int TkGetVibrateOn(int v);
void AtelSetVibrateStreamExt(AtelRumbleBank *v);
void yiScreff_enable(void);
void yiScreff_disable(void);
void yiScreff_setWave(int id, float a, float b, float c);
void yiScreff_initParam(void);
void yiScreff_setColor(int a, int b, int c);
void Atel_GetVoiceStreamParams(int a, s32 *b, s32 *c);
int SndStreamDVDPos(int a);
s32 Atel_StreamSeek(s32 *sector, s32 *count, s32 *mode, s32 id, u32 pos);

void Atel_NameToLang1(u8 *src, u8 *dst);

void yiScreff_setFadeLine(int id, float a, float b);
void AtelSetHalfTurnAngle(float f);
float AtelGetHalfTurnAngle(void);
void TkMenuSetDummyControlerFlag(int v);
void TkMenuSetDummyControlerPending(int v);
void AtelRegistBattleEndMovieFadeout(int a, int b, int c);
int TOMenuHelpGetExtMode(void);
int TOMenuHelpGetExtArg(void);
int MsSetSaveCommandWithPrefix(int a, int b, int on);

#define CALL_MsSetSavePlyBit4 ((void (*)(int, int))MsSetSavePlyBit4) /* DEBT(CAST): funcs.h declares (u8 id, int on) */

void Atel_UcResume(void);
void AtelSetSphereMonitor(u16 v);
void AtelSetForceBattleMapId(int v);
int Atel_GetBattleMapId(int v);
void AtelSetHelpEventFlag(int a, int b);
int AtelGetHelpEventFlag(int v);


int TkSetLegendAbility(int a, int b);
int AtelCheckCaptMonster(int a, int b, int c, int d);

extern int D_0036E998[];
extern int D_0036F0E0[];
void AtelSetLoveParamDisable(int a, int b);
void AtelSetShopRatio(int v);
void TOMenuSetDummyAnalogControler(int a, u8 b);
void AtelSetMCFPInWater(int a, int b, int c, int d);
void TkMn2SetMainFrameRatioDiff(int v);
void AtelFlushAlbhedDic(void);
int AtelGetAlbhedDicBits(void);

void AtelSetDolby(int v);
void MsSetSaveStartGame(void);
int MsBattleReadData(void);
int TkCdReadSync(int v);
void AtelSetShapeEnable(int v);
void MsChangeWeaponInvisible(int a, int b);
void EtBindDefault_clearBit13(void);
void EtBindDefault_setBit13(void);
void EtBindDefault_setBit12(void);

void AbmapBuildInitialSave(void *p);
void TOSwapInternationalEnvInit(int v);
int TOSwapInternationalEnvExec(void);
void TkSetMessageSpeed(int a, float f);
int TkGetAsiaMode(void);
extern AtelCallbackQueue g_AtelCallbackQueues[ATEL_QUEUE_COUNT];
extern char g_AtelCallbackQueDefaultName[];


extern char g_AtelChoiceTextPrefixCode[];
extern char g_AtelChoiceEnabledColorCode[];
extern char g_AtelChoiceDisabledColorCode[];
extern char g_AtelChoiceNewlineCode[];
extern char g_AtelChoiceEndColorCode[];

char *AtelGetSummonNameforFinalBattleSelector(int i);

extern int g_AtelSndVu0MatrixKind;
extern float g_AtelSnd3dVolumeTotalRatio;
extern float g_AtelSnd3dVolumeDiffRatio;
extern char g_AtelBuildDateStringB[];
extern char g_AtelCallbackQueNoneName[];
extern char g_AtelSaveEventHostPath[];
extern Snd3dWork g_AtelSnd3dWork[ATEL_SOUND_SLOTS];
void AtelMapLoad(int v);
void AtelMapLoadBtl(int v);
void AtelMapLoadNoCache(int v);
void Sg_CaptureEnable_Kari(int a, int b);
void Sg_CaptureEnable_KariOn(int v);
void AtelSetEventMode(int v);
int func_2058538(char *name);
void func_20585F0(int h, void *buf, int size);
void func_2058698(int h);
int func_2058460(char *name);
int func_2058630(int handle);
void func_20585B8(int h, void *buf, int size);

extern char g_AtelMsgLoadFieldParticleWarn[];
extern char g_AtelMsgLoadBtlFieldParticleWarn[];
int func_002EF240(const char *fmt, ...);
int yiLoadFieldParticleNo(int v);
int yiLoadBattleFieldParticleNo(int v);
void SndStandbyStream(int v);
void SndStartStream(void);

void SndKickFoot(int a, int b, int c, int d);

int Ch_EnableSetTexture(int v);
void MsDebugFullItem(void);
void MsDebugFullCommand(void);

/* DEBT(CAST): raw byte base of the record returned by TkGetSaveEventAddress (offsets are script-supplied) */
#define REC124828_BASE() ((char *)TkGetSaveEventAddress())
void SndSepClearAll(void);
int MovieIsActive(void);
void MovieStopAndRelease(void);

void TOSetAlbhedFlg(int v);
void TkMsImportantClear(int v);

int AtelBattleEndCallback(int a, int b, int c, int d);
void AtelEventSetUpForBattle(int v);
void AtelEventRemoveForBattle(int v);
void *TOGetChangeMacroTablePtr(void);
void SndStartShoutStream(int a, int b, int c);

void func_2059B48(void);

#define CALL_TkSetOutputEncount(v) (((void (*)(int))TkSetOutputEncount)(v)) /* DEBT(CAST): funcs.h declares a u8 parameter, the original caller passes a full int */

int MsGetSaveCommandMenuPanel(int v);
int MsSetSaveCommandMenuPanel(int a, int b);
int func_002F0008(char *buf, const char *fmt, ...);
void AtelPs2DebugString2(char *s);
void FFXSetLang(int v);
extern char g_AtelDebugPs2DecFmt[];
extern char g_AtelDebugPs2HexFmt[];
extern float g_TkMessageSpeed[2];

extern u32 g_AtelLoveParamDisable;
extern u32 g_AtelBindMaskUnion;
extern u32 g_AtelBindMask[16];
extern char g_AtelVersionString[];
extern int g_AtelBattleEndMovieFadeoutTime;
extern int g_AtelBattleEndMovieFadeoutFrames;
extern int g_AtelBattleEndMovieFadeoutWait;
extern int g_AtelSepQueueCount;
extern int g_AtelSepQueueIds[];
extern int g_AtelSepQueueFades[];
extern u32 g_AtelEffectFlags2;
typedef void (*AtelEventHook)(void);
void AtelRegistEventHooks(AtelEventHook a, AtelEventHook b);
extern AtelEventHook g_AtelEventHookA;
extern AtelEventHook g_AtelEventHookB;

extern s8 g_AtelInWater;
extern int g_AtelEffectState;
extern u8 g_AtelSepGroupMask;
extern s8 g_AtelMenuExecStatus;

extern char g_AtelMsgCopyToSaveRam[];
extern char g_AtelCdReadDebugFmt[];
void TkCdRead(s32 group, s32 index, void *buffer);

void Sg_LightGetColor(int i, void *v);
void Sg_LightGetDir(int i, float *v);
extern float g_AtelSavedLightColor0[4];
extern float g_AtelSavedLightColor1[4];
extern float g_AtelSavedLightColor2[4];
extern float g_AtelSavedLightColor3[4];
extern float g_AtelSavedLightDir0[4];
extern float g_AtelSavedLightDir1[4];
extern float g_AtelSavedLightDir2[4];
extern char g_AtelSavedLightColor0Label[];
extern char g_AtelSavedLightColor1Label[];
extern char g_AtelSavedLightColor2Label[];
extern char g_AtelSavedAmbientColorLabel[];
extern char g_AtelSavedLightDir0Label[];
extern char g_AtelSavedLightDir1Label[];
extern char g_AtelSavedLightDir2Label[];

extern int g_TkMenuSummonLinkDummy;
extern int g_TkMenuEquipLinkDummy;
extern int g_TkMenuLoadLinkDummy;
extern int g_TkMenuLimitLinkDummy;
extern int g_TkMenuStatusLinkDummy;
extern int g_TkMenuKaizouLinkDummy;
extern int g_TkMenuNameEntryLinkDummy;
extern int g_TkMenuConfigLinkDummy;
extern int g_TkMenuWShopLinkDummy;
extern int g_TkMenuIShopLinkDummy;
extern int g_TkMenuTutoLinkDummy;

void op_et_bindeff2_off(Chr *key);


extern u32 g_AtelPlayTimeFrames;

/* Optional ATEL header. Offsets are relative to the start of the script. */
typedef struct AtelExpansion {
    u8 p0[4];
    int addChr, w8, actorsOffset, w10;
    float guideRotation;
    int guideActorsOffset;
    int footOffset0, footOffset1, soundTableOffset, listOffset, footWorkOffset, footOffset2, footOffset3, music;
    int extraOffset;
} AtelExpansion;

typedef struct AtelExpansionExtra {
    u8 p0[4];
    int keyTableOffset, soundEventOffset, localizedMapsOffset;
    u8 p10[0x34];
    float guideRotations[1];
} AtelExpansionExtra;

extern char g_AtelBinHdrExpandName[];

AtelExpansion *AtelGetBinHdrExpand(ScrBlobQ *p);
AtelExpansionExtra *AtelGetBinHdrExpandExtra(ScrBlobQ *p);
float AtelGetBinHdrExpandGuideAng(ScrBlobQ *p);

extern int g_AtelMotionRequestKeyA;
extern int g_AtelMotionRequestKeyB;
extern int g_AtelMotionRequestResult;
extern char g_AtelBinHdrExpandListEmpty[];

int yiBattleMapRead(int a, int b);
int yiFieldMapRead(int a, int b);
void TkSetEventJumpMapNo(int a, int b);
void AtelStartMapRead(int a, int b, int c);

void Atel_LoadEventSeps(ScrBlobQ *p, int b, int c);
int Atel_TransSepGroup(ScrBlobQ *p, AtelSepHeader *hdr, int sep_only, int idx, int flag);
void AtelSetSnd3dVolumeTotalRatio(float v);
void AtelLoadEventSepsAllGroups(ScrBlobQ *p, int b);

int TkGetLastEventJumpId(void);
int TkGetLastEventJumpMapNo(void);
int TkGetLastEventJumpMapIdNo(void);
int TkGetLastEventJumpIndex(void);
int TkGetNowEventJumpId(void);
int TkGetNowEventJumpIndex(void);
int TkGetNowEventJumpMapNo(void);
int TkGetNowEventJumpMapIdNo(void);
void Atel_TranslateBGSeps(int a, int b, int c);

void AtelStrCat(u8 *d, const u8 *s);

char *AtelGetTextEntryString(AtelTextEntry *p, int i);
char *AtelGetTextEntryAltString(AtelTextEntry *p, int i);
int AtelGetTextEntryOptions(AtelTextEntry *p, int i);

extern EvGameState g_AtelCtrlWorks[];


extern u16 g_AtelPadHeld;
extern u16 g_AtelPadHeld2;
extern u16 g_AtelPadRept;
extern u16 g_AtelPadRept2;
extern u16 g_AtelPadTrig;
extern u16 g_AtelPadTrigR;
extern int g_AtelErrorCount;
/* The actor buffer stores full actors, backgrounds, lines, event lines and
   namespace-only records in that order. Each group uses a different prefix. */
#define ATEL_ACTOR_BYTES ((int)sizeof(Actor))
#define ATEL_BACKGROUND_BYTES ((int)offsetof(Actor, st558))
#define ATEL_LINE_BYTES ((int)offsetof(Actor, movements))
#define ATEL_EVENT_LINE_BYTES ((int)(offsetof(Actor, work.compact.extraPool) + sizeof(AtelExtraSignalPool *)))
#define ATEL_NAMESPACE_BYTES ((int)offsetof(Actor, h30))

extern Actor *g_AtelBasicWorkCacheActor;
char *Msg_Get(int a, int b, int c);

extern AtelMessageWindow g_AtelMesWinWorks[][8];
extern char g_AtelEmptyMessage[];

int AtelGetMenuExecStatus(void);

extern char g_AtelBinHdrCamInfoDefault[];
CamInfo *AtelGetBinHdrCamInfo(ScrBlobQ *p, int k);

void AtelSetSystemEntry(Actor *a, int b, int i, int v);


int AtelSetUpMesWin(AtelMessageWindow *e, int flags);

void TkSetEventJump(int a, int b);
int MsBattleExeClear(void);
void Sg_FadeOut(int v);
void Sg_FadeOutW(int v);
void AtelCallEventHookA(void);

extern char g_AtelMapIndexNoneFmt[];
extern char g_AtelMapIndexDefaultFmt[];
extern char g_AtelMapIndexCountryFmt[];
int AtelGetMapIndex(ScrBlobQ *p, int i);

int AtelGetBoundPcId(Actor *a);
int AtelGetBindPCFromID(int id);
int AtelGetHideStatus(Actor *a);
int AtelGetHideStatusFromID(int id);
int AtelGetKeepBattleParty(Actor *a);
int AtelGetKeepBattlePartyFromID(int id);
int AtelGetBgNumber_thunk(ScrBlobQ *bin);
float func_0013B2D8(ScrBlobQ *bin);
int AtelGetElemHandle(Actor *a, int i);
void AtelSetElemHandle(Actor *a, int i, int v);

void AtelSetMoveArrivalRadius(Actor *a, int i, float f);



void AtelSetCurMoveSpline(Actor *a, ScriptSpline *data);
ActorMovement *AtelGetCurMoveBlock(Actor *a);

int AtelGetIDFromBindPC(int id);
float AtelGetRotYawFromID(int id);
float AtelGetRotPitchFromID(int id);
float AtelGetRotRollFromID(int id);
float AtelGetMoveYawFromID(int id);
float AtelGetMovePitchFromID(int id);
int AtelIsBind(int id);
int AtelIsElemBind(int id, int idx);
Chr *AtelGetCharHandleFromBindPC2(int id);
int AtelGetElemHandleFromBindPC(int id, int idx);
int AtelGetElemHandleFromBindPC2(int id, int idx);
void Ch_SetPos3_thunk(Chr *c, float x, float y, float z);

void Atel_SetLevelVectors(Actor *a, float x, float y, float z);
void Atel_SetLevelVectorsXZ(Actor *a, float x, float z);

void Atel_ShareMoveBlock(Actor *a, int n, int mask, int flags);

void Ch_SetPos3(Chr *c, float x, float y, float z);

void AtelSetInteractionEvent(int v);
void AtelClearInteractionActive(void);
void Atel_RunCtrlWorkers(EvGameState *w, int a, int b);
void AtelExecCtrlEventInit(EvGameState *w, int a);
void Atel_CtrlExec(EvGameState *w);
int AtelGetEntryPoint(Actor *s, int i);
int AtelGetEntryPointFromID(int id, int i);
int AtelGetJumpTarget(Actor *s, int i);
int AtelGetJumpTargetFromID(int id, int i);
void AtelSetBindPCOffset(Actor *s, ActorBind *e, int off);
int AtelGetBindPCOffset(Actor *s, ActorBind *e);
char *AtelGetBindPC(Actor *s, ActorBind *e);
char *AtelGetCodeAddress(Actor *s, int off);
char *AtelGetOffsetTableEntry(Actor *s, int i);
int AtelGetVarDescCount(Actor *s, int i);
int AtelGetVarArrayRange(Actor *s, int i);
u32 AtelGetVarInfoAdrs(Actor *s, int i);
int AtelCommandHasOperand(int v);
int AtelFetchCommandMain(int flag, u8 *p);
int AtelFetchCommand(Actor *s, ActorBind *e);
int Script_TopTwoInts(Actor *a, ScriptCtx *k);
int AtelReportError(Actor *a, int b);

sptr AtelFetchStackInteger(Actor *a, ScriptCtx *ctx);

void AtelSetPC(int id, int slot, int off);
void AtelJumpToTarget(Actor *s, ActorBind *e, int i);
void AtelSkipCommand(Actor *s, ActorBind *e, int c);
void AtelSkipCommandFromID(int id, int off);

void AtelShareTurnBlock(Actor *a, int slot, int p, int q);
void AtelStartTurnBlock(Actor *a, int p, int q, int h);
void AtelExecCtrlEvent(EvGameState *w);

void Atel_StartMoveBlock(Actor *a, int p, int q, int h);

extern char g_AtelPopStackFloatFmt[];
extern char g_AtelStackIdPcFmt[];
int Script_Run(Actor *a, int c, int d);
void AtelDecodeSignal(int i, int v);
void AtelExecInitFunc(EvGameState *p);



extern float g_AtelGameSpeed;
int Math_InRadius(float w, float x, float y, float z);
void *AtelGetVarAdrs(Actor *a, int i);
enum AtelVarKind AtelGetVarType(Actor *s, int i);
int AtelGetVarDescCount_thunk(Actor *s, int i);
int AtelGetValueIncValue(enum AtelVarKind kind);
void Script_PushVar(Actor *a, ScriptCtx *ctx, int idx, int v);
void AtelPushVarFirstElem(Actor *a, ScriptCtx *ctx, int idx);
void Script_PushVarElem(Actor *a, ScriptCtx *ctx, int idx);
int AtelGetStackCount(ScriptCtx *p);
void AtelSetStackCount(ScriptCtx *p, int v);
void AtelClearStack(ScriptCtx *p);
float AtelGetFrameAdvance(Actor *a);
void AtelSetActorSpeed(int id, float f);
void AtelSetGameSpeed(float f);
int AtelGetDistanceToPoint(Actor *a, float w, float x, float y, float z);
int AtelGetDistanceXZToPoint(Actor *a, float w, float x, float y, float z);
void Atel_CalcSpline(float *out, ScriptSpline *path, float f);
void Atel_CalcSplineTangent(float *out, ScriptSpline *path, float f);
void Atel_CalcSpline3Tangent(float *out, ScriptSpline *path, float f);
void Atel_CalcSpline3(float *out, ScriptSpline *path, float f);

AtelSignal *AtelSearchReplySignal(Actor *a, ActorBind *op);

float AtelGetValueFloat(Actor *a, int idx, int v);
int AtelGetValueInteger(Actor *a, int idx, int v);

void Script_PushVarRef(Actor *a, ScriptCtx *ctx, int idx);
void *AtelGetValueAdrs(Actor *a, int idx, int n);

void Atel_SyncWorkerPos(Actor *a, ActorBind *op); /* op is forwarded by Atel_WorkerPlaceChr and unused */

void Ch_SetPos(Chr *chr, float x, float z);
void AtelSetPos(Actor *a, int flag, float x, float z);

void AtelSetPos3d(Actor *a, int flag, float x, float y, float z);

float Ch_GetRot(Chr *chr);
void Atel_SyncChrDir(Actor *a);
void Atel_SyncChrRot(Actor *a);
void AtelSyncChrRotFromDir(Actor *a);
void Atel_ApplyChrDir(Actor *a, ActorBind *op);
void Atel_TurnToPoint(Actor *a, float x, float y, float z);

int AtelDecodeCommand(int id, int c);
void AtelLinkSigWorkPrev(AtelSignalLink *p, AtelSignalLink *n);
void AtelLinkSigWorkButtom(AtelSignalLink *p, AtelSignalLink *n);
void AtelUnlinkSignal(AtelSignalLink *n);
void AtelReleaseSignalNode(Actor *a, void *n);
void AtelDeleteSignal(int id, AtelSignalLink *n);
int AtelRegistSignalMain(AtelSignalRequest *r, int x);
int AtelRegistSignal(int a, int b, int c, int d, int e);
int AtelRegistSignal2WithoutSameLevel(AtelSignalRequest *r);
int AtelRegistSignalWithoutSameLevel(int a, int b, int c, int d, int e);

int AtelRegistSignal2WithoutSameTag(AtelSignalRequest *r);
void AtelReplyToReqSw(Actor *a, AtelSignal *n);
void AtelReplyToReqEw(Actor *a, AtelSignal *n);
int AtelGetRequestLevel(int id);
int AtelIsSignalQueued(int id, int x);

int AtelFlushSignalsFromLevel(Actor *a, int b, int c);
void AtelSkipReqLevel(int id, int x);
void AtelExecReturn(int id, int b, int c);
void AtelExecReturn2(int id, int b, int c);
void AtelExecReturnForce2(int id, int b, int c);

int AtelFlushSignalsFromLevel_v(Actor *a, int b, int c) __asm__("AtelFlushSignalsFromLevel");

void AtelBindActorHeader(int id, ScrBlobQ *bin, int aux, int index);
void AtelChangeBinaryHeader(Actor *a, ActorBind *s);

void AtelInitLevelMove(Actor *a, ActorBind *s, int n);
void AtelStartSignal(Actor *a, AtelSignal *n);

void AtelInitLevelMoveParams(Actor *a, ActorBind *b, int n);

void AtelSetBattleStatusDummyEnc(int v);
int AtelGetBattleStatusDummyEnc(void);

int MsBattleCheck_thunk(void);
int yiGetMapFlags(void);
int AtelGetMapWaterFlag(void);

int AtelFindFreeBreakPointer(void);
void AtelClearCtrlBreakPointers(int id);
int AtelGetMyWorkSize(int id);
void AtelClearActorLocalVars(Actor *a);
void AtelSetMyWorkAdrs(int id, char *vars);

extern int g_AtelCurActorIndex;
int AtelRequestMapCamera(ScrBlobQ *a);
void Atel_FreeLineSignals(Actor *a);
void Atel_ResetLineTable(Actor *a);


/* DEBT(TYPE): callers use only the side effects; no return-value contract recovered. */
void Atel_CheckLineCross(Actor *a, ActorBind *op, int id, AtelCrossingTarget *entry);

void Atel_GetEventActorRot(int id, float *a, float *b, float *c);
void AtelSetEventActorPos(int id, float x, float y, float z);
int AtelFindBreakPointer(int id, int b, int a);
int AtelFindBreakPointerFromPC(int id, int off);

void AtelRegistBreakPointer(int id, int slot, int a, int b, int c);
void AtelClearBreakPointer(int id, int slot);
int AtelClearBreakPointerFromPC(int id, int off);

void AtelSetEventActorRot(int id, float x, float y, float z);
void AtelGetEventActorPosRot(int id, int mode, float *a, float *b, float *c);
void AtelSetEventActorPosRot(int id, int mode, float x, float y, float z);

u8 *AtelGetBattleIdAdrs(int id);
void AtelRemoveCtrlWork(int i);
void Atel_ResetMsgWindowBank(int i);
void AtelResetMsgWindowBanks(void);
int Atel_GetWindowStatus(int id);

void AtelSetSndCameraPos(void);

void AtelReadSavedSystemMotionGroups(Actor *a);
void Atel_SetElemsHideEventShadowOff(Actor *a, int v);

#endif
