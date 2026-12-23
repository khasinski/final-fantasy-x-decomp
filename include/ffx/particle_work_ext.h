#ifndef FFX_V6_H
#define FFX_V6_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/script_slot.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* DEBT(NAME): script work area at slot[0] reset by pppKeThCon/pppKeThCon2 */
typedef struct V6Sub {
    u8 pad0[0xC];
    int wC;
    u8 pad10[0x14];
    int w24;
    u8 pad28[4];
    int w2C;
} V6Sub;

typedef struct V6Wk {
    Pair p;
    u8 pad8[8];
    V6Sub s;
    u8 pad40[0x2C];
    int w6C;
    long d70;
    long d78;
    long d80;
    long d88;
} V6Wk;

/* ---- particle update (pppDrawShapeFieldStep, pppShapeFieldRevStep). DEBT(NAME): names guessed from the use ---- */
void sceVu0AddVector(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs);

void pppDeletePObject(ScriptWork *o);

typedef struct EvW4 {
    int w0;
    int w4;
} EvW4;

extern char g_OpusForcedDrawShutDownMsg[]; /* "\n(op)\tshut down\tet forced draw !!!\n\n" */

extern char g_SaDecodeAssertZeroStr[]; /* "0" */
extern char g_SaDecodeSrcFileName[]; /* "decode.c" */

/* DEBT(NAME): 16-byte segment records stored below a block (opd_heap_seg_size_sum): index k lives at p - k * 16,
 * the count of records is the u16 just below p */
typedef struct V6Seg {
    int start;
    int end;
    u16 h8;
    u16 next;
    u8 padC[4];
} V6Seg;

void SndStandbyBattleStream(sptr a, sptr b);
/* DEBT(CAST): callers in c_293C08 treat SndStandbyBattleStream as returning int (v0 stays reserved after the call) */
#define V6_D76F0(a, b) (EE_PROTO(int (*)(sptr, sptr), SndStandbyBattleStream)(a, b))

extern char g_OpEtEffOffSignalFmt[]; /* "(op)\tet_eff_off_signal:id(%x)\n" */
extern char g_OpEtEffSendCommonSignalFmt[]; /* "(op)\tet_eff_send_common_signal:id(0x%x),signal(0x%x)\n" */
extern char g_OpEtEffSendCommonAndSignalFmt[]; /* "(op)\tet_eff_send_common_andsignal:id(0x%x),signal(0x%x)\n" */

/* DEBT(NAME): fog/depth-like parameter block: colour bytes, near/far/limit from yiGetFogParam, derived
 * scale terms at 0x10..0x1C (op_fog_param_set) and three float vectors reset by op_fog_param_init */
typedef struct V6Env {
    u8 col[3];
    u8 pad3;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    float v20[4];
    float v30[4];
    float v40[4];
} V6Env;
extern V6Env g_OpFogParam;

void yiGetFogParam(float *x, float *y, float *z); /* as in t2.h */
void yiGetFogColor(int *v); /* as in t2.h */

void abmap_state_lerp_radius(void);
void AbmapState_MovingToTarget(void);

struct Chr;
int Ch_CheckHandle(struct Chr *chr); /* as in r1.h */

struct U4WrapKey;
void pppDrawFilterScrollStep(ScriptWork *base, struct U4WrapKey *k, T6_PrEnt *ctx);
void pppDrawFilterPacket(void *base, struct U4WrapKey *k, T6_PrEnt *ctx);

extern char g_OpEtBattleEffectFreeMsg[]; /* "(op)\top_et_battle_effect_free( battle end )\n" */
void opus_change_chrhd_battle_to_ffx(void);
void op_et_battle_init(struct Oef2Hdr *h);

extern T6_PrOps D_0036F210[];

/* DEBT(NAME): words saved/restored around opu_main_host by opu_run_battle_host */
extern u8 *g_OpEffectPacketBufPtr;
extern u8 *g_OpEffectPacketCursor;
extern u8 *g_OpEffectPacketEnd;
void opu_main_host(int a, int b);

int Ch_IdGetEffectTable(Chr *c);
extern char g_OpuBind2NoGroundIdFmt[]; /* "(op)\topu_bind2\t\tno ground id(%d)\n" */
void func_002EA328(int a) __attribute__((noreturn)); /* exit(), as in t6.h */
void DebugPrintf(char *fmt, ...); /* debug print, as in t6.h */

typedef struct EvPointSpawn {
    s32 frameTime;
    s16 groupIndex;
    ParticlePointBurst burst;
    u8 pad9[3];
    ScriptWorkRef destination;
} EvPointSpawn;

typedef struct PointSpawnState {
    u16 index;
    u16 delay;
} PointSpawnState;

enum { OP_PARTICLE_SLOTS = 0x100 };
/* Zero marks a free slot, otherwise the key combines resource index and serial. */
extern int g_OpPartSlotKeys[OP_PARTICLE_SLOTS];
extern Slot80 g_OpPartSlots[OP_PARTICLE_SLOTS];
extern u8 g_OpPartHeapBuf[];


int opus_get_weapon_index_by_chrid(int v); /* as in s6.h */

int yiDObjToOMD(sptr a, int b); /* defined in c_172DA0.c */
void op_unit_m_scale(void *m, float a);
void *opus_local_get(ScriptThread *th, ScriptSub *sub);
u16 *ope_md(ScriptThread *thread, u16 *op);

void KeVecAddRandom(float *v, float *d, int mode);
void KeVecScaleRandom(float *v, float *d, int mode);
struct T6_PObj;
struct T6_PSysB;
void pppDrawShapeFieldCameraEmit(struct T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx);
void pppDrawShapeFieldCameraRender(struct T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx, struct T6_PSysB *s);

void pppShapeCameraDisPosEmit(struct T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx);
void pppDrawShapeCameraDisPosRender(struct T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx, struct T6_PSysB *s);
void pppShapeCameraDisPosStep(PtEmitterB *e, PtOwnerB *o);

struct T6_PSysW;
void pppDrawShapeFieldEmit(struct T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx);
void pppDrawShapeFieldRender(struct T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx, struct T6_PSysW *s);
void pppDrawShapeFieldRevEmit(struct T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx);
void pppDrawShapeFieldRevRender(struct T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx, struct T6_PSysW *s);
void pppShapeFieldRevStep(PtEmitter *e, PtOwner *o);
void pppDrawShapeFieldStep(PtEmitter *e, PtOwner *o);

/* Resource color/visibility helpers used by op_et_astatus_effect_off. */
void opus_chara_rgba_set(Chr *, int, s32);
void opus_chara_status_rgb_set(Chr *, s32);
extern s8 g_OpEtAstatusChangeOffFmt;

#endif
