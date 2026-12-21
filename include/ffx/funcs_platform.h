#ifndef FFX_FUNCS_PLATFORM_H
#define FFX_FUNCS_PLATFORM_H

/* ---- functions of the w11 chunks, 0x2D76C0-0x2FFDB8 ---- */
char *func_002F032C(char *dst, const char *src);
/* Prototypes below match the C definitions in src/ where those exist; the few INCLUDE_ASM ones are libm/syscall stubs annotated per line. */
int func_002D76C0(void);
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
void func_002D7C28(int unused);
void SndSepClear(int handle);
int SndSyncTrans(int a);
int SndSyncWaveTrans(int a);
void SndSepTrans(void *a, int b);
void SndSepTransNonblock(void *a, int b);
void SndSepTransSepOnly(void *a, int b);
void SndSortCommonWave(void *p);
void SndSortCommonWaveWithSet(void *p);
int func_002D8040(SqsBankHdr *bank);
int SndGetSepNumber(SepHeader *sep);
int func_002D8038(SepHeader *sep);
void func_00251E08(SqsBankHdr *bank, int unusedSize);
void SndStandbyBattleWave(SqsBankHdr *bank, int size);
void SndMusicStandby(SqsMusicHeader *music, int size);
int func_002D8110(void);
int SndSyncMusicStandby(int a);
void SndMusicStart(u32 id);
void SndMusicPhraseStart(u32 id, int a);
void SndMusicMultiStart(u32 id);
void SndMusicVolumeFadeOut(u32 id, int b);
void SndSepVolumeFadeOut(int handle, int a);
void SndVagStreamVolumeDirect(int a);
void SndVagStreamVolumeTranslate(int a, int b);
void SndMusicStop(u32 id);
void SndMusicClear(u32 id);
void SndDataSendSync(int a);
void SndMusicVolumeTranslate(u32 id, int b, int c);
void SndMusicVolumeDirect(u32 id, int a);
int SndIsSepPlay(int handle);
void SndSePitchDirect(int handle, s8 a, int b);
void SndSePitchTranslate(int handle, int a, s8 b, int c);
void SndSpuMemorySortSwitch(int a);
u8 SndGetSpuMemorySortSwitch(void);
int func_002D87A0(void);
int SndSqsReportIopSoundStatus(int i);
int func_002D8878(void);
int func_002D8898(void);
void func_002D89C8(int v);
int func_002D89D8(void);
void TkMcSetLoadFilePos(int i, int v);
int TkMcGetLoadFilePos(int i);
int func_002D8BB8(int a, int b, int c);
int func_002D8C78(int fd, void *buffer, int size);
int func_002D8CD0(int fd, void *buffer, int size);
int TkMcOpen(const char *path, int flags);
int func_002D8D90(const char *path);
int func_002D8DE8(const char *path);
int TkMcGetDir(const char *name, int flags, int maxent, McTblGetDir *table);
void func_002D9198(char *dst, char *format, int index);
void func_002D9208(char *dst, char *format);
int func_002D8F10(int a);
int func_002D8FA0(int a);
void TkMcSetExecPort(int v);
int func_002D9040(void);
void TkMcResetPorts(void);
void func_002D9188(void);
void func_002D9190(char *unusedFmt, char *unusedName, int unusedLen);
int TkParseLast2Digits(const char *s);
int func_002D92B8(void);
int func_002D92C8(void);
int func_002D9328(char *dst, const char *src);
int TkIsDebug(void);
s8 FFXIsPC(void);
s8 FFXIsDebug(void);
void func_002D9778(int on);
void func_002D97A0(int v);
s8 TkGetLang(void);
int FFXGetLang(void);
int FFXGetVideoMode(void);
u8 FFXGetAsiaMode(void);
void FFXSetAsiaMode(int v);
GsGParam *sceGsGetGParam(void);
int sceGsSwapDBuff(SgDBuff *base, int side);
int func_002DB640(SgDBuffDc *base, int side);
void func_002DB6A0(u8 *p, int n);
double func_002E7C30(double x); /* newlib libm fabs (s_fabs.c) */
int func_002E7C68(double x); /* newlib libm finite (s_finite.c) */
int func_002E7E60(double x); /* newlib libm isnan (s_isnan.c) */
float func_002E8618(float x, float y); /* newlib libm copysignf (sf_copysign.c) */
float func_002E8730(float x); /* newlib libm fabsf (sf_fabs.c) */
int func_002E8838(float x); /* newlib libm isnanf (sf_isnan.c) */
double func_002EB7A0(fp_number_type *src); /* libgcc fp-bit.c pack_d */
void func_002EB8D0(FLO_union_type *src, fp_number_type *dst); /* libgcc fp-bit.c unpack_d */
fp_number_type *func_002EB970(fp_number_type *a, fp_number_type *b, fp_number_type *tmp); /* libgcc fp-bit.c _fpadd_parts */
double func_002EBBB0(double arg_a, double arg_b); /* libgcc fp-bit.c __adddf3 */
double func_002EBC08(double arg_a, double arg_b); /* libgcc fp-bit.c __subdf3 */
double func_002EBF18(double arg_a, double arg_b); /* libgcc fp-bit.c __divdf3 */
int func_002EC080(fp_number_type *a, fp_number_type *b); /* libgcc fp-bit.c __fpcmp_parts_d */
int func_002EC198(double arg_a, double arg_b); /* libgcc fp-bit.c __cmpdf2 */
double func_002EC1E8(int arg_a); /* libgcc fp-bit.c __floatsidf (si_to_float) */
int func_002EC2A0(double arg_a); /* libgcc fp-bit.c __fixdfsi */
unsigned int func_002EC338(double arg_a); /* libgcc fp-bit.c __fixunsdfsi */
double func_002EC3D8(double arg_a); /* libgcc fp-bit.c __negdf2 */
double func_002EC410(fp_class_type class, unsigned int sign, int exp, fractype frac); /* libgcc fp-bit.c __make_dp */
float func_002EC440(double arg_a); /* libgcc fp-bit.c __truncdfsf2 */
float func_002EC498(fp_number_sf *src); /* libgcc fp-bit.c pack_f */
void func_002EC5A8(float *src_f, fp_number_sf *dst); /* libgcc fp-bit.c unpack_f */
fp_number_sf *func_002EC638(fp_number_sf *a, fp_number_sf *b, fp_number_sf *tmp); /* libgcc fp-bit.c _fpadd_parts (single) */
float func_002EC870(float arg_a, float arg_b); /* libgcc fp-bit.c __addsf3 */
float fpsub(float arg_a, float arg_b); /* libgcc fp-bit.c __subsf3 */
float func_002EC930(float arg_a, float arg_b); /* libgcc fp-bit.c __mulsf3 */
float func_002ECB28(float arg_a, float arg_b); /* libgcc fp-bit.c __divsf3 */
int func_002ECC88(fp_number_sf *a, fp_number_sf *b); /* libgcc fp-bit.c __fpcmp_parts_f */
int func_002ECDA0(float arg_a, float arg_b); /* libgcc fp-bit.c __cmpsf2 */
float sitofp(int arg_a); /* libgcc fp-bit.c __floatsisf (si_to_float) */
int fptosi(float arg_a); /* libgcc fp-bit.c __fixsfsi */
unsigned int func_002ECF38(float arg_a); /* libgcc fp-bit.c __fixunssfsi */
float func_002ECFD0(float arg_a); /* libgcc fp-bit.c __negsf2 */
float func_002ED008(fp_class_type class, unsigned int sign, int exp, unsigned int frac); /* libgcc fp-bit.c __make_fp */
double func_002ED038(float arg_a); /* libgcc fp-bit.c __extendsfdf2 */
double func_002ED078(const char *s);
int func_002ED098(const char *s);
long func_002ED0C0(const char *s);
void func_002ED0E0(u8 *p, u32 n);
W11Reent *func_002ED118(void); /* DEBT(NAME): __getreent guess: returns _impure_ptr */
void _cleanup_r(W11Reent *r);
void func_002ED4F0(void);
char *func_002EE268(W11Reent *r, const char *name);
void func_002EF190(W11Reent *ptr); /* __malloc_lock */
void func_002EF198(W11Reent *ptr); /* __malloc_unlock */
void func_002EFD68(u32 seed);
int func_002EFD78(void);
int func_002EFDA8(W11File *fp);
int func_002F0258(void *cookie);
float func_002F1D50(const char *s, char **end);
int func_002F20B0(W11Reent *ptr, int fd);
int func_002F4680(const char *fmt, void *ap);
void func_002F5CB8(W11Reent *ptr); /* __env_lock */
void func_002F5CC0(W11Reent *ptr); /* __env_unlock */
W11Bigint *_i2b(W11Reent *r, int i);
int func_002F7478(double x); /* newlib libm isinf (s_isinf.c) */
int func_002F89F8(const char *path, int flags, int mode);
int func_002F8B10(int a, int b);
int func_002F8B38(void);
int func_002F8B60(void);
void func_002F8CB0(u32 a, u32 b);
void func_002F8FA8(void);
void func_002F8FC8(void);
void func_002F8FE8(void);
void func_002F9008(void);
int func_002F9048(u32 *dst, u32 *src, u32 n);
int func_002F9510(int a);
int func_002F9538(int a, s8 b);
int func_002F9568(int a);
int func_002F9590(int a, int b, u16 c);
int func_002F95C8(int a, int b, u16 c);
int func_002F9600(int a, s8 b);
int func_002F9630(int a);
int func_002F9658(int a);
int func_002F9680(int a);
void QueuePeekWriteDone(W11Ring *q);
void QueuePeekReadDone(W11Ring *q);
void func_002F9CB0(int c);
void func_002FA540(void *packet, void *context);
void func_002FA560(void *packet, void *context);
int _sceFsWaitS(int id); /* id unused by the body; callers pass a request number */
void _sceFsSigSema(void);
int sceRemove(const char *a);
int sceRmdir(const char *a);
int sceDelDrv(const char *a);
int sceChdir(const char *a);
int sceUmount(const char *a);
int sceSifLoadModuleBuffer(int a, int b, int c);
int sceSifLoadStartModuleBuffer(int a, int b, int c, int *d);
int sceSifLoadModule(int a, int b, int c);
int sceSifLoadStartModule(int a, int b, int c, int *d);
int sceSifLoadElfPart(const char *a, const char *b, int c);
/* Callees below are partly INCLUDE_ASM. For those, argument count, void/int return and pointer-vs-int were read from the disassembly; widths stay `int` (narrowing parameters to u8/u16 changes caller codegen, tested). Prototypes that still disagree with the asm carry their own DEBT(TYPE). */
int func_0014AC20(void);
SqsStreamStatus *func_002531B0(void);
int SqsMusicDataSend(SqsMusicHeader *music);
void SqsSeSeparateDataSend(void *a, int b, int c);
void func_00252AB8(int a, int b, int c, s32 d, int e);
int func_00252FA8(void);
void SndRegistNowPlayMusic(int id);
void SndSetWaveData(void *p);
void func_0011FC58(SgDispEnv *env);
void sceGsPutDispEnv(SgDispEnv *env);
void func_002D9AB0(SgDispEnv *disp, s16 psm, s16 w, s16 h, s16 dx, s16 dy);
int func_002D9EA8(SgDrawEnv *p, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm);
int func_002DB460(SgDrawEnv *p, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm);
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
int func_002ED230(W11File *fp); /* newlib fflush */
int func_002EE058(W11Reent *r, int (*function)(W11File *)); /* newlib _fwalk */
char *func_002EE148(W11Reent *r, const char *name, int *offset); /* newlib _findenv_r */
double func_002F1D20(const char *s, char **end); /* newlib strtod: _strtod_r(_REENT, ...) */
long func_002F2078(const char *s, char **end, int base); /* newlib strtol: _strtol_r(_REENT, ...) */
int func_002F2250(W11File *fp, const char *fmt, void *ap);
int func_002F4878(void *a, int b);
W11Bigint *_Balloc(W11Reent *r, int k);
void func_002F8000(int a);
void _iEnableIntc(void);
void _iDisableIntc(void);
void _iEnableDmac(void);
void _iDisableDmac(void);
int Deci2Call(int num, void *args); /* DEBT(NAME): kernel call dispatcher guess */
void func_002F8B88(int a, int b);
int func_002F9BC8(int c);
void _sceFsSemInit(void);
int _sceCallCode(const char *a, int b);
int _sceSifLoadModuleBuffer(int a, int b, int c, int *d);
int _sceSifLoadModule(int a, int b, int c, int *d, int e);
int _sceSifLoadElfPart(const char *a, const char *b, int c, int d);

#endif /* FFX_FUNCS_PLATFORM_H */
