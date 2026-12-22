/* EE Battle-Effect Overlay: group 0x11, file 09578
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B01200 (27 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B00450[];
extern u8 D_01B00458[0x38];
extern int D_01B01208;
extern u8 D_01B01210[];
extern s32 g_RcefMainCaster;
extern s32 D_00313E4C;

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

#define VEC3_SCALE_L(d, a, ki) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)\n1:" \
                     : : "r"(d), "r"(a), "r"(ki) : "memory")

float rcVec3fLength(Vec4 *v);
void rcefGetChrElemPos(int chr, int a1, float out1[4], float out2[4]);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefSetChrDirTarget(int chr, int a1, int a2);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);

void func_01B004D0(W3Task *t);
void func_01B00550(W3Task *t);
void func_01B005C0(W3Task *t);
void func_01B00600(W3Task *t);
void func_01B00678(W3Task *t);
void func_01B00740(W3Task *t);
void func_01B007B0(W3Task *t);
void func_01B00860(W3Task *t);
void func_01B00890(W3Task *t);
void func_01B008A0(W3Task *t);
void func_01B00938(W3Task *t);
void func_01B00AD0(W3Task *t);
void func_01B00BF0(W3Task *t);
void func_01B00DA8(W3Task *t);
void func_01B00DF8(W3Task *t);
void func_01B00FA0(W3Task *t);
void func_01B00FF0(W3Task *t);

void func_01B00490(W3Task *t)
{
    D_01B01208 = 0;
    rcefTaskSetSeq(t, func_01B004D0);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B004D0(W3Task *t)
{
    rcefEffectReady(0);
    if (D_00313E4C >= 2) {
        rcefTaskSetSeq(t, func_01B00550);
        rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
    } else {
        rcefTaskSetSeq(t, func_01B00740);
        rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
    }
}

void func_01B00550(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xC0);
    rcefTaskSetSeq(t, func_01B005C0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B005C0(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 0xC1);
    rcefTaskSetSeqCont(t, func_01B00600);
}

void func_01B00600(W3Task *t)
{
    W3Task *r;

    rcefMainCreateTask(&D_00313CB0, func_01B008A0);
    r = RcefStartTask(&D_00313CB0, func_01B00938);
    r->frame[r->sp].count = D_01B01208;
    rcefTaskSetSeqCont(t, func_01B00678);
}

void func_01B00678(W3Task *t)
{
    int caster = D_00313CB0.caster;

    if (++D_01B01208 < D_00313CB0.target_count) {
        rcefTaskSetSeq(t, func_01B00600);
        rcefTaskWait(t, 15);
    } else {
        rcefSetMotion(caster, 0xC2);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(t, func_01B00860);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
    }
}

void func_01B00740(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xC0);
    rcefTaskSetSeq(t, func_01B007B0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B007B0(W3Task *t)
{
    W3Task *r;
    int caster = D_00313CB0.caster;

    rcefMainCreateTask(&D_00313CB0, func_01B008A0);
    r = RcefStartTask(&D_00313CB0, func_01B00938);
    r->frame[r->sp].count = D_01B01208;
    rcefSetMotion(caster, 0xC2);
    rcefTaskSetSeq(t, func_01B00860);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00860(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B00890);
}

void func_01B00890(W3Task *t)
{
    t->flags |= 4;
}

void func_01B008A0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 0x48);
    rcefObjSetMode(o, 0x10);
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B00890);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00938(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float a[4];
    float b[4];
    float c[4];
    float d[4];
    int n;
    float k;
    register int cn __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int tgt;
    float z = 0;

    d[2] = z;
    d[1] = z;
    d[0] = z;
    cn = t->frame[t->sp].count;
    tgt = D_00313CB0.targets[cn];
    rcefGetChrElemPos(D_00313CB0.caster, 0x48, d, a);
    rcefGetChrPosOpt(tgt, 6, b);
    VEC3_SUB(c, b, a);
    n = (int)(rcVec3fLength((Vec4 *)c) / 6.0f);
    k = 1.0f / (float)n;
    VEC3_SCALE(c, c, k);
    o->pos[0] = a[0];
    o->pos[1] = a[1];
    o->pos[2] = a[2];
    o->pos[3] = z;
    o->vel[0] = c[0];
    o->vel[1] = c[1];
    o->vel[2] = c[2];
    o->vel[3] = 0;
    o->scale[0] = 0.17f;
    o->scale[1] = 0.17f;
    o->scale[2] = 0.17f;
    o->scale[3] = 0;
    t->frame[t->sp].arg1 = n;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00AD0);
}

#define SHARED_FN func_01B00AD0
#define SHARED_S1 func_01B00BF0
#define SHARED_S2 func_01B00DF8
#define SHARED_S3 func_01B00FF0
#include "shared/func_01B00A70_09459.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN func_01B00BF0
#define SHARED_S1 func_01B00DA8
#include "shared/func_01B00B90_09459.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void func_01B00DA8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.08f;
    rcefTaskSetSeq(t, func_01B00890);
    rcefTaskWait(t, 12);
}

#define SHARED_FN func_01B00DF8
#define SHARED_S1 func_01B00FA0
#include "shared/func_01B00D98_09459.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void func_01B00FA0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.16f;
    rcefTaskSetSeq(t, func_01B00890);
    rcefTaskWait(t, 6);
}

void func_01B00FF0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt = D_00313CB0.targets[t->frame[t->sp].count];

    rcefSetDamage(tgt, 0);
    rcefObjAttachChrOpt(o, tgt, 6);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[2] = -4.0f;
    o->scale[0] = 0.3f;
    o->scale[1] = 0.3f;
    o->scale[2] = 0.3f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, func_01B00890);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01210, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00450, (struct HeapMgr *)D_01B00458);
    rcefMainCreateTask(&D_00313CB0, func_01B00490);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&D_00313CB0);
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

int func_01B011E0(void) { return 0; }
int func_01B011E8(void) { return 0; }
int func_01B011F0(void) { return 0; }
int func_01B011F8(void) { return 0; }
