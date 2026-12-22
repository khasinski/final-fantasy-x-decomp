#ifndef FFX_U0_H
#define FFX_U0_H
#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
/* ---- worker u0: chunks c_1008D8 .. c_14C478 ---- */


void ChN_AddEventMgrp(int a, int b);
struct R0Heap;
void Ch_MemRelinkBack(struct R0Heap *h);
void Sg_MemCheckHeap(struct R0Heap *h, void *b, s32 c);
void AtelActorSetUp2(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *messages, AtelTextEntry *secondary, int e, AtelDbgWork *dbg, int g);
extern float D_0057F664;
extern float D_003038F0;
extern float D_0057F670;
float Sg_CameraGetYaw(void);
extern u8 D_0058E9A0;
extern s32 D_0058E3F0;
extern s32 D_0058E3F4;
extern char D_0056ADD8[];
extern char D_0056AE90[];
int Atel_BattleMusicStep(s32 *st);
int Sg_IdFindTriangle(float *v);
int func_002F46B0(char *buf, char *fmt, char *ap);
int func_002EF240(const char *fmt, ...);
/* <stdarg.h> as ee-gcc's va-mips.h defines it for the EE EABI: the unnamed GPR arguments are saved
 * as 8-byte slots just below the incoming argument pointer. */
#ifndef va_start
typedef char *va_list;
#define va_start(ap, last) \
    ((ap) = (char *)__builtin_next_arg(last) - (__builtin_args_info(0) >= 8 ? 0 : (8 - __builtin_args_info(0)) * 8))
#define va_end(ap)
#endif
/* EE timer 0 counter (hardware register) */
#define T0_COUNT (*(volatile u32 *)0x10000800) /* volatile: EE T1_COUNT (HW MMIO) */
void func_2035A80(void);
void func_20318A8(void);
void Ch_EffectPacketSetPtr(int v);
void Ch_EffectPacketCreateMain(ChrEnt *e);
void Sg_GsRGBAQ(int r, int g, int b, int a);
void Sg_GsPRIM(s64 v);
void Sg_GsXYZF2(int x, int y);
extern s32 D_00307F34;
extern ChrTextureInfo *D_003036A8;
extern char D_00569B58[];
extern char D_00569BB0[];
extern char D_00569CE8[];
extern char D_00569D30[];
extern char D_00569D38[];
extern char D_00569D18[];
extern char D_00569D28[];
extern char D_00569BC0[];
extern char D_00569BD8[];
int TkGetControlerBindAnalogIndex(int a, int b, int c);
void Yn_GuideMapSetDispProg(int v);
extern s32 D_00307F30;
void TkSetVibrateMaskBit(int a, int b);
void func_00252768(int a, int b);
int Native_019d_BindOff(Actor *a, AtelOpState *op, ScriptCtx *ctx);
extern char D_0056A1D8[];
extern char D_0056A1E8[];
typedef struct AtelActorTable {
    s32 count;
    struct { s32 id, flags; } entries[1];
} AtelActorTable;

typedef struct AtelFootRow { s32 sound[4]; } AtelFootRow;
typedef struct AtelFootTable {
    s32 count;
    AtelFootRow rows[1];
} AtelFootTable;

AtelFootTable *AtelGetBinHdrExpandSoundFoot(ScrBlobQ *script, int kind, int index);

typedef struct AtelGuideActors {
    s32 count;
    struct {
        s32 flags;
        u16 actorId;
        u16 pad;
    } entries[1];
} AtelGuideActors;
int func_2065BA8(int a, int b, int c);
int Native_0128_WorkerInRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx);
int func_001478B8(int *state);
extern char D_0056AE78[];
extern char D_0056AE80[];
void Atel_SetLevelVectorsXZ(Actor *a, float x, float z);

extern U0Vec D_00580480;
extern float D_0057F688;
extern float D_0057F68C;
extern float D_0057F690;
extern float D_0057F694;
void func_00122BF0(void);
extern s32 D_00580E44;
void func_00124E00(int v);
void Atel_EventFrame(void);
void func_00124E70(void);
extern s8 D_005661F4;
extern char D_0056A320[];
extern char D_0056A178[];
extern char D_0056A188[];
char *get_hdd_name(int a);
void Atel_ClearBindMask(int id);
int MovieIsActive(void);
u32 AtelGetBindMaskStatus(void);
void AtelSetPos(Actor *a, int flag, float x, float z);
void Atel_KickBGSepsOnFlag(ScrBlobQ *p, int v);
void Atel_ShowWaterFps(int v);
int AtelGetBinHdrExpandMusic(ScrBlobQ *p);
extern char D_0056AF30[];
extern char D_0056AF48[];
extern u64 D_006F2D58;
void func_002B2B30(void *p, int a, int b, int c);
extern u16 D_0058F91C;
void Sg_DrawSetFrame(void);
GsDmaPkt *Sg_GsEnd2(void);
void Sg_GsFRAME(int a, int b);
void Sg_GsFRAME2(int a, int b);
void Sg_GsFRAME_16(int a, int b);
void Sg_GsFRAME2_16(int a, int b);
extern struct GuideTri *D_00308900;
extern struct GuideVtx *D_00580B2C;
void Sg_CalcTriangleNormal(struct GuideVtx *a, struct GuideVtx *b, struct GuideVtx *c, float *normal);
void MsCameraInit(void);
void TkRemoveScene(void);
void AtelEventSetUp(int v);
void MsCameraGetPosNow(int i, float *out);
void AtelRegistShape(int i, ShapeAnimation *animation);
int AtelGetBinHdrGuideActorCount(ScrBlobQ *p);
void Sg_RegSetString(int idx, char *str);
extern char D_0057DAA8[];
extern char D_005693E0[];
extern char D_005693E8[];
int func_002F0008(char *buf, const char *fmt, ...);
float Math_AngleStep(float a, float b, float c);
#endif
