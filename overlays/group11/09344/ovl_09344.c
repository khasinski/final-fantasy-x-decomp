/* EE Battle-Effect Overlay: group 0x11, file 09344 (group_index 300)
 * Load base: 0x01B00000, .text: 0x01B00648..0x01B00F48
 *
 * Effect scene: caster motions 104..106 sequence with motes and sparks.
 */
#include "rcef_overlay.h"

extern void rcefGetChrElemPos(int chr, int a1, float out1[4], float out2[4]);


extern void rcefGetChrPosOpt(int chr, int a1, float out[4]);
extern u8 D_01B00608[8];
extern u8 D_01B00610[8];
extern u8 D_01B00F50[8];

void func_01B00690(W3Task *t);
void func_01B006D8(W3Task *t);
void func_01B00748(W3Task *t);
void func_01B00788(W3Task *t);
void func_01B007D8(W3Task *t);
void func_01B00850(W3Task *t);
void func_01B008A0(W3Task *t);
void func_01B00908(W3Task *t);
void func_01B00968(W3Task *t);
void func_01B009A0(W3Task *t);
void func_01B009B0(W3Task *t);
void func_01B00A20(W3Task *t);
void func_01B00A50(W3Task *t);
void func_01B00AF0(W3Task *t);
void func_01B00B90(W3Task *t);
void func_01B00C80(W3Task *t);
void func_01B00D68(W3Task *t);

void func_01B00648(W3Task *t)
{
    W3Task *task = t;

    rcefPlayStream(2, 0);
    rcefTaskSetSeq(task, func_01B00690);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void func_01B00690(W3Task *t)
{
    W3Task *task = t;

    rcefEffectReady(0);
    rcefTaskSetSeq(task, func_01B007D8);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

/* caster motion 104 */
void func_01B006D8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 104);
    rcefTaskSetSeq(t, func_01B00748);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 105 */
void func_01B00748(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster, 105);
    rcefTaskSetSeq(t, func_01B007D8);
}

/* kick mote spawner + 20-frame delay */
void func_01B00788(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&D_00313CB0, func_01B00A50);
    rcefTaskSetSeq(task, func_01B007D8);
    rcefTaskWait(task, 20);
}

/* camera + two spawners + 8-frame delay */
void func_01B007D8(W3Task *t)
{
    W3Task *task = t;

    rcefPlaySe(0);
    rcefPlaySeIfCueIdle(2);
    rcefMainCreateTask(&D_00313CB0, func_01B009B0);
    rcefMainCreateTask(&D_00313CB0, func_01B00AF0);
    rcefTaskSetSeq(task, func_01B00850);
    rcefTaskWait(task, 8);
}

/* second spawner + 20-frame delay */
void func_01B00850(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&D_00313CB0, func_01B00B90);
    rcefTaskSetSeq(task, func_01B008A0);
    rcefTaskWait(task, 20);
}

/* third spawner + 8-frame delay */
void func_01B008A0(W3Task *t)
{
    W3Task *task = t;

    rcefMainCreateTask(&D_00313CB0, func_01B00C80);
    rcefMainCreateTask(&D_00313CB0, func_01B00D68);
    rcefTaskSetSeq(task, func_01B00908);
    rcefTaskWait(task, 8);
}

/* target cue */
void func_01B00908(W3Task *t)
{
    W3Task *task = t;
    int tgt = D_00313CB0.targets[0];

    rcefPlaySe(1);
    rcefSetDamage(tgt, 0);
    rcefTaskSetSeq(task, func_01B00968);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00968(W3Task *t)
{
    W3Task *task = t;

    rcefTaskSetSeq(task, func_01B009A0);
    rcefTaskCallSeq(task, func_01B00968);
}

void func_01B009A0(W3Task *t)
{
    t->flags |= 4;
}

/* caster motion 106 */
void func_01B009B0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = D_00313CB0.caster;

    rcefSetMotion(caster, 106);
    rcefTaskSetSeq(t, func_01B00A20);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void func_01B00A20(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetCasterMotion();
    t->flags |= 4;
}

/* spark, optpos 37, z -17, scale 0.075 */
void func_01B00A50(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 37);
    o->pos[0] = 0;
    o->pos[1] = -23.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.075f;
    o->scale[1] = 0.075f;
    o->scale[2] = 0.075f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 3);
    rcefTaskSetSeq(t, func_01B009A0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* spark, optpos 37, z -17, scale 0.05 */
void func_01B00AF0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 37);
    o->pos[0] = 0;
    o->pos[1] = -23.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.05f;
    o->scale[1] = 0.05f;
    o->scale[2] = 0.05f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 4);
    rcefTaskSetSeq(t, func_01B009A0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* ground flash on target: pos from optpos, scale pulse */
void func_01B00B90(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float v1[4];
    union { int i[4]; float f[4]; } v3;
    float v2[4];
    RcefMainCtx *ctx = &D_00313CB0;

    v2[0] = 0;
    v2[1] = -23.0f;
    v2[2] = 0;
    v2[3] = 0;
    rcefGetChrElemPos(ctx->caster, 37, v2, v1);
    v3.f[1] = -15.0f;
    o->pos[0] = v1[0];
    o->pos[1] = v1[1];
    o->pos[2] = v1[2];
    v3.i[0] = 0;
    v3.i[2] = 0;
    v3.i[3] = 0;
    o->vel[0] = v3.f[0];
    o->vel[1] = -15.0f;
    o->vel[2] = v3.f[0];
    o->vel[3] = v3.f[0];
    o->scale[0] = 0.045f;
    o->scale[1] = 0.045f;
    o->scale[2] = 0.045f;
    o->pos[3] = 0;
    o->scale[3] = v3.f[0];
    rcefMainKickPar(ctx, o, 0, 0);
    rcefTaskSetSeq(t, func_01B009A0);
    rcefTaskWait(t, 10);
}

/* same, mirrored scale */
void func_01B00C80(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float v[4];
    union { int i[4]; float f[4]; } w;
    RcefMainCtx *ctx = &D_00313CB0;

    rcefGetChrPosOpt(ctx->targets[0], 6, v);
    v[1] = v[1] - 150.0f;
    w.f[1] = 15.0f;
    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    w.i[0] = 0;
    w.i[2] = 0;
    w.i[3] = 0;
    o->vel[0] = w.f[0];
    o->vel[1] = 15.0f;
    o->vel[2] = w.f[0];
    o->vel[3] = w.f[0];
    o->scale[0] = 0.045f;
    o->scale[1] = 0.045f;
    o->scale[2] = 0.045f;
    o->pos[3] = 0;
    o->scale[3] = w.f[0];
    rcefMainKickPar(ctx, o, 0, 0);
    rcefTaskSetSeq(t, func_01B009A0);
    rcefTaskWait(t, 10);
}

/* mote on first target */
void func_01B00D68(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 0);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = -0.1f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[0] = 0.06f;
    o->scale[1] = 0.06f;
    o->scale[2] = 0.06f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B009A0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00F50, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, (int *)D_01B00608, (struct HeapMgr *)D_01B00610);
    rcefMainCreateTask(&D_00313CB0, func_01B00648);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
    return 0;
}

int func_01B00F28(void)
{
    return 0;
}

int func_01B00F30(void)
{
    return 0;
}

int func_01B00F38(void)
{
    return 0;
}

int func_01B00F40(void)
{
    return 0;
}
