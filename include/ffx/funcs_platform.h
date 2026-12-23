#ifndef FFX_FUNCS_PLATFORM_H
#define FFX_FUNCS_PLATFORM_H

#include "ffx/varargs.h"

/* ---- functions of the w11 chunks, 0x2D76C0-0x2FFDB8 ---- */
char *strcat(char *dst, const char *src);
/* Prototypes below match the C definitions in src/ where those exist; the few INCLUDE_ASM ones are libm/syscall stubs annotated per line. */
void SndStandbyStream(s32 v);
int SndStraightStreamNextHalf(void);
void SndStartBattleStream(int a, int b, int c);
void SndStopStream(void);
void SndStopBattleStream(void);
u32 func_002D7970(void);
void SndSepPlaySimple(int handle);
void SndSepPlay(int handle, int a, int b);
void SndSepVolumeDirect(int handle, int a);
void SndSepPanDirect(int handle, int a);
void SndSepVolumeTranslate(int handle, int a, int b);
void SndSepVolumeFadeOut2(int handle, int a);
void SndSepPanTranslate(int handle, int a, int b);
void SndSepStop(int handle);
void SndSepClearAll(void);
void func_002D7C28(int unused);
void SndSepClear(int handle);
int SndSyncTrans(int a);
int SndSyncWaveTrans(int a);
void SndSepTrans(void *a, int b);
void SndSepTransNonblock(void *a, int b);
void SndSepTransSepOnly(void *a, int b);
void SndStandbySepWave(void);
void SndSortCommonWave(void *p);
void SndSortCommonWaveWithSet(void *p);
int SndGetWaveSize(SqsBankHdr *bank);
int SndGetSepNumber(SepHeader *sep);
int SndGetSepSize(SepHeader *sep);
void SndInitWork(void);
void SqsBattleWaveDataSend(SqsBankHdr *bank, int unusedSize);
void SndStandbyBattleWave(SqsBankHdr *bank, int size);
void SndMusicStandby(SqsMusicHeader *music, int size);
int SndGetBattleMusicDataSize(void);
int SndSyncMusicStandby(int a);
void SndMusicStart(u32 id);
void SndMusicPhraseStart(u32 id, int a);
void SndMusicMultiStart(u32 id);
void SndMusicVolumeFadeOut(u32 id, int b);
void SndSepVolumeFadeOut(int handle, int a);
void SndMusicCrossStart(u32 id, int a);
void SndVagStreamVolumeDirect(int a);
void SndVagStreamVolumeTranslate(int a, int b);
void SndMusicStop(u32 id);
void SndMusicClear(u32 id);
int SndDataSendSync(int a);
void SndMusicVolumeTranslate(u32 id, int b, int c);
void SndMusicVolumeDirect(u32 id, int a);
int SndIsSepPlay(int handle);
void SndSePitchDirect(int handle, s8 a, int b);
void SndSePitchTranslate(int handle, int a, s8 b, int c);
void SndSpuMemorySortSwitch(int a);
u8 SndGetSpuMemorySortSwitch(void);
int SndSqsIopSoundSystemStatus(void);
int SndSqsReportIopSoundStatus(int i);
void func_002D8870(int a, int b);
int SndGetBattleWaveSendFlags(void);
int SndGetBattleWaveSendBlockedFlags(void);
void TkMcSetDebugLock(int v);
int TkMcGetDebugLock(void);
void TkMcSetLoadFilePos(int i, int v);
int TkMcGetLoadFilePos(int i);
int MenuSave_McSync(int mode, int *command, int *result);
int TkMcSeek(int a, int b, int c);
int MenuSave_McWrite(int fd, void *buffer, int size);
int TkMcRead(int fd, void *buffer, int size);
int TkMcOpen(const char *path, int flags);
int TkMcMkdir(const char *path);
int TkMcGetEntSpace(const char *path);
int TkMcGetDir(const char *name, int flags, int maxent, McTblGetDir *table);
void TkMcMakeFilePath(char *dst, char *format, int index);
void TkMcMakePath(char *dst, char *format);
int TkMcFlush(int a);
int TkMcClose(int a);
void TkMcSetExecPort(int v);
int TkMcGetExecPort(void);
int TkMcGetInfo(int port, u32 *type, u32 *free, u32 *format);
void TkMcResetPorts(void);
void func_002D9188(void);
void TkDebugTagPrintNop(char *unusedFmt, char *unusedName, int unusedLen);
int TkParseLast2Digits(const char *s);
int TkGetIopModLoadedMask(void);
int FFXGetHddEnable(void);
int TkCopyIopModuleArgs(char *dst, const char *src);
int TkIsDebug(void);
s8 FFXIsPC(void);
s8 FFXIsDebug(void);
void FFXSetDebug(int on);
void TkSetLang(int v);
s8 TkGetLang(void);
int FFXGetLang(void);
int FFXGetVideoMode(void);
u8 FFXGetAsiaMode(void);
void FFXSetAsiaMode(int v);
int FFXGetDefaultEventMode(void);
GsGParam *sceGsGetGParam(void);
int sceGsSwapDBuff(SgDBuff *base, int side);
int sceGsSwapDBuffDc(SgDBuffDc *base, int side);
void memclr(u8 *p, int n);
int sceDevVu0CheckBusy(void *buf);
int sceVuCheckBusy(void);
void sceVu0ApplyMatrix(void *dst, const void *matrix, const void *src);
void sceVu0InversMatrix(void *dst, const void *src);
void sceVu0TransMatrix(Blk64 *dst, Blk64 *src, float *offset);
void sceVu0RotMatrix(void *m, void *src, float *v);
void sceVu0NormalLightMatrix(float *m, void *r0, void *r1, void *r2);
void sceVu0LightColorMatrix(Vec4 *m, void *r0, void *r1, void *r2, void *r3);
void sceVu0RotTransPers(void *a, void *b, void *c, int flag);
double cos(double x); /* newlib libm sin (s_sin.c) */
double fabs(double x); /* newlib libm fabs (s_fabs.c) */
int finite(double x); /* newlib libm finite (s_finite.c) */
int isnan(double x); /* newlib libm isnan (s_isnan.c) */
float copysignf(float x, float y); /* newlib libm copysignf (sf_copysign.c) */
double sin(double x); /* newlib libm cos (s_cos.c) */
float atanf(float x); /* newlib libm atanf (sf_atan.c) */
float fabsf(float x); /* newlib libm fabsf (sf_fabs.c) */
int isnanf(float x); /* newlib libm isnanf (sf_isnan.c) */
double __pack_d(fp_number_type *src); /* libgcc fp-bit.c pack_d */
void __unpack_d(FLO_union_type *src, fp_number_type *dst); /* libgcc fp-bit.c unpack_d */
fp_number_type *_fpadd_parts_d(fp_number_type *a, fp_number_type *b, fp_number_type *tmp); /* libgcc fp-bit.c _fpadd_parts */
double dpadd(double arg_a, double arg_b); /* libgcc fp-bit.c __adddf3 */
double dpsub(double arg_a, double arg_b); /* libgcc fp-bit.c __subdf3 */
double dpdiv(double arg_a, double arg_b); /* libgcc fp-bit.c __divdf3 */
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b); /* libgcc fp-bit.c __fpcmp_parts_d */
int dpcmp(double arg_a, double arg_b); /* libgcc fp-bit.c __cmpdf2 */
double litodp(int arg_a); /* libgcc fp-bit.c __floatsidf (si_to_float) */
int dptoli(double arg_a); /* libgcc fp-bit.c __fixdfsi */
unsigned int dptoul(double arg_a); /* libgcc fp-bit.c __fixunsdfsi */
double __negdf2(double arg_a); /* libgcc fp-bit.c __negdf2 */
double __make_dp(fp_class_type class, unsigned int sign, int exp, fractype frac); /* libgcc fp-bit.c __make_dp */
float dptofp(double arg_a); /* libgcc fp-bit.c __truncdfsf2 */
float __pack_f(fp_number_sf *src); /* libgcc fp-bit.c pack_f */
void __unpack_f(float *src_f, fp_number_sf *dst); /* libgcc fp-bit.c unpack_f */
fp_number_sf *_fpadd_parts_f(fp_number_sf *a, fp_number_sf *b, fp_number_sf *tmp); /* libgcc fp-bit.c _fpadd_parts (single) */
float fpadd(float arg_a, float arg_b); /* libgcc fp-bit.c __addsf3 */
float fpsub(float arg_a, float arg_b); /* libgcc fp-bit.c __subsf3 */
float fpmul(float arg_a, float arg_b); /* libgcc fp-bit.c __mulsf3 */
float fpdiv(float arg_a, float arg_b); /* libgcc fp-bit.c __divsf3 */
int __fpcmp_parts_f(fp_number_sf *a, fp_number_sf *b); /* libgcc fp-bit.c __fpcmp_parts_f */
int fpcmp(float arg_a, float arg_b); /* libgcc fp-bit.c __cmpsf2 */
float sitofp(int arg_a); /* libgcc fp-bit.c __floatsisf (si_to_float) */
int fptosi(float arg_a); /* libgcc fp-bit.c __fixsfsi */
unsigned int fptoui(float arg_a); /* libgcc fp-bit.c __fixunssfsi */
float __negsf2(float arg_a); /* libgcc fp-bit.c __negsf2 */
float __make_fp(fp_class_type class, unsigned int sign, int exp, unsigned int frac); /* libgcc fp-bit.c __make_fp */
double fptodp(float arg_a); /* libgcc fp-bit.c __extendsfdf2 */
double atof(const char *s);
int atoi(const char *s);
long atol(const char *s);
void bzero(u8 *p, u32 n);
W11Reent *__errno(void); /* DEBT(NAME): __getreent guess: returns _impure_ptr */
void _cleanup_r(W11Reent *r);
void _cleanup(void);
char *_getenv_r(W11Reent *r, const char *name);
void __malloc_lock(W11Reent *ptr); /* __malloc_lock */
void __malloc_unlock(W11Reent *ptr); /* __malloc_unlock */
void srand(u32 seed);
int rand(void);
int lflush(W11File *fp);
int __sclose(void *cookie);
float strtodf(const char *s, char **end);
int _system_r(W11Reent *ptr, int fd);
int vprintf(const char *fmt, va_list ap);
void __env_lock(W11Reent *ptr); /* __env_lock */
void __env_unlock(W11Reent *ptr); /* __env_unlock */
W11Bigint *_i2b(W11Reent *r, int i);
int isinf(double x); /* newlib libm isinf (s_isinf.c) */
int open(const char *path, int flags, int mode);
int kill(int a, int b);
int func_002F8B38(void);
int func_002F8B60(void);
void iSyncDCache(u32 a, u32 b);
void iEnableIntc(void);
void iDisableIntc(void);
void iEnableDmac(void);
void iDisableDmac(void);
int kCopy(u32 *dst, u32 *src, u32 n);
int sceDeci2Close(int a);
int sceDeci2ReqSend(int a, s8 b);
int sceDeci2Poll(int a);
int sceDeci2ExRecv(int a, int b, u16 c);
int sceDeci2ExSend(int a, int b, u16 c);
int sceDeci2ExReqSend(int a, s8 b);
int sceDeci2ExLock(int a);
int sceDeci2ExUnLock(int a);
int kputs(int a);
void QueuePeekWriteDone(W11Ring *q);
void QueuePeekReadDone(W11Ring *q);
void serialPutchar(int c);
void _set_sreg(void *packet, void *context);
void _change_addr(void *packet, void *context);
int _sceFsWaitS(int id); /* id unused by the body; callers pass a request number */
void _sceFsSigSema(void);
int sceRemove(const char *a);
int sceRmdir(const char *a);
int sceDelDrv(const char *a);
int sceChdir(const char *a);
int sceUmount(const char *a);
int sceSifLoadModuleBuffer(int a, int b, int c);
int sceSifLoadStartModuleBuffer(int a, int b, int c, int *d);
int sceSifLoadModule(const char *path, int arglen, const char *args);
int sceSifLoadStartModule(const char *path, int arglen, const char *args, int *res);
int sceSifLoadElfPart(const char *a, const char *b, int c);
/* Callees below are partly INCLUDE_ASM. For those, argument count, void/int return and pointer-vs-int were read from the disassembly; widths stay `int` (narrowing parameters to u8/u16 changes caller codegen, tested). Prototypes that still disagree with the asm carry their own DEBT(TYPE). */
int TkCheckPlayVoice(void);
SqsStreamStatus *SqsStraightStreamingRecord(void);
int SqsMusicDataSend(SqsMusicHeader *music);
void SqsSeSeparateDataSend(void *a, int b, int c);
void SqsSePitchTranslate(int a, int b, int c, s32 d, int e);
int SqsStraightStreamingNextHalf(void);
void SndRegistNowPlayMusic(int id);
void SndSetWaveData(void *p);
void Sg_SetDispTkAnti(SgDispEnv *env);
void sceGsPutDispEnv(SgDispEnv *env);
void sceGsSetDefDispEnv(SgDispEnv *disp, s16 psm, s16 w, s16 h, s16 dx, s16 dy);
int sceGsSetDefDrawEnv(SgDrawEnv *p, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm);
int sceGsSetDefDrawEnv2(SgDrawEnv *p, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm);
int sceGsPutDrawEnv(void *p);
int sceMcClose(int a);
int sceMcSeek(int a, int b, int c);
int sceMcChdir(int port, int slot, const char *path, char *dst);
int sceMcDelete(int port, int slot, const char *path);
int sceMcRename(int port, int slot, const char *path, const char *dst);
int sceMcOpen(int port, int slot, const char *path, int flags);
int sceMcMkdir(int port, int slot, const char *path);
int sceMcGetEntSpace(int port, int slot, const char *path);
int sceMcRead(int fd, void *buffer, int size);
int sceMcWrite(int fd, void *buffer, int size);
int sceMcFlush(int a);
int fflush(W11File *fp); /* newlib fflush */
int _fwalk(W11Reent *r, int (*function)(W11File *)); /* newlib _fwalk */
char *_findenv_r(W11Reent *r, const char *name, int *offset); /* newlib _findenv_r */
double strtod(const char *s, char **end); /* newlib strtod: _strtod_r(_REENT, ...) */
long strtol(const char *s, char **end, int base); /* newlib strtol: _strtol_r(_REENT, ...) */
int vfprintf(W11File *fp, const char *fmt, void *ap);
int _close_r(void *a, int b);
W11Bigint *_Balloc(W11Reent *r, int k);
void func_002F8000(int a);
void _iEnableIntc(void);
void _iDisableIntc(void);
void _iEnableDmac(void);
void _iDisableDmac(void);
int Deci2Call(int num, void *args); /* DEBT(NAME): kernel call dispatcher guess */
void _sceSDC(int a, int b);
int kputchar(int c);
void _sceFsSemInit(void);
int _sceCallCode(const char *a, int b);
int _sceSifLoadModuleBuffer(int a, int b, int c, int *d);
int _sceSifLoadModule(const char *path, int arglen, const char *args, int *res, int rpc);
int _sceSifLoadElfPart(const char *a, const char *b, int c, int d);

/* Development code at 0x02000000 and above; it is not on the disc. */
void func_20591E8(void);
void func_20592B0(void);
void func_206DC28(void);
void func_20318C8(void *dma, void *packet);
void func_202A528(void);
void func_202CF08(char *command, ...);

/* SDK and C library */
void *memcpy(void *dst, const void *src, __SIZE_TYPE__ size);
int memcmp(const void *a, const void *b, int size); /* memcmp */
int strcmp(const void *a, const void *b); /* strcmp */
int printf(const char *format, ...); /* printf */
s32 sceOpen(const char *name, s32 flags, ...);
s32 sceRead(s32 fd, void *buf, s32 size);
s32 sceWrite(s32 fd, void *buf, s32 size);
int sceDevctl(char *dev, int cmd, void *arg, int arglen, void *buf, int buflen);
s32 CreateThread(ThreadParam *param);
void StartThread(s32 thread, void *arg);
int sceCdSync(int mode);
s32 sceCdStandby(void);
int sceCdGetDiskType(void);
int sceCdSeek(int lsn);
int sceCdReadClock(void *clock);
void *sceCdPOffCallback(void (*callback)(int), int arg);
u32 sceIpuSync(int mode, int timeout); /* the function does not read the timeout */
int sceMcSync(int mode, int *command, int *result);
int scePadInfoComb(int port, int slot, int actuator, int element);
int scePadPortClose(int port, int slot);
int sceGsSyncV(int mode); /* the function does not read the mode */
int sceGsSetDefLoadImage(void *image, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h);
int sceGsExecLoadImage(void *image, void *src);

#endif /* FFX_FUNCS_PLATFORM_H */
