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
int func_00138BE8(void);
void AtelBindFp(Actor *a, int v, int h);
void func_0014D890(int v);
void func_00138A58(int v);
void func_00138A78(int v);

void SndMusicPitchTranslate(int a, int b, int c);

#define CLAMP_S8(v) ((v) < -128 ? -128 : ((v) < 128 ? (v) : 127))
#define CLAMP_U8(v) ((v) < 0 ? 0 : ((v) < 256 ? (v) : 255))

int yiAttachAnimDObj(int a, int b, int c);
int yiDisposeAnimDObj(int a, int b);
void func_001747B0(int a, int b, int c);
void func_001747D0(int a, Vec4 *v);

int Atel_CtrlRunning(int v);

/* DEBT(CAST): funcs.h declares the byte parameters as s8, the original callers pass them unextended (int) */
#define CALL_SndSePitchDirect ((void (*)(int, int, int))SndSePitchDirect)
#define CALL_SndSePitchTranslate ((void (*)(int, int, int, int))SndSePitchTranslate)

void yiTexSwapSetFrame(int a, int b);
void MsBtlGetInit(void);
void Atel_SetMovieTexture(int a, int b);
void AtelReleaseMovie(void);
int func_0014DE28(void);
int MsChangeWeaponWakka(int v);
void AtelSetForcePlaceId(u16 v);
void AtelSetWaterBattleEffect(int v);
int AtelGetWaterBattleEffect(void);
void func_0014ADB8(void);
void AtelSetEffectParam(int a, int b);
void func_0014E068(void);
void func_0014E028(void);
void AtelSetBattleEnd(int v);
void AtelSetDispatchBattleEndSignals(int v);



int MsAddEquipment(SaveEquipment *p);

extern s8 D_005661F4;

int func_00124530(void);
int TkCdSizeKBCached(void);
void func_00138970(Actor *a, int v);
char *Msg_TextAlt(int v);
int func_002F05E8(const void *a, const void *b);
void func_002D8778(int v);
void Ch_Vu1SetClipmode(Chr *chr, int v);

void Vibrate_StartLevel(int a, int b, int c, int d, int e);
void TkStopVibrate(int v);
int TkGetVibrateOn(int v);
void func_00144D48(AtelRumbleBank *v);
void func_00173150(void);
void func_00173190(void);
void func_001731C0(int id, float a, float b, float c);
void func_00173240(void);
void func_001731E8(int a, int b, int c);
void Atel_GetVoiceStreamParams(int a, s32 *b, s32 *c);
int SndStreamDVDPos(int a);
s32 Atel_StreamSeek(s32 *sector, s32 *count, s32 *mode, s32 id, u32 pos);

void func_0014D610(u8 *src, u8 *dst);

void func_00173208(int id, float a, float b);
void AtelSetHalfTurnAngle(float f);
float AtelGetHalfTurnAngle(void);
void TkMenuSetDummyControlerFlag(int v);
void TkMenuSetDummyControlerPending(int v);
void func_001387D0(int a, int b, int c);
int func_00220F10(void);
int func_00220F20(void);
int MsSetSaveCommandWithPrefix(int a, int b, int on);

#define CALL_MsSetSavePlyBit4 ((void (*)(int, int))MsSetSavePlyBit4) /* DEBT(CAST): funcs.h declares (u8 id, int on) */

void Atel_UcResume(void);
void AtelSetSphereMonitor(u16 v);
void AtelSetForceBattleMapId(int v);
int Atel_GetBattleMapId(int v);
void AtelSetHelpEventFlag(int a, int b);
int AtelGetHelpEventFlag(int v);


int func_00227FD8(int a, int b);
int func_0014F228(int a, int b, int c, int d);

extern int D_0036E998[];
extern int D_0036F0E0[];
void AtelSetLoveParamDisable(int a, int b);
void AtelSetShopRatio(int v);
void func_002415C8(int a, u8 b);
void AtelSetMCFPInWater(int a, int b, int c, int d);
void TkMn2SetMainFrameRatioDiff(int v);
void AtelFlushAlbhedDic(void);
int func_0014B240(void);

void AtelSetDolby(int v);
void MsSetSaveStartGame(void);
int MsBattleReadData(void);
int TkCdReadSync(int v);
void func_0014C828(int v);
void MsChangeWeaponInvisible(int a, int b);
void EtBindDefault_clearBit13(void);
void EtBindDefault_setBit13(void);
void EtBindDefault_setBit12(void);

void func_00265B58(void *p);
void TOSwapInternationalEnvInit(int v);
int TOSwapInternationalEnvExec(void);
void TkSetMessageSpeed(int a, float f);
int func_00138220(void);
extern AtelCallbackQueue D_0058CF48[ATEL_QUEUE_COUNT];
extern char D_0056A510[];


extern char D_0056A400[];
extern char D_0056A3E0[];
extern char D_0056A3E8[];
extern char D_0056A3F0[];
extern char D_0056A3F8[];

char *AtelGetSummonNameforFinalBattleSelector(int i);

extern int D_0058D1E0;
extern float D_0058D1E4;
extern float D_0058D1E8;
extern char D_0056A520[];
extern char D_0056A518[];
extern char D_0030B2C0[];
extern Snd3dWork D_0058D1F0[ATEL_SOUND_SLOTS];
void func_00139748(int v);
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

extern char D_0056A538[];
extern char D_0056A588[];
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
int func_0015A550(void);
void func_00158D60(void);

void TOSetAlbhedFlg(int v);
void func_00124528(int v);

int AtelBattleEndCallback(int a, int b, int c, int d);
void func_001463F0(int v);
void AtelEventRemoveForBattle(int v);
void *func_00208448(void);
void SndStartShoutStream(int a, int b, int c);

void func_2059B48(void);

#define CALL_func_00124618(v) (((void (*)(int))func_00124618)(v)) /* DEBT(CAST): funcs.h declares a u8 parameter, the original caller passes a full int */

int MsGetSaveCommandMenuPanel(int v);
int MsSetSaveCommandMenuPanel(int a, int b);
int func_002F0008(char *buf, const char *fmt, ...);
void AtelPs2DebugString2(char *s);
void func_002D97C8(int v);
extern char D_0056A628[];
extern char D_0056A638[];
extern float D_0058D448[2];

extern u32 D_0058E440;
extern u32 D_0058E488;
extern u32 D_0058E448[16];
extern char D_0056A688[];
extern int D_0058E434;
extern int D_0058E438;
extern int D_0058E43C;
extern int D_0058E940;
extern int D_0058E948[];
extern int D_0058E968[];
extern u32 D_0058E424;
typedef void (*AtelEventHook)(void);
void func_00138B40(AtelEventHook a, AtelEventHook b);
extern AtelEventHook D_0058E934;
extern AtelEventHook D_0058E938;

extern s8 D_0058E931;
extern int D_0058E408;
extern u8 D_0058E932;
extern s8 D_0058E930;

extern char D_0056A5E0[];
extern char D_0056A5F8[];
void TkCdRead(s32 group, s32 index, void *buffer);

void Sg_LightGetColor(int i, void *v);
void Sg_LightGetDir(int i, float *v);
extern float D_0058E5C0[4];
extern float D_0058E5D0[4];
extern float D_0058E5E0[4];
extern float D_0058E5F0[4];
extern float D_0058E600[4];
extern float D_0058E610[4];
extern float D_0058E620[4];
extern char D_0056A650[];
extern char D_0056A658[];
extern char D_0056A660[];
extern char D_0056A668[];
extern char D_0056A670[];
extern char D_0056A678[];
extern char D_0056A680[];

extern int D_00325A34;
extern int D_003258F4;
extern int D_00326404;
extern int D_00325A94;
extern int D_0032586C;
extern int D_00325ABC;
extern int D_00325D54;
extern int D_00326024;
extern int D_0032605C;
extern int D_00326164;
extern int D_0032631C;

void op_et_bindeff2_off(Chr *key);


extern u32 D_0058E93C;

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

extern char D_0056A6A0[];

AtelExpansion *AtelGetBinHdrExpand(ScrBlobQ *p);
AtelExpansionExtra *func_00138D78(ScrBlobQ *p);
float func_00138FC8(ScrBlobQ *p);

extern int D_0058E40C;
extern int D_0058E410;
extern int D_0058E414;
extern char D_0030B900[];

int func_00172FC8(int a, int b);
int func_00172F80(int a, int b);
void TkSetEventJumpMapNo(int a, int b);
void func_00139700(int a, int b, int c);

void Atel_LoadEventSeps(ScrBlobQ *p, int b, int c);
int func_00149080(ScrBlobQ *p, AtelSepHeader *hdr, int sep_only, int idx, int flag);
void AtelSetSnd3dVolumeTotalRatio(float v);
void func_00139A00(ScrBlobQ *p, int b);

int TkGetLastEventJumpId(void);
int TkGetLastEventJumpMapNo(void);
int TkGetLastEventJumpMapIdNo(void);
int TkGetLastEventJumpIndex(void);
int TkGetNowEventJumpId(void);
int TkGetNowEventJumpIndex(void);
int TkGetNowEventJumpMapNo(void);
int func_00124C88(void);
void Atel_TranslateBGSeps(int a, int b, int c);

void AtelStrCat(u8 *d, const u8 *s);

char *func_0013A7E0(AtelTextEntry *p, int i);
char *func_0013A7F8(AtelTextEntry *p, int i);
int func_0013A810(AtelTextEntry *p, int i);

extern EvGameState D_0058D450[];


extern u16 D_0058E988;
extern u16 D_0058E98A;
extern u16 D_0058E98C;
extern u16 D_0058E98E;
extern u16 D_0058E990;
extern u16 D_0058E992;
extern int D_0058E994;
/* The actor buffer stores full actors, backgrounds, lines, event lines and
   namespace-only records in that order. Each group uses a different prefix. */
#define ATEL_ACTOR_BYTES ((int)sizeof(Actor))
#define ATEL_BACKGROUND_BYTES ((int)offsetof(Actor, st558))
#define ATEL_LINE_BYTES ((int)offsetof(Actor, movements))
#define ATEL_EVENT_LINE_BYTES ((int)(offsetof(Actor, work.compact.extraPool) + sizeof(AtelExtraSignalPool *)))
#define ATEL_NAMESPACE_BYTES ((int)offsetof(Actor, h30))

extern Actor *D_0058E99C;
char *Msg_Get(int a, int b, int c);

extern AtelMessageWindow D_0058E630[][8];
extern char D_0030B8C0[];

int func_00138C68(void);

extern char D_0030B908[];
CamInfo *func_0013A2E8(ScrBlobQ *p, int k);

void func_0013A3B8(Actor *a, int b, int i, int v);


int AtelSetUpMesWin(AtelMessageWindow *e, int flags);

void TkSetEventJump(int a, int b);
int MsBattleExeClear(void);
void Sg_FadeOut(int v);
void Sg_FadeOutW(int v);
void func_00138B58(void);

extern char D_0056A6A8[];
extern char D_0056A6E0[];
extern char D_0056A6C0[];
int AtelGetMapIndex(ScrBlobQ *p, int i);

int func_0013B068(Actor *a);
int AtelGetBindPCFromID(int id);
int func_0013B098(Actor *a);
int AtelGetHideStatusFromID(int id);
int func_0013B0C0(Actor *a);
int AtelGetKeepBattlePartyFromID(int id);
int func_0013B298(ScrBlobQ *bin);
float func_0013B2D8(ScrBlobQ *bin);
int func_0013B318(Actor *a, int i);
void func_0013B328(Actor *a, int i, int v);

void AtelSetMoveArrivalRadius(Actor *a, int i, float f);



void func_0013B458(Actor *a, ScriptSpline *data);
ActorMovement *AtelGetCurMoveBlock(Actor *a);

int func_0013AF90(int id);
float func_0013B7B8(int id);
float func_0013B7E0(int id);
float func_0013B808(int id);
float func_0013B830(int id);
float func_0013B858(int id);
int AtelIsBind(int id);
int AtelIsElemBind(int id, int idx);
Chr *func_0013B150(int id);
int func_0013B1A8(int id, int idx);
int func_0013B210(int id, int idx);
void Ch_SetPos3_thunk(Chr *c, float x, float y, float z);

void Atel_SetLevelVectors(Actor *a, float x, float y, float z);
void Atel_SetLevelVectorsXZ(Actor *a, float x, float z);

void Atel_ShareMoveBlock(Actor *a, int n, int mask, int flags);

void Ch_SetPos3(Chr *c, float x, float y, float z);

void func_0013C308(int v);
void func_0013C330(void);
void Atel_RunCtrlWorkers(EvGameState *w, int a, int b);
void AtelExecCtrlEventInit(EvGameState *w, int a);
void Atel_CtrlExec(EvGameState *w);
int func_0013CA30(Actor *s, int i);
int func_0013CA50(int id, int i);
int func_0013CA80(Actor *s, int i);
int func_0013CAA0(int id, int i);
void func_0013CAD0(Actor *s, ActorBind *e, int off);
int func_0013CB48(Actor *s, ActorBind *e);
char *func_0013CBF8(Actor *s, ActorBind *e);
char *func_0013CC00(Actor *s, int off);
char *func_0013CC18(Actor *s, int i);
int func_0013CC40(Actor *s, int i);
int func_0013CC60(Actor *s, int i);
u32 func_0013CC80(Actor *s, int i);
int AtelCommandHasOperand(int v);
int AtelFetchCommandMain(int flag, u8 *p);
int AtelFetchCommand(Actor *s, ActorBind *e);
int Script_TopTwoInts(Actor *a, ScriptCtx *k);
int func_0013AB38(Actor *a, int b);

int AtelFetchStackInteger(Actor *a, ScriptCtx *ctx);

void func_0013CAF0(int id, int slot, int off);
void func_0013CB60(Actor *s, ActorBind *e, int i);
void func_0013CD40(Actor *s, ActorBind *e, int c);
void func_0013CDC8(int id, int off);

void AtelShareTurnBlock(Actor *a, int slot, int p, int q);
void AtelStartTurnBlock(Actor *a, int p, int q, int h);
void AtelExecCtrlEvent(EvGameState *w);

void Atel_StartMoveBlock(Actor *a, int p, int q, int h);

extern char D_0056A860[];
extern char D_0056A878[];
int Script_Run(Actor *a, int c, int d);
void AtelDecodeSignal(int i, int v);
void AtelExecInitFunc(EvGameState *p);



extern float D_0058E590;
int Math_InRadius(float w, float x, float y, float z);
void *AtelGetVarAdrs(Actor *a, int i);
enum AtelVarKind AtelGetVarType(Actor *s, int i);
int func_0013D0B8(Actor *s, int i);
int AtelGetValueIncValue(enum AtelVarKind kind);
void Script_PushVar(Actor *a, ScriptCtx *ctx, int idx, int v);
void func_0013D680(Actor *a, ScriptCtx *ctx, int idx);
void Script_PushVarElem(Actor *a, ScriptCtx *ctx, int idx);
int AtelGetStackCount(ScriptCtx *p);
void AtelSetStackCount(ScriptCtx *p, int v);
void AtelClearStack(ScriptCtx *p);
float func_0013D818(Actor *a);
void func_0013D830(int id, float f);
void func_0013D858(float f);
int func_0013D868(Actor *a, float w, float x, float y, float z);
int func_0013D8D0(Actor *a, float w, float x, float y, float z);
void Atel_CalcSpline(float *out, ScriptSpline *path, float f);
void func_0013D960(float *out, ScriptSpline *path, float f);
void func_0013D998(float *out, ScriptSpline *path, float f);
void func_0013D9D0(float *out, ScriptSpline *path, float f);

AtelSignal *AtelSearchReplySignal(Actor *a, ActorBind *op);

float AtelGetValueFloat(Actor *a, int idx, int v);
int AtelGetValueInteger(Actor *a, int idx, int v);

void Script_PushVarRef(Actor *a, ScriptCtx *ctx, int idx);
void *AtelGetValueAdrs(Actor *a, int idx, int n);

void Atel_SyncWorkerPos(Actor *a, ActorBind *op); /* op is forwarded by func_00140468 and unused */

void Ch_SetPos(Chr *chr, float x, float z);
void AtelSetPos(Actor *a, int flag, float x, float z);

void AtelSetPos3d(Actor *a, int flag, float x, float y, float z);

float Ch_GetRot(Chr *chr);
void Atel_SyncChrDir(Actor *a);
void Atel_SyncChrRot(Actor *a);
void func_0013E908(Actor *a);
void Atel_ApplyChrDir(Actor *a, ActorBind *op);
void Atel_TurnToPoint(Actor *a, float x, float y, float z);

int AtelDecodeCommand(int id, int c);
void AtelLinkSigWorkPrev(AtelSignalLink *p, AtelSignalLink *n);
void AtelLinkSigWorkButtom(AtelSignalLink *p, AtelSignalLink *n);
void func_001421F8(AtelSignalLink *n);
void func_00142218(Actor *a, void *n);
void AtelDeleteSignal(int id, AtelSignalLink *n);
int AtelRegistSignalMain(AtelSignalRequest *r, int x);
int AtelRegistSignal(int a, int b, int c, int d, int e);
int func_00142560(AtelSignalRequest *r);
int func_001425E0(int a, int b, int c, int d, int e);

int func_00142610(AtelSignalRequest *r);
void func_001426B8(Actor *a, AtelSignal *n);
void func_001426F0(Actor *a, AtelSignal *n);
int AtelGetRequestLevel(int id);
int AtelIsSignalQueued(int id, int x);

int func_00142988(Actor *a, int b, int c);
void AtelSkipReqLevel(int id, int x);
void AtelExecReturn(int id, int b, int c);
void AtelExecReturn2(int id, int b, int c);
void AtelExecReturnForce2(int id, int b, int c);

int func_00142988_v(Actor *a, int b, int c) __asm__("func_00142988");

void func_001458B0(int id, ScrBlobQ *bin, int aux, int index);
void AtelChangeBinaryHeader(Actor *a, ActorBind *s);

void AtelInitLevelMove(Actor *a, ActorBind *s, int n);
void AtelStartSignal(Actor *a, AtelSignal *n);

void func_00142C40(Actor *a, ActorBind *b, int n);

void func_00143270(int v);
int AtelGetBattleStatusDummyEnc(void);

int MsBattleCheck_thunk(void);
int func_00173690(void);
int func_001432E0(void);

int AtelFindFreeBreakPointer(void);
void func_00143BD0(int id);
int AtelGetMyWorkSize(int id);
void AtelClearActorLocalVars(Actor *a);
void AtelSetMyWorkAdrs(int id, char *vars);

extern int D_0058E3DC;
int AtelRequestMapCamera(ScrBlobQ *a);
void Atel_FreeLineSignals(Actor *a);
void Atel_ResetLineTable(Actor *a);


/* DEBT(TYPE): callers use only the side effects; no return-value contract recovered. */
void Atel_CheckLineCross(Actor *a, ActorBind *op, int id, AtelCrossingTarget *entry);

void Atel_GetEventActorRot(int id, float *a, float *b, float *c);
void func_00143608(int id, float x, float y, float z);
int func_00143910(int id, int b, int a);
int func_00143988(int id, int off);

void func_00143A00(int id, int slot, int a, int b, int c);
void func_00143AE8(int id, int slot);
int AtelClearBreakPointerFromPC(int id, int off);

void func_001436A8(int id, float x, float y, float z);
void func_00143748(int id, int mode, float *a, float *b, float *c);
void func_00143850(int id, int mode, float x, float y, float z);

u8 *AtelGetBattleIdAdrs(int id);
void func_00144938(int i);
void Atel_ResetMsgWindowBank(int i);
void func_00144A90(void);
int Atel_GetWindowStatus(int id);

void AtelSetSndCameraPos(void);

void func_00145E58(Actor *a);
void func_00145EC0(Actor *a, int v);

#endif
