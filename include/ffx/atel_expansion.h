#ifndef FFX_Q1_H
#define FFX_Q1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/actor_resources.h"

/* ======== 0x130AD8-0x145148: script-VM opcode handlers (continued) ======== */

void func_00124550(SaveData *r);
void AtelSetEffectFlag(int v);
void func_0014AA30(int v);
void SndMusicCrossStart(u32 id, int v);
void func_002D8478(int v);
void func_002D8480(int a, int v);
void func_002D8488(int a, int b);

void func_0014D960(int v);
void func_0014D970(int v);
void func_002D8508(int v);
void func_002D8510(int a, int b);
void func_0014ABD0(int v);
int func_00138BE8(void);
void AtelBindFp(Actor *a, int v, int h);
void func_0014D890(int v);
void func_00138A58(int v);
void func_00138A78(int v);

void func_002D8490(int a, int b, int c);

#define CLAMP_S8(v) ((v) < -128 ? -128 : ((v) < 128 ? (v) : 127))
#define CLAMP_U8(v) ((v) < 0 ? 0 : ((v) < 256 ? (v) : 255))

int func_001746E8(int a, int b, int c);
int yiDisposeAnimDObj(int a, int b);
void func_001747B0(int a, int b, int c);
void func_001747D0(int a, Vec4 *v);

int func_0014ACC0(int v);

/* DEBT(CAST): funcs.h declares the byte parameters as s8, the original callers pass them unextended (int) */
#define CALL_func_002D8698 ((void (*)(int, int, int))func_002D8698)
#define CALL_func_002D8700 ((void (*)(int, int, int, int))func_002D8700)

void func_00174810(int a, int b);
void MsBtlGetInit(void);
void func_0014E0A8(int a, int b);
void func_0014E160(void);
int func_0014DE28(void);
int func_001E0DE8(int v);
void func_00148780(u16 v);
void func_0014AD58(int v);
int func_0014AD88(void);
void func_0014ADB8(void);
void func_0014AE00(int a, int b);
void func_0014E068(void);
void func_0014E028(void);
void func_0014DCB8(int v);
void func_0014DC70(int v);



int func_001C0598(SaveEquipment *p);

extern s8 D_005661F4;

int func_00124530(void);
int func_0014F168(void);
void func_00138970(Actor *a, int v);
char *func_0013A8C0(int v);
int func_002F05E8(const void *a, const void *b);
void func_002D8778(int v);
void Ch_Vu1SetClipmode(Chr *chr, int v);

void func_0014D2F8(int a, int b, int c, int d, int e);
void func_0014D468(int v);
int func_0014CEB0(int v);
void func_00144D48(AtelRumbleBank *v);
void func_00173150(void);
void func_00173190(void);
void func_001731C0(int id, float a, float b, float c);
void func_00173240(void);
void func_001731E8(int a, int b, int c);
void func_002D7430(int a, s32 *b, s32 *c);
int func_002D71C0(int a);
s32 func_002D72F8(s32 *sector, s32 *count, s32 *mode, s32 id, u32 pos);

void func_0014D610(u8 *src, u8 *dst);

void func_00173208(int id, float a, float b);
void func_0014D7F0(float f);
float func_0014D7E0(void);
void TkMenuSetDummyControlerFlag(int v);
void func_002415B8(int v);
void func_001387D0(int a, int b, int c);
int func_00220F10(void);
int func_00220F20(void);
int func_0014F380(int a, int b, int on);

#define CALL_func_001BDE20 ((void (*)(int, int))func_001BDE20) /* DEBT(CAST): funcs.h declares (u8 id, int on) */

void func_00145400(void);
void func_0014AEF8(u16 v);
void func_0014AF68(int v);
int func_0014AF40(int v);
void AtelSetHelpEventFlag(int a, int b);
int AtelGetHelpEventFlag(int v);


int func_00227FD8(int a, int b);
int func_0014F228(int a, int b, int c, int d);

extern int D_0036E998[];
extern int D_0036F0E0[];
void func_001385A8(int a, int b);
void AtelSetShopRatio(int v);
void func_002415C8(int a, u8 b);
void func_0014B150(int a, int b, int c, int d);
void TkMn2SetMainFrameRatioDiff(int v);
void func_0014B188(void);
int func_0014B240(void);

void AtelSetDolby(int v);
void MsSetSaveStartGame(void);
int MsBattleReadData(void);
int TkCdReadSync(int v);
void func_0014C828(int v);
void MsChangeWeaponInvisible(int a, int b);
void func_00299B90(void);
void func_00299BA8(void);
void func_00299B78(void);

void func_00265B58(void *p);
void TOSwapInternationalEnvInit(int v);
int TOSwapInternationalEnvExec(void);
void func_001382C0(int a, float f);
int func_00138220(void);
extern AtelCallbackQueue D_0058CF48[ATEL_QUEUE_COUNT];
extern char D_0056A510[];


extern char D_0056A400[];
extern char D_0056A3E0[];
extern char D_0056A3E8[];
extern char D_0056A3F0[];
extern char D_0056A3F8[];

char *func_0014F1C0(int i);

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
void func_0011F990(int a, int b);
void func_0011FA30(int v);
void func_0014D9A0(int v);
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

void func_002D6E48(int a, int b, int c, int d);

int func_0010AE50(int v);
void func_001BCE30(void);
void MsDebugFullCommand(void);

/* DEBT(CAST): raw byte base of the record returned by func_00124828 (offsets are script-supplied) */
#define REC124828_BASE() ((char *)func_00124828())
void SndSepClearAll(void);
int func_0015A550(void);
void func_00158D60(void);

void TOSetAlbhedFlg(int v);
void func_00124528(int v);

int func_00148390(int a, int b, int c, int d);
void func_001463F0(int v);
void AtelEventRemoveForBattle(int v);
void *func_00208448(void);
void SndStartShoutStream(int a, int b, int c);

void func_2059B48(void);

#define CALL_func_00124618(v) (((void (*)(int))func_00124618)(v)) /* DEBT(CAST): funcs.h declares a u8 parameter, the original caller passes a full int */

int MsGetSaveCommandMenuPanel(int v);
int func_001BF888(int a, int b);
int func_002F0008(char *buf, const char *fmt, ...);
void func_0014D7B8(char *s);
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
void func_00125268(s32 group, s32 index, void *buffer);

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

void func_002996E0(Chr *key);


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

AtelExpansion *func_00138D60(ScrBlobQ *p);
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

void func_001397F0(ScrBlobQ *p, int b, int c);
int func_00149080(ScrBlobQ *p, AtelSepHeader *hdr, int sep_only, int idx, int flag);
void func_00136430(float v);
void func_00139A00(ScrBlobQ *p, int b);

int func_00124BC8(void);
int func_00124BE8(void);
int func_00124C08(void);
int func_00124C28(void);
int func_00124C48(void);
int func_00124CA8(void);
int TkGetNowEventJumpMapNo(void);
int func_00124C88(void);
void func_00139D48(int a, int b, int c);

void func_0013A510(u8 *d, const u8 *s);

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
char *func_0013A820(int a, int b, int c);

extern AtelMessageWindow D_0058E630[][8];
extern char D_0030B8C0[];

int func_00138C68(void);

extern char D_0030B908[];
CamInfo *func_0013A2E8(ScrBlobQ *p, int k);

void func_0013A3B8(Actor *a, int b, int i, int v);


int AtelSetUpMesWin(AtelMessageWindow *e, int flags);

void func_00124CC8(int a, int b);
int MsBattleExeClear(void);
void func_00117E18(int v);
void func_00117E08(int v);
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

void func_0013B3F8(Actor *a, int i, float f);



void func_0013B458(Actor *a, ScriptSpline *data);
ActorMovement *func_0013BCC8(Actor *a);

int func_0013AF90(int id);
float func_0013B7B8(int id);
float func_0013B7E0(int id);
float func_0013B808(int id);
float func_0013B830(int id);
float func_0013B858(int id);
int AtelIsBind(int id);
int func_0013B8C0(int id, int idx);
Chr *func_0013B150(int id);
int func_0013B1A8(int id, int idx);
int func_0013B210(int id, int idx);
void graphicPreviousLevelGetNameHash(Chr *c, float x, float y, float z);

void func_0013BCE0(Actor *a, float x, float y, float z);
void func_0013BD60(Actor *a, float x, float z);

void func_0013BF20(Actor *a, int n, int mask, int flags);

void Ch_SetPos3(Chr *c, float x, float y, float z);

void func_0013C308(int v);
void func_0013C330(void);
void func_0013C340(EvGameState *w, int a, int b);
void func_0013C710(EvGameState *w, int a);
void func_0013C920(EvGameState *w);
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
int func_0013CCA0(int v);
int func_0013CCA8(int flag, u8 *p);
int func_0013CD18(Actor *s, ActorBind *e);
int func_0013CE70(Actor *a, ScriptCtx *k);
int func_0013AB38(Actor *a, int b);

int func_0013CF40(Actor *a, ScriptCtx *ctx);

void func_0013CAF0(int id, int slot, int off);
void func_0013CB60(Actor *s, ActorBind *e, int i);
void func_0013CD40(Actor *s, ActorBind *e, int c);
void func_0013CDC8(int id, int off);

void func_0013C000(Actor *a, int slot, int p, int q);
void func_0013C170(Actor *a, int p, int q, int h);
void AtelExecCtrlEvent(EvGameState *w);

void func_0013C0E0(Actor *a, int p, int q, int h);

extern char D_0056A860[];
extern char D_0056A878[];
int func_00140B48(Actor *a, int c, int d);
void AtelDecodeSignal(int i, int v);
void AtelExecInitFunc(EvGameState *p);



extern float D_0058E590;
int func_002D4850(float w, float x, float y, float z);
void *func_0013D068(Actor *a, int i);
enum AtelVarKind func_0013D098(Actor *s, int i);
int func_0013D0B8(Actor *s, int i);
int func_0013D0D8(enum AtelVarKind kind);
void func_0013D5D8(Actor *a, ScriptCtx *ctx, int idx, int v);
void func_0013D680(Actor *a, ScriptCtx *ctx, int idx);
void func_0013D688(Actor *a, ScriptCtx *ctx, int idx);
int func_0013D790(ScriptCtx *p);
void func_0013D798(ScriptCtx *p, int v);
void func_0013D7A0(ScriptCtx *p);
float func_0013D818(Actor *a);
void func_0013D830(int id, float f);
void func_0013D858(float f);
int func_0013D868(Actor *a, float w, float x, float y, float z);
int func_0013D8D0(Actor *a, float w, float x, float y, float z);
void func_0013D928(float *out, ScriptSpline *path, float f);
void func_0013D960(float *out, ScriptSpline *path, float f);
void func_0013D998(float *out, ScriptSpline *path, float f);
void func_0013D9D0(float *out, ScriptSpline *path, float f);

AtelSignal *func_0013D7A8(Actor *a, ActorBind *op);

float func_0013D4C8(Actor *a, int idx, int v);
int func_0013D410(Actor *a, int idx, int v);

void func_0013D6D8(Actor *a, ScriptCtx *ctx, int idx);
void *func_0013D120(Actor *a, int idx, int n);

void func_0013DA08(Actor *a, ActorBind *op); /* op is forwarded by func_00140468 and unused */

void Ch_SetPos(Chr *chr, float x, float z);
void AtelSetPos(Actor *a, int flag, float x, float z);

void AtelSetPos3d(Actor *a, int flag, float x, float y, float z);

float func_00110288(Chr *chr);
void func_0013E850(Actor *a);
void func_0013E8A8(Actor *a);
void func_0013E908(Actor *a);
void func_0013E968(Actor *a, ActorBind *op);
void func_0013EB88(Actor *a, float x, float y, float z);

int AtelDecodeCommand(int id, int c);
void func_00142190(AtelSignalLink *p, AtelSignalLink *n);
void func_001421B0(AtelSignalLink *p, AtelSignalLink *n);
void func_001421F8(AtelSignalLink *n);
void func_00142218(Actor *a, void *n);
void AtelDeleteSignal(int id, AtelSignalLink *n);
int func_001422A0(AtelSignalRequest *r, int x);
int func_00142530(int a, int b, int c, int d, int e);
int func_00142560(AtelSignalRequest *r);
int func_001425E0(int a, int b, int c, int d, int e);

int func_00142610(AtelSignalRequest *r);
void func_001426B8(Actor *a, AtelSignal *n);
void func_001426F0(Actor *a, AtelSignal *n);
int AtelGetRequestLevel(int id);
int func_00142748(int id, int x);

int func_00142988(Actor *a, int b, int c);
void AtelSkipReqLevel(int id, int x);
void AtelExecReturn(int id, int b, int c);
void AtelExecReturn2(int id, int b, int c);
void func_00142F88(int id, int b, int c);

int func_00142988_v(Actor *a, int b, int c) __asm__("func_00142988");

void func_001458B0(int id, ScrBlobQ *bin, int aux, int index);
void func_00141FF0(Actor *a, ActorBind *s);

void func_00142B50(Actor *a, ActorBind *s, int n);
void func_00142070(Actor *a, AtelSignal *n);

void func_00142C40(Actor *a, ActorBind *b, int n);

void func_00143270(int v);
int func_001432B8(void);

int MsBattleCheck(void);
int func_00173690(void);
int func_001432E0(void);

int func_00143AF8(void);
void func_00143BD0(int id);
int AtelGetMyWorkSize(int id);
void func_00143C60(Actor *a);
void func_00143CD8(int id, char *vars);

extern int D_0058E3DC;
int func_00143DB8(ScrBlobQ *a);
void func_00143E18(Actor *a);
void func_00143E78(Actor *a);


/* DEBT(TYPE): callers use only the side effects; no return-value contract recovered. */
void func_0013EF90(Actor *a, ActorBind *op, int id, AtelCrossingTarget *entry);

void func_001430B0(int id, float *a, float *b, float *c);
void func_00143608(int id, float x, float y, float z);
int func_00143910(int id, int b, int a);
int func_00143988(int id, int off);

void func_00143A00(int id, int slot, int a, int b, int c);
void func_00143AE8(int id, int slot);
int func_00143B30(int id, int off);

void func_001436A8(int id, float x, float y, float z);
void func_00143748(int id, int mode, float *a, float *b, float *c);
void func_00143850(int id, int mode, float x, float y, float z);

u8 *AtelGetBattleIdAdrs(int id);
void func_00144938(int i);
void func_001449D0(int i);
void func_00144A90(void);
int func_00144AC8(int id);

void AtelSetSndCameraPos(void);

void func_00145E58(Actor *a);
void func_00145EC0(Actor *a, int v);

#endif
