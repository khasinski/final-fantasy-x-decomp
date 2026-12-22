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
void func_0011CA28(void *payload, s32 kind);
struct GuideSrc;
void Sg_IdSetPtr(struct GuideSrc *map);
void func_0011EDD8(s32 a, s32 n);
void Sg_SjisToEucStr(s32 a, s32 b);
void Sg_IdFixupAndSet(struct GuideSrc *map);
void AtelDrawSemiTrans(void);
void TkSqsLoadWaveInfo(s32 a);
void TkLoadVibrate(void);
void func_0012EFA0(Actor *a, void *op, ScriptCtx *ctx, s32 d);
void func_0012F2F8(Actor *a, void *op, ScriptCtx *ctx, s32 d);


s32 Native_0001_SetModel(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0056_TriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx); /* v0: was (void) */
s32 Native_0132_WorkerTriggerSetActive(Actor *a, AtelOpState *op, ScriptCtx *ctx); /* v0: was (void) */
int Native_007d_MsgSelect_Poll(Actor *a, AtelOpState *op);
s32 Native_007d_MsgSelect_Result(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 func_0012F208(Actor *a, AtelOpState *op, ScriptCtx *ctx);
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
extern s32 (*D_0078E4A0)(void);
extern SgDBuffDc D_005804F0;
extern s32 D_00307F2C;
extern s32 D_00580910;
extern u8 D_00580449;
extern u8 D_0058044A;
extern u8 D_0058044B;
extern u8 D_0058044C;
extern s32 D_00580460;
extern float D_00580464;
extern float D_00580468;

s32 func_00207A80(s32 v);
s32 Math_AngleTo15Bits(float v);
s32 Math_AngleTo12Bits(float v);
float Math_AngleFrom15Bits(int a);
float Math_AngleFrom12Bits(int a);
float func_002E8370(float x);
Pair32 *func_00126C20(Actor *a, void *op, ScriptCtx *ctx); /* v0: was (void) */
void Ch_ClothReset2(void *a);
void Sg_FilterAdd(int a, int b, int c, int d);
char *Sg_MemGetStr(void *p);
s32 func_0011C6E0(s32 a, s32 b, s32 c, s32 d);
void *func_0011D420(s32 a, s32 b, u8 *c, s32 d);
extern s32 (*D_0078E518)(s32 a, s32 b);
extern u8 D_00580408;
extern struct R0Blk *D_00580918;
extern s32 D_0058091C;
extern struct R0Blk *D_005808D4;
extern void *D_0030893C;
extern u8 D_00569D40[];
extern s32 D_00580B08;
extern u8 D_00580B98[];
extern s32 D_0030890C;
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
extern s32 D_00580E4C;
extern u8 D_005803D8[];
extern s32 D_00580428;
extern s8 D_0058044D;
extern s32 D_00580454;
extern s32 D_00580440;
extern u16 D_00308940[];
void Atel_ClearSprite(s32 v);
void TkMsImportantClear(int i);
void SndMusicPlayFast(s32 v);
void AtelBindElemOff(Actor *a, s32 v);
void SndStandbyStream(s32 v);
typedef struct { u8 b0, b1, b2, b3; u16 h4, h6; } Cmd8; /* DEBT(NAME): 8-byte command record */
extern Cmd8 D_005803F8;
typedef struct { u8 b[0x40]; } Rec64; /* DEBT(NAME) */
extern Rec64 D_00580C58[];
extern Rec64 D_00580D18[];
extern s32 D_00580E70;
u8 AtelGetVoicePan(void);
u8 AtelGetVagStreamVolume(void);
void SndStartStream2(s32 a, s32 b);
void Sg_RegUploadVram(void);
extern s32 D_0057DA90;
extern s32 D_0057DA94;
extern float D_0058046C;
extern float D_00580470;
Snd3dWork *AtelGetSnd3dWork(s32 id);
void AtelCalcSound(Snd3dWork *a, int b);
void TOInitSceneMessageWindow(void);
void AtelEventRemove(void);
void Sg_MemCheck(s32 a, void *b, s32 c);
extern u8 D_0056A080[];
void TOSetAlbhedFlg(int v);
extern s8 D_0057F681;
void Sg_PlayerSetSpeed(s32 a, float v);
void AtelSetMoveArrivalRadius(Actor *a, s32 slot, float v);
extern u16 *D_00308938;
int AtelEventEffectRead(s32 v);
void Ch_SetShadeIDRelation(Chr *chr, float v, s32 frames);
s32 AtelGetElemId(s32 a, s32 v);
s32 Native_0154_SndFootOn(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0156_SndFootOff(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0162_SndKinuOn(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 Native_0164_SndKinuOff(Actor *a, AtelOpState *op, ScriptCtx *ctx);
s32 MsCameraGet(s32 a, s32 b, s32 c);
extern float D_00307EC0[];
u32 yiGetDrawMask(void);
void yiSetDrawMask(u32 mask);
void Sg_MemSetStr(void *h, u8 *s, s32 v);
void *Sg_MemGet(s32 a, s32 b, s32 c, s32 d, void *buf);
extern u8 D_00568F00[];
extern u8 D_00569320[];
void AtelSetShapeBrightness(s32 a, s32 b);
void Atel_SetSpriteAlpha(s32 a, s32 b);
void Atel_SetSpriteFlag(s32 a, s32 b);
void SndMusicMuteSet(s32 a, s32 b);
void Ch_BlkDispose(ChrParam *r);
void AtelDrawNoTrans(void);
void func_00125028(void);
extern s32 D_00580E00;
extern s32 D_005808C0;
extern s32 D_0057EAF0;
extern s32 D_0057EAF4;
extern DmaChannel *dmaGif;
extern s32 D_00580E00;
extern s32 D_00580E04;
typedef int Quad __attribute__((mode(TI))); /* DEBT(TYPE): 128-bit value (lq/sq) */
extern Quad D_00580DF0;
extern s32 D_005808B8;
extern s32 D_00308914;
extern s32 D_00580430[];
extern u8 D_00580821;
extern s32 D_00580B18;
extern s32 D_00580B1C;
extern s32 D_00580B20;
extern s32 D_00580B38[];
extern u8 D_00308908;
extern float D_0057F634;
extern float D_0057F638;
extern float D_0057F63C;
extern s32 D_0057EB8C;
void TkCdRead(s32 group, s32 index, void *buffer);
void func_002EA328(s32 a);
void tex_anim_no_set(int a, int b, int c);
void tex_anim_timer(int i, int v);

/* Data used by the newly recovered script/debug helpers. */
extern char D_00308918[];
extern char D_00569480[];
extern char D_00569770[];
extern char D_00569788[];
extern char D_0056A158[];
extern char D_0056A160[];
extern char D_0056A168[];
extern char D_0056A170[];
extern char D_0056A198[];
extern char D_0056A1A8[];
extern char D_0056A1B8[];
extern char D_0056A1C8[];
extern char D_0056A2B0[];
extern char D_0056A2C0[];
extern char D_0056A2D0[];
extern char D_0056A2E0[];
extern char D_0056A2F0[];
extern char D_0056A300[];
extern char D_0056A310[];
extern char D_0056A318[];
extern char D_00580C98[0x40];
extern char D_00580CD8[0x40];
extern char D_00580D58[0x40];
extern char D_00580D98[0x40];

extern char D_0056A088[];
extern char D_0056A098[];
extern char D_0056A0B0[];
extern char D_0056A0C0[];

/* Format strings used by the debug memory dump writer. */
extern char D_00569DF0[], D_00569DF8[], D_00569E00[], D_00569E10[];

void Ch_TextureReMapping(Chr *chr);
extern char D_005699E8[], D_005699F0[];

extern s32 D_003038F8;
extern s32 D_005808B0;

/* DEBT(TYPE): callers assume an integer result for register allocation.
 * The assembly routine stores both addresses and leaves v0 unspecified. */
int func_00123878(Vec4 *positions, Vec4 *normals);
void Ch_EffectPacketStorePoly(EffectVtx *a, EffectVtx *b, EffectVtx *c, int count);

void SG_StepChannels(Chr *chr, int mode);

#endif
