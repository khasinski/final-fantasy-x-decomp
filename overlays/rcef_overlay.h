#ifndef FFX_RCEF_OVERLAY_H
#define FFX_RCEF_OVERLAY_H

#include "common.h"
#include "ffx/rcef_obj.h"
#include "ffx/oef2.h"
#include "ffx/rc_bg_ext.h"

extern RcefMainCtx D_00313CB0;
extern s32 D_00313E50;

void rcefMainInit(struct RcefMainCtx *o, int a1, u8 *a2, sptr a3, int t0, u8 *t1, int t2, int *t3, struct HeapMgr *env);
void rcefMainSetEnv(RcefMainCtx *ctx);
void rcefMainSetEnv2(RcefMainCtx *ctx);
void rcefMainProcRunAfter(RcefMainCtx *ctx);
RcefObj *rcefMainCreateTask(RcefMainCtx *ctx, W3TaskFn fn);

/* The scheduler links the task at the start of the new effect object. */
static inline W3Task *RcefStartTask(RcefMainCtx *ctx, W3TaskFn fn)
{
    return &rcefMainCreateTask(ctx, fn)->task;
}
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int idx, int sub);
void rcefObjAttachChr(RcefObj *o, int chr_id, int optpos);
void rcefObjAttachChrOpt(RcefObj *o, int chr_id, int bone);
void rcefObjSetMode(RcefObj *o, u32 flags);
void rcefEffectReady(int ready);
void rcefResetCasterMotion(void);
void rcefSetMotion(int chr_id, int motion_id);
void rcefColorSet(unsigned char r, unsigned char g, unsigned char b, unsigned char a, int frames);
void rcefColorSwap(void);
void rcefSetDamage(int chr_id, int a1);
void rcefPlaySe(int se_id);
void rcefPlayStream(int a0, int a1);
void rcefPlaySeIfCueIdle(int a0);

void rcefTaskSetSeq(W3Task *t, W3TaskFn fn);
void rcefTaskSetSeqCont(W3Task *t, W3TaskFn fn);
void rcefTaskCallSeq(W3Task *t, W3TaskFn fn);
void rcefTaskWait(W3Task *t, int n);
void rcefTaskWaitCueIdleSeq(W3Task *t);
void rcefTaskWaitMotionLevelSeq(W3Task *t);
void rcefTaskWaitParEndSeq(W3Task *t);
void rcefTaskWaitMotionSeq(W3Task *t);
void rcefTaskWaitOnlyTaskSeq(W3Task *t);
void rcefTaskWaitColorSeq(W3Task *t);

/* position/motion helpers from rcef_1A21E0.c used by effect overlays */
void rcefGetChrMatrixOpt(int chr_id, int id, float *out);
float rcefGetChrEyeHeight(int a);   /* (optpos0.y - optpos2.y) * 9.0f */
float rcefGetChrWidth(int chr_id);  /* Ch_GetThickness(handle) * 9.0f */
float Ch_GetThickness(Chr *chr);
int func_002EFD78(void);          /* rng */
void sceVu0ApplyMatrix(float out[4], const float m[16], const float v[4]);
void sceVu0ScaleVectorXYZ(float out[4], const float v[4], float scale);
void MsDamageSetMotion(int chr_id, int a1, int a2);
void rcefObjAnimeStart(RcefMainCtx *ctx, RcefObj *o, int idx);
void rcefGetChrPos(int chr_id, int idx, void *out);
void rcefObjSetupDraw(RcefMainCtx *ctx, RcefObj *o, int idx);

Chr *rcefGetChrHandle(int chr_id);   /* 0x001A2AB0 */
void Ch_ModelSetAlpha(Chr *chr, s32 i, float v);
struct Chr;
s8 Ch_ModelSetHide(struct Chr *chr, s32 i, s32 v); /* 0x00110BC8 */

/* One-block VU0 vector helpers (xyz only): all address operands are materialised before the block.
 * VEC3_SUB: d = a - b; VEC3_SCALE: d = a * (scalar bit pattern in an int register). */
#define VEC3_SUB(d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvsub.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")
#define VEC3_SCALE(d, a, ki) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(ki) : "memory")

#endif /* FFX_RCEF_OVERLAY_H */
