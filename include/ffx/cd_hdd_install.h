#ifndef FFX_U1_H
#define FFX_U1_H

#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* <stdarg.h> of the EE toolchain (not shipped with the compiler copy used here) */
#ifndef va_start
#if defined(_R5900) || defined(__R5900__)
typedef char *va_list;
#define va_start(ap, last) \
    ((ap) = ((va_list)__builtin_next_arg(last) \
             - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)))
#define va_end(ap) ((void)0)
#else
typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_end(ap) __builtin_va_end(ap)
#endif
#endif

/* ---- c_165320 ---- */

/* Little-endian file length in units of eight bytes. */
typedef struct CdPackedSize {
    u8 lo, mid, hi;
} CdPackedSize;

extern u8 *g_CdPackedSizes;

/* The installation index stores the first 0x24 bytes. The scan appends the file name. */
typedef struct HddInstallEntry {
    u8 type;
    u8 pad_01[7];
    s32 id;
    s32 offset;
    s32 size;
    u8 pad_14[0x10];
    char name[0x10];
} HddInstallEntry;

int hdd_install_check(HddInstallEntry *entries);

extern int g_CdHddInstallCount;
extern HddInstallEntry *g_CdHddInstallTable;
extern s8 g_PrintfDumpAppend;
extern u8 g_PrintfMaskMode;
extern char g_PrintfLogPath[];
extern char g_PrintfMaskString[];
extern int g_CdSearchFileInfo[4];
extern s8 g_HddPassNameF[8];
extern s8 g_HddPassNameR[8];

int sceWrite(int fd, void *buf, int size);
struct CdFileInfo;
int sceCdSearchFile(struct CdFileInfo *fp, const u8 *name);

void printf2(char *fmt, va_list ap);
void sa_printf(char *fmt, ...);


extern s8 g_PrintfOutputMode;
extern s8 g_PrintfInitDone;
extern u8 g_PrintfLogRing[0x1400];
extern int g_HddHeadCount;

/* ---- c_14D4B0 ---- */
extern u16 g_AtelNameConvTable[256]; /* character code conversion table */
extern void *g_AtelActorBuffers[2]; /* Actor work buffers. */
extern void *g_AtelBinHdrBuffers[2]; /* Loaded event files. */
void yiSetPreBgPage(int a);
void yiSetIDPage(int a);
void MovieStartFromMemory(int flags, MovieHeader *a1, int a2, MovieWork *a3, SaTaskGroup *group);
void MovieStopAndRelease(void);
void TkSetEventJumpMapNo(int a, int b);
int TkGetNowEventJumpMapNo(void);

extern u16 g_AtelNameConvTableWide[]; /* code ranges: {first, count, code[count]}..., ends with first == 0 */
int TkCheckSoftWareReset(void);

/* ---- c_14E5E0 ---- */
extern int g_TkCdSizeKBCached;
extern int D_0030BDE0[2]; /* DEBT(TYPE): reset with the buffer slots, payload still unknown. */
extern char g_AtelSummonNameBuf[];
EvGameState *AtelGetCtrlWork(int i); /* same as q1.h */
void Vibrate_UpdateVolume(void);
void TkGetVibrateVolume(int *a, int *b);
void AtelApplyPendingPage(void);
void AtelFreeActorBuffer(int i);
void Atel_NameFromLang1(u8 *src, u8 *dst);
void Atel_CheckPause(void);
void AtelExecSoftWareReset(void);
void AtelExecVibrate(int a);
void AtelExec(void);
void AtelUpdateBattleStatus(void);
void Atel_StepSprites(void);
void AtelExecSound(void);
void AtelExecEventSound(void);

extern MonsterCaptureEntry g_AtelMonsterCaptureGroups[CAPTURE_GROUP_ENTRY_COUNT];

/* ---- c_14F628 / c_150630: script opcode handlers ---- */
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
void Ch_ElemGetPos(Chr *chr, int bone, Vec4 *in, Vec4 *out); /* same as q7.h */
void Ch_BindToElemDirect(Chr *chr, Chr *target, int v);
void Ch_BindToElemDirectOfs(Chr *chr, Chr *target, int v, float x, float y, float z);
void Ch_OptposGet(Chr *chr, int index, void *dst);
s32 Ch_MotionSetLow2(Chr *chr, int a, int b, int c, int d, int e);
s32 Chr_PlayMotionInclEnd(Chr *chr, int a, int b, int c, int d, int e);
s32 Chr_PlayMotionMarks(Chr *chr, int a, int b, int c, int d, int e);
void Ch_SetRotX(Chr *chr, float angle, float v);
int Ch_DataReadSync(int h);

/* ---- c_153730: effect handles of the script effect opcodes ---- */
extern int g_MsAtelCameraIdKind1[3]; /* kind 1 */
extern int g_MsAtelCameraIdKind0[3]; /* kind 0 */
extern int g_MsAtelCameraIdKind2[3]; /* kind 2 */
extern int g_MsAtelCameraIdKind3[3]; /* kind 3 */
s32 MsCameraGet(s32 a, s32 b, s32 c);
int MsCameraFree(int h);
int AtelGetActorId(Actor *a);
void Cam_GetPos(u32 id, int which, float *x, float *y, float *z);
void Cam_GetRefPos(u32 id, int which, float *x, float *y, float *z);
void Ch_NeckSetRot(Chr *chr, float a, float b); /* same as r3.h */
void Cam_SetPolar(int h, int which, float x, float y, float z);
void Cam_AddPolar(int h, int which, float x, float y, float z);
void MsCameraSetAimPolar(int h, int which, float a, float b, float c, float d, float e, float f);
void MsCameraSetAimPolar2(int h, int which, int mode, float a, float b, float c, float d, float e, float f);

/* ---- c_154880 ---- */
float MsCameraGetRollNow(void);
float MsNearRag(float a, float b);
void MsCameraSleepFilter(int h, int which, int on);
void MsCameraSetRoll(int h, float a);
void MsCameraSetAtelYaw(int h, int which, float a, float b, float c, float d);
void MsCameraSetAct(int h, int which, int a, int b, float *v);
void MsCameraAddLineFilter(int h, int which, int mode, float a, float b, float c, float d, float e);
void MsCameraAddYFilter(int a, int b, int ceil, float lo, float hi, float k);
void MsCameraSetMoveFrame(int id, int which, int c, int total, int mode);
void MsCameraSetMoveAcc(int id, int which, int c, int t0, int t1, int t2, int h4);
void MsCameraSetMoveDivide(int id, int which, float a, float b, float c, float d);
void MsCameraSetDirVector(int id, int k, float a, float b, float c);

/* ---- c_1558A0 ---- */
void MsCameraSetFadeSkipMask(int h, int which, int v);
void MsCameraSetFocusList(int id, int which, int flags, ScriptSpline *obj, float r);
void MsCameraSetTargetPolar(int id, int which, int flags, ScriptSpline *obj, float y, float x, float z);
void MsCameraSetBtl(int h, int which, int id, int a, int b, int c, float x, float y, float z, float w);

/* ---- c_156900 ---- */
extern SplineBuffer g_BtlSplineBuf[2];
extern int g_MovieMemActive;
extern sptr g_MovieMemWorkAlloc;
extern sptr g_MovieMemDataAlloc;
extern int D_0058FE68;
extern int D_0058FE6C;
extern u8 g_MovieMemInUse;
int MsScreenMoveCheck(int h, int which);
int MsCameraCheckShake(int h, int which);
void chr_texanim_init(void);
void MsCameraSetSpline(int h, int which, ScriptSpline *var, float x, float y, int n);
void sa_task_start(int on);
int sceCdInitEeCB(int id, void *buf, int size);
extern u8 g_CdCallbackBuf[0x2000];
void MovieCdCallback(int a);
void CdEnvInit(int a);
void MsEnvInit(void);
void MsCameraShake(int h, int a, int b, int c, float f, int d, int e, int g);
void MsScreenShake2(int a, int b, int c, int d, int e, float f, int g, float f2, int h);

#endif
