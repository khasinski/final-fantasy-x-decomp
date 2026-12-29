#ifndef FFX_RCEF_OVERLAY_H
#define FFX_RCEF_OVERLAY_H

#include "common.h"
#include "ffx/rcef_obj.h"
#include "ffx/oef2.h"
#include "ffx/rc_bg_ext.h"
#include "shared/draw/vu0_overlay.h"

extern RcefMainCtx g_RcefMainCtx;
extern s32 g_RcefMainFirstTarget;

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

/* position/motion helpers from rcefBattle.c used by effect overlays */
void rcefGetChrMatrixOpt(int chr_id, int id, float *out);
float rcefGetChrEyeHeight(int a);   /* (optpos0.y - optpos2.y) * 9.0f */
float rcefGetChrWidth(int chr_id);  /* Ch_GetThickness(handle) * 9.0f */
float Ch_GetThickness(Chr *chr);
int rand(void);          /* rng */
void sceVu0ApplyMatrix(void *dst, const void *matrix, const void *src);
void sceVu0ScaleVectorXYZ(float out[4], const float v[4], float scale);
void MsDamageSetMotion(int chr_id, int a1, int a2);
void rcefObjAnimeStart(RcefMainCtx *ctx, RcefObj *o, int idx);
void rcefGetChrPos(int chr_id, int idx, void *out);
void rcefObjSetupDraw(RcefMainCtx *ctx, RcefObj *o, int idx);

Chr *rcefGetChrHandle(int chr_id);   /* 0x001A2AB0 */
void Ch_ModelSetAlpha(Chr *chr, s32 i, float v);
struct Chr;
s8 Ch_ModelSetHide(struct Chr *chr, s32 i, s32 v); /* 0x00110BC8 */

/* W3Task.flags (rcefTaskProc, rcefTaskCtrlProc) */
enum {
    RCEF_TASK_ACTIVE = 1,       /* set by rcefTaskInit, never tested */
    RCEF_TASK_CONTINUE = 2,     /* run the new sequence function in the same frame */
    RCEF_TASK_END = 4           /* the scheduler frees the task after this frame */
};

/* RcefObj.flagsBC (rcefObjCalcLocalMatrix, rcefObjCalcParentMatrix). rcefObjSetMode replaces bits 4 to 11. */
enum {
    RCEF_OBJ_ON_CHR = 0x2,              /* the parent matrix is an element of a character */
    RCEF_OBJ_ON_DOBJ = 0x4,             /* the parent matrix comes from yiGetMatrixDObj */
    RCEF_OBJ_CHR_YAW = 0x10,            /* only the position of the parent, turned like the character */
    RCEF_OBJ_UPRIGHT = 0x20,            /* the axes of the parent with the y axis vertical */
    RCEF_OBJ_WORLD_AXES = 0x40,         /* only the position of the parent, not turned */
    RCEF_OBJ_KEEP_PARENT_SCALE = 0x80,  /* the axes of the parent are not normalized */
    RCEF_OBJ_FOLLOW = 0x100,            /* read the parent matrix in every frame, not only in the first */
    RCEF_OBJ_PARENT_READ = 0x1000,      /* the parent matrix has been read */
    RCEF_OBJ_FACE_VELOCITY = 0x2000,    /* the z axis points against the velocity */
    RCEF_OBJ_BILLBOARD = 0x4000         /* turned to the camera */
};

/* Random number from 0 to 1. The factor is 1 / 2^31. */
#define RCEF_RANDOM() ((float)rand() * 4.656612873077393e-10f)

/* One-block VU0 vector helpers (xyz only): all address operands are materialised before the block.
 * VEC3_SUB: d = a - b; VEC3_SCALE: d = a * (scalar bit pattern in an int register). */
#define VEC3_SUB(d, a, b) \
    RC_VEC3_SUB(d, a, b)
#define VEC3_SCALE(d, a, ki) \
    RC_VEC3_SCALE(d, a, ki)

#endif /* FFX_RCEF_OVERLAY_H */
