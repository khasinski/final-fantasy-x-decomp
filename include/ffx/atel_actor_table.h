#ifndef FFX_U0_H
#define FFX_U0_H
#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
/* ---- worker u0: chunks c_1008D8 .. c_14C478 ---- */


void ChN_AddEventMgrp(sptr a, int b);
struct SgMemHeap;
void Ch_MemRelinkBack(struct SgMemHeap *h);
void Sg_MemCheckHeap(struct SgMemHeap *h, void *b, s32 c);

extern float g_SgPlayerCameraYaw;
extern float g_SgPlayerDirOffset;
extern float g_SgPlayerStickDir;
float Sg_CameraGetYaw(void);
extern u8 g_AtelBattleMusicSetUpFlag;
extern s32 g_AtelEffectReadArg;
extern s32 g_AtelEffectStartArg;
extern char g_AtelBattleMusicQueName[];
extern char g_AtelStrEffect[];
int Atel_BattleMusicStep(s32 *st);
int Sg_IdFindTriangle(float *v);
#include "ffx/varargs.h"
#ifndef va_start /* as in va-mips.h of the period compiler */
#define va_start(ap, last) VA_START_SLOTS(ap, last, __builtin_args_info(0) >= 8 ? 0 : 8 - __builtin_args_info(0))
#endif
int vsprintf(char *buf, char *fmt, va_list ap);
/* EE timer 0 counter (hardware register) */
#define T0_COUNT (*(volatile u32 *)0x10000800) /* volatile: EE T1_COUNT (HW MMIO) */
void func_2035A80(void);
void func_20318A8(void);
void Ch_EffectPacketSetPtr(sptr v);
void Ch_EffectPacketCreateMain(ChrEnt *e);
void Sg_GsRGBAQ(int r, int g, int b, int a);
void Sg_GsPRIM(s64 v);
void Sg_GsXYZF2(int x, int y);
extern s32 g_SgVCount2;
extern ChrTextureInfo *g_ChrCurTextureLinks;
extern char g_SgMemEmptyName[];
extern char g_SgMemCheckHeapAssertName[];
extern char g_SgAlignedMallocDebugFmt[];
extern char g_SgMallocFileLineFmt[];
extern char g_SgMallocNoNameStr[];
extern char g_SgAlignedMallocResultFmt[];
extern char g_SgAlignedMallocNewlineStr[];
extern char g_SgMemChecksumErrorMsg[];
extern char g_SgMemBrokenMsg[];
int TkGetControlerBindAnalogIndex(int a, int b, int c);
void Yn_GuideMapSetDispProg(int v);
extern s32 g_SgVCount;
void TkSetVibrateMaskBit(int a, int b);
void SqsSeBlockWaveLoad(int a, int b);
int Native_019d_BindOff(Actor *a, AtelOpState *op, ScriptCtx *ctx);
extern char g_TkMsgSndSaveStb[];
extern char g_TkMsgSndSaveStbDone[];
/* Event scripts and the carry-over list use the same pair of words.
 * The low half of flags controls playback, the high half selects groups. */
typedef struct AtelSepEntry {
    s32 id, flags;
} AtelSepEntry;

typedef struct AtelSepTable {
    s32 count;
    AtelSepEntry entries[1];
} AtelSepTable;

enum {
    SEP_KEEP_ON_REMOVE = 1, SEP_BACKGROUND = 2, SEP_RESTART = 4,
    SEP_EXTRA_TRACK = 8, SEP_MUTED_MASK = 0x30, SEP_KEEP_VOLUME = 0x40,
    SEP_WATER_ONLY = 0x80, SEP_ON_SURFACE = 0x100, SEP_ON_DIVE = 0x200,
    SEP_FADE_IN = 0x400, SEP_FADE_IN_FAST = 0x800, SEP_FADE_IN_SLOW = 0x1000,
    SEP_FADE_OUT_FAST = 0x2000, SEP_FADE_OUT_SLOW = 0x4000, SEP_RETAINED = 0x8000,
    SEP_GROUP_SHIFT = 16, SEP_DEFAULT_GROUP = 1 << SEP_GROUP_SHIFT,
    SEP_OTHER_GROUPS = 0x7e << SEP_GROUP_SHIFT
};
enum {
    SEP_LOAD_LIMIT = 8, SEP_PAN_CENTER = 63, SEP_VOLUME_MAX = 127,
    SEP_FADE_SHORT = 120, SEP_FADE_NORMAL = 240, SEP_FADE_LONG = 360
};
extern AtelSepEntry g_AtelSepLoads[SEP_LOAD_LIMIT];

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
void *func_2065BA8(int a, int b, int c);
int Native_0128_WorkerInRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx);
int Atel_BattleEndDoneStep(int *state);
extern char g_AtelStrBattleEndDone[];
extern char g_AtelStrBattleEndDone2[];
void Atel_SetLevelVectorsXZ(Actor *a, float x, float z);

extern ChrVector g_SgLookVector;
extern float g_SgPlayerSpeed1;
extern float g_SgPlayerSpeed2;
extern float g_SgPlayerSpeed12;
extern float g_SgPlayerSpeed13;
void Sg_MapSaveNamesToReg(void);
extern s32 g_TkEventJumpRequest;
void TkSetupScene(int v);
void Atel_EventFrame(void);
void func_00124E70(void);
extern s8 g_HddMode;
extern char g_TkHddModeEmptyString[];
extern char g_TkMsgBattleMusic1[];
extern char g_TkMsgBattleMusic2[];
char *get_hdd_name(int a);
void Atel_ClearBindMask(int id);
u32 AtelGetBindMaskStatus(void);
void AtelSetPos(Actor *a, int flag, float x, float z);
void Atel_KickBGSepsOnFlag(ScrBlobQ *p, int v);
void Atel_ShowWaterFps(int v);
int AtelGetBinHdrExpandMusic(ScrBlobQ *p);
extern char g_AtelStrLoadMusicStart[];
extern char g_AtelStrLoadMusicSyncWait[];
extern u64 g_GsEnvTex1EntryReg;
void op_packet_add_ot_main(void *pkt, int qwc, int prio, int unused);
extern u16 g_TkVibrateMask;
void Sg_DrawSetFrame(void);
GsDmaPkt *Sg_GsEnd2(void);
void Sg_GsFRAME(int a, int b);
void Sg_GsFRAME2(int a, int b);
int Sg_GsFRAME_16(int a, int b);
void Sg_GsFRAME2_16(int a, int b);
extern struct GuideTri *g_SgIdTriangles;
extern struct GuideVtx *g_SgIdVertices;
void Sg_CalcTriangleNormal(struct GuideVtx *a, struct GuideVtx *b, struct GuideVtx *c, float *normal);
void MsCameraInit(void);
void TkRemoveScene(void);
void AtelEventSetUp(int v);
void MsCameraGetPosNow(int i, float *out);
void AtelRegistShape(int i, ShapeAnimation *animation);
int AtelGetBinHdrGuideActorCount(ScrBlobQ *p);
void Sg_RegSetString(int idx, char *str);
extern char g_ChrNameBuf[];
extern char g_ChrNameZeroString[];
extern char g_ChrFmtTypeId[];
int sprintf(char *buf, const char *fmt, ...);
float Math_AngleStep(float a, float b, float c);
#endif
