#ifndef FFX_V6_H
#define FFX_V6_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/script_slot.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

void sceVu0AddVector(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs);

void pppDeletePObject(ScriptWork *o);

/* pppCallSlotCallback passes the argument to the callback of the object's class. */
typedef struct ParticleCallbackKey {
    s32 frameTime;
    int argument;
} ParticleCallbackKey;

extern char g_OpusForcedDrawShutDownMsg[]; /* "\n(op)\tshut down\tet forced draw !!!\n\n" */

extern char g_SaDecodeAssertZeroStr[]; /* "0" */
extern char g_SaDecodeSrcFileName[]; /* "decode.c" */

void SndStandbyBattleStream(sptr a, sptr b);
/* DEBT(CAST): callers in c_293C08 treat SndStandbyBattleStream as returning int (v0 stays reserved after the call) */
#define V6_D76F0(a, b) (EE_PROTO(int (*)(sptr, sptr), SndStandbyBattleStream)(a, b))

extern char g_OpEtEffOffSignalFmt[]; /* "(op)\tet_eff_off_signal:id(%x)\n" */
extern char g_OpEtEffSendCommonSignalFmt[]; /* "(op)\tet_eff_send_common_signal:id(0x%x),signal(0x%x)\n" */
extern char g_OpEtEffSendCommonAndSignalFmt[]; /* "(op)\tet_eff_send_common_andsignal:id(0x%x),signal(0x%x)\n" */

/* Fog of the effect models. A curve gives a value for the depth, limited to min..max. The flags of a draw request select
 * a real curve or its constant (opMdTransform). op_fog_param_set makes the fog curve as yiRender_setfogparam does. */
typedef struct OpFogCurve {
    float slope, min, offset, max;
} OpFogCurve;

typedef struct OpFogParam {
    u8 color[3];
    u8 pad3;
    float nearDepth, farDepth, amount; /* yiGetFogParam */
    OpFogCurve fog;
    OpFogCurve colorScale;
    OpFogCurve constantFog;
    OpFogCurve constantScale;
} OpFogParam;
extern OpFogParam g_OpFogParam;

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
void op_et_battle_init(struct Oef2Hdr *effect);

extern T6_PrOps g_pppPropOps[];

/* Shared packet buffer: opu_run_battle_host lends the cursor to a pool without a buffer of its own. */
extern u8 *g_OpEffectPacketBufPtr;
extern u8 *g_OpEffectPacketCursor;
extern u8 *g_OpEffectPacketEnd;
void opu_main_host(int poolIndex, int list);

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
struct T6_PSysB;
void pppDrawShapeFieldCameraEmit(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx);
void pppDrawShapeFieldCameraRender(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx, struct T6_PSysB *s);

void pppShapeCameraDisPosEmit(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx);
void pppDrawShapeCameraDisPosRender(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx, struct T6_PSysB *s);
void pppShapeCameraDisPosStep(PtEmitterB *e, PtOwnerB *o);

struct T6_PSysW;
void pppDrawShapeFieldEmit(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx);
void pppDrawShapeFieldRender(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx, struct T6_PSysW *s);
void pppDrawShapeFieldRevEmit(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx);
void pppDrawShapeFieldRevRender(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx, struct T6_PSysW *s);
void pppShapeFieldRevStep(PtEmitter *e, PtOwner *o);
void pppDrawShapeFieldStep(PtEmitter *e, PtOwner *o);

/* Resource color/visibility helpers used by op_et_astatus_effect_off. */
void opus_chara_rgba_set(Chr *chr, int rgba, s32 inBattle);
void opus_chara_status_rgb_set(Chr *chr, s32 inBattle);
extern s8 g_OpEtAstatusChangeOffFmt;

#endif
