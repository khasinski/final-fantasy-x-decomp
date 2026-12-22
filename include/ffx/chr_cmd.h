#ifndef FFX_Q0_H
#define FFX_Q0_H

#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

#include "ffx/chr_misc_ext.h"

/* Callees of q0 wrappers not yet declared in funcs.h. DEBT(TYPE): argument counts/types guessed from the callee's register use. */
void Cache_Clear(void);
void Cache_ClearFast(void);
void Sg_MemFree(void *payload, s32 kind);
struct GuideSrc;
void Sg_IdSetPtr(struct GuideSrc *map);
void func_0011EDD8(s32 a, s32 n);
void Sg_SjisToEucStr(const char *src, char *dst);
void Sg_IdFixupAndSet(struct GuideSrc *map);
void AtelDrawSemiTrans(void);
void TkSqsLoadWaveInfo(s32 a);
void TkLoadVibrate(void);
void Atel_MsgNumberInputStart(Actor *a, void *op, ScriptCtx *ctx, s32 d);
void Atel_MsgSelectStart(Actor *a, void *op, ScriptCtx *ctx, s32 d);


s32 Native_0001_SetModel(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0056_TriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx); /* v0: was (void) */
s32 Native_0132_WorkerTriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx); /* v0: was (void) */
int Native_007d_MsgSelect_Poll(Actor *a, AtelOpState *op);
s32 Native_007d_MsgSelect_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Atel_MsgNumberInputResult(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 AtelGetMaxLoveParamIndex(void);
s32 AtelPushMember(void);
s32 AtelPopMember(void);
u8 AtelIsPartyBackupValid(void);
float MsCameraGetYaw(void);
s32 TOGetAlbhedFlg(void);

s32 Cache_SweepBG(s32 a);
s32 Ch_EnableSetTexture(s32 a);
void Ch_InitCircleTable(void);
void Sg_PcWrite(s32 *p, s32 a1, s32 a2);
extern s32 (*g_CdReadSyncFunc)(void);
extern SgDBuffDc g_SgDBuffDc;
extern s32 D_00307F2C;
extern s32 g_SgMemRtAddr;
extern u8 g_SgAccClearMode;
extern u8 g_SgAccClearR;
extern u8 g_SgAccClearG;
extern u8 g_SgAccClearB;
extern s32 g_SgCameraFrameCount;
extern float g_SgCameraDistance;
extern float g_SgCameraDistanceTarget;

s32 TOGetMessageInputValue(s32 v);
s32 Math_AngleTo15Bits(float v);
s32 Math_AngleTo12Bits(float v);
float Math_AngleFrom15Bits(int a);
float Math_AngleFrom12Bits(int a);
float func_002E8370(float x);
Pair32 *AtelSetVarSlotFromStack(Actor *a, void *op, ScriptCtx *ctx); /* v0: was (void) */
void Ch_ClothReset2(void *a);
void Sg_FilterAdd(int a, int b, int c, int d);
char *Sg_MemGetStr(void *p);
void *Sg_MemRealloc(s32 a, s32 b, void *c, s32 d);
void *user_mallocD(s32 a, s32 b, u8 *c, s32 d);
extern s32 (*g_CdChannelStateFunc)(s32 a, s32 b);
extern u8 g_SgFilterCmd;
extern struct R0Blk *g_SgMemMoveCur;
extern s32 g_SgMemGetTmpRtAddr;
extern struct R0Blk *g_SgMemMoveHeapStart;
extern void *D_0030893C;
extern u8 g_SgMemSrcPath[];
extern s32 g_SgCaptureGuiHide;
extern u8 g_SgIdEffectTables[];
extern s32 g_SgIdDrawMode;
void TkSetEventJump(s32 a, s32 b);
void Sg_SetFocus(s32 a, s32 b);
s32 Ch_MemMove(void);
void Ch_DisposeAll(void);
void Ch_BlkDisposeAll(void);
void Ch_DisposeAllMGRP(void);
s32 Cache_Dispose(s32 a, s32 b, s32 c); /* v0: returns -1/0/1 */
void ChangeThreadPriority(s32 tid, s32 prio);
extern ChrParam chrblk[];
ChrParam *Ch_BlkGetHandleFast(s32 id);
extern s32 g_TkSceneActive;
extern u8 g_SgFxSlots[];
extern s32 g_SgFilterActiveMask;
extern s8 g_SgDrawTarget;
extern s32 g_SgDrawTargetAddr;
extern s32 g_SgFocusMask;
extern u16 g_MathExpEaseTable[];
void Atel_ClearSprite(s32 v);
void TkMsImportantClear(int i);
void SndMusicPlayFast(s32 v);
void AtelBindElemOff(Actor *a, s32 v);
void SndStandbyStream(s32 v);
typedef struct { u8 b0, b1, b2, b3; u16 h4, h6; } Cmd8; /* DEBT(NAME): 8-byte command record */
extern Cmd8 g_SgFlashCmd;
typedef struct { u8 b[0x40]; } Rec64; /* DEBT(NAME) */
extern Rec64 g_SgMapNames[];
extern Rec64 g_SgMapDirNames[];
extern s32 D_00580E70;
u8 AtelGetVoicePan(void);
u8 AtelGetVagStreamVolume(void);
void SndStartStream2(s32 a, s32 b);
void Sg_RegUploadVram(void);
extern s32 g_SgRegDirty;
extern s32 g_SgRegFlushTimer;
extern float g_SgScreenCenterX;
extern float g_SgScreenCenterY;
Snd3dWork *AtelGetSnd3dWork(s32 id);
void AtelCalcSound(Snd3dWork *a, int b);
void TOInitSceneMessageWindow(void);
void AtelEventRemove(void);
void Sg_MemCheck(s32 a, void *b, s32 c);
extern u8 g_TkMemCheckFileName[];
void TOSetAlbhedFlg(int v);
extern s8 g_SgExecSpecialEnable;
void Sg_PlayerSetSpeed(s32 a, float v);
void AtelSetMoveArrivalRadius(Actor *a, s32 slot, float v);
extern u16 *g_SndStreamDVDPosTable;
int AtelEventEffectRead(s32 v);
void Ch_SetShadeIDRelation(Chr *chr, float v, s32 frames);
s32 AtelGetElemId(s32 a, s32 v);
s32 Native_0154_SndFootOn(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0156_SndFootOff(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0162_SndKinuOn(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0164_SndKinuOff(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 MsCameraGet(s32 a, s32 b, s32 c);
extern float g_SgCameraPos[];
u32 yiGetDrawMask(void);
void yiSetDrawMask(u32 mask);
void Sg_MemSetStr(void *h, u8 *s, s32 v);
void *Sg_MemGet(s32 a, s32 b, s32 c, s32 d, void *buf);
extern u8 g_ChrEmptyString[];
extern u8 g_ChrHeapMarkerLabel[];
void AtelSetShapeBrightness(s32 a, s32 b);
void Atel_SetSpriteAlpha(s32 a, s32 b);
void Atel_SetSpriteFlag(s32 a, s32 b);
void SndMusicMuteSet(s32 a, s32 b);
void Ch_BlkDispose(ChrParam *r);
void AtelDrawNoTrans(void);
void TkInitPadAndEventJump(void);
extern sptr D_00580E00;
extern s32 g_SgMemAlignMask;
extern s32 g_ChrShadowDirAngle;
extern s32 g_ChrShadowDirElev;
extern DmaChannel *dmaGif;
extern sptr D_00580E00;
extern sptr D_00580E04;
typedef int Quad __attribute__((mode(TI))); /* DEBT(TYPE): 128-bit value (lq/sq) */
extern Quad D_00580DF0;
extern s32 g_SgMenuPendingId;
extern s32 g_SgIdColorBySurface;
extern s32 g_SgFocusTable[];
extern u8 g_SgEffectMatrix;
extern s32 g_SgTkAntiX;
extern s32 g_SgTkAntiY;
extern s32 g_SgTkAntiB;
extern s32 g_ChrIdMapTable[];
extern u8 D_00308908;
extern float g_SgWindSpeed;
extern float g_SgWindDirH;
extern float g_SgWindDirV;
extern s32 g_ChrEffectAlpha;
void TkCdRead(s32 group, s32 index, void *buffer);
void func_002EA328(s32 a);
void tex_anim_no_set(int a, int b, int c);
void tex_anim_timer(int i, int v);

/* Data used by the newly recovered script/debug helpers. */
extern char g_TkStartMapFilePath[];
extern char g_ChrPcBattleIdlingLabel[];
extern char g_ChrDataReadSyncAssertName[];
extern char g_ChrDataReadSyncErrFmt[];
extern char g_TkMsgShout1[];
extern char g_TkMsgShout2[];
extern char g_TkMsgShout3[];
extern char g_TkMsgShout4[];
extern char g_TkMsgSndSaveInit[];
extern char g_TkMsgSndBlock[];
extern char g_TkMsgSndBlock1[];
extern char g_TkMsgSendSyncDone[];
extern char g_TkMsgSndInit[];
extern char g_TkMsgWaveInfo[];
extern char g_TkMsgWaveWithSet[];
extern char g_TkMsgSoundSave[];
extern char g_TkMsgSoundSave2[];
extern char g_TkMsgMusicInfo[];
extern char g_TkMsgShout[];
extern char g_TkMsgBattle[];
extern char g_SgMapName1[0x40];
extern char g_SgMapName2[0x40];
extern char g_SgMapDirName1[0x40];
extern char g_SgMapDirName2[0x40];

extern char g_TkCdReadMsgEventMalloc[];
extern char g_TkCdReadMsgEventMallocDone[];
extern char g_TkCdReadMsgEventRead[];
extern char g_TkCdReadMsgEventReadSync[];

/* Format strings used by the debug memory dump writer. */
extern char g_SgPathConcatFmt[], g_SgHostPrefix[], g_SgPcWriteAssertName[], g_SgPcWriteOpenErrorFmt[];

void Ch_TextureReMapping(Chr *chr);
extern char g_ChrTextureSrcFileName[], g_ChrTextureMemLabel[];

extern s32 g_SgPadPressed;
extern s32 g_SgMainPrevCount;

/* DEBT(TYPE): callers assume an integer result for register allocation.
 * The assembly routine stores both addresses and leaves v0 unspecified. */
int func_00123878(Vec4 *positions, Vec4 *normals);
void Ch_EffectPacketStorePoly(EffectVtx *a, EffectVtx *b, EffectVtx *c, int count);

void SG_StepChannels(Chr *chr, int mode);

#endif
