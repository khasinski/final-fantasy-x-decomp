/* EE Battle-Effect Overlay: group 0x11, file 09237 (part 2)
 * Load base: 0x01B00000, .text: 0x01B008E8..0x01B00E10 (7 functions)
 */
#include "rcef_overlay.h"

extern int D_01B01390;
extern int D_01B01394;
extern float D_01B013B0[4];
extern float D_01B013D0[4];

void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);

void func_01B00920(W3Task *t);
void func_01B009D8(W3Task *t);
void func_01B00AC0(W3Task *t);
void func_01B00B00(W3Task *t);
void func_01B00B10(W3Task *t);
void func_01B00BB8(W3Task *t);
void func_01B00E10(W3Task *t);
void func_01B010F0(W3Task *t);

void func_01B008E8(W3Task *t)
{
    rcefPlaySe(0);
    rcefTaskSetSeqCont(t, func_01B00920);
}

void func_01B00920(W3Task *t)
{
    if (D_01B01390 >= 0x14) {
        rcefTaskSetSeq(t, func_01B009D8);
        rcefTaskWait(t, D_01B01394 - 0x23);
    } else {
        rcefMainCreateTask(&D_00313CB0, func_01B00BB8);
        rcefMainCreateTask(&D_00313CB0, func_01B00BB8);
        rcefMainCreateTask(&D_00313CB0, func_01B00BB8);
        D_01B01390++;
    }
}

void func_01B009D8(W3Task *t)
{
    int i;
    W3Task *r;

    rcefPlaySe(1);
    for (i = 0; i < D_00313CB0.target_count; i++) {
        rcefSetDamage(D_00313CB0.targets[i], 0);
        r = RcefStartTask(&D_00313CB0, func_01B010F0);
        r->frame[r->sp].count = i;
    }
    rcefTaskSetSeq(t, func_01B00AC0);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00AC0(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00B00);
    rcefTaskCallSeq(t, rcefTaskWaitSoundCueSeq);
}

void func_01B00B00(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00B10(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 0x119);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[2] = -10.0f;
    o->scale[0] = 0.5f;
    o->scale[1] = 0.5f;
    o->scale[2] = 0.5f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00B00);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define SHARED_FN func_01B00BB8
#define SHARED_S1 D_01B01394
#define SHARED_S2 D_01B013B0
#define SHARED_S3 D_01B013D0
#define SHARED_S4 func_01B00E10
#include "shared/func_01B00BB8_09237.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
