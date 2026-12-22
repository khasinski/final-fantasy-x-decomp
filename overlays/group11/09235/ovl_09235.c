/* EE Battle-Effect Overlay: group 0x11, file 09235
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B01150 (26 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B00450[];
extern u8 D_01B00458[0x38];
extern int D_01B01158;
extern u8 D_01B01160[];
extern s32 g_RcefMainCaster;

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

float rcVec3fLength(Vec4 *v);
#define VEC3_SCALE_L(d, a, ki) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tqmtc2.ni %2, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%0)\n1:" \
                     : : "r"(d), "r"(a), "r"(ki) : "memory")

struct Chr;
void rcefBindEffDrawOff(struct Chr *arg0);
void rcefSetChrDirTarget2(int a0, int a1, int a2, int a3);
void rcefSetChrDirTarget(int chr, int a1, int a2);
struct Chr;
void rcefBindEffDrawOn(struct Chr *arg0);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);

void func_01B004E0(W3Task *t);
void func_01B00528(W3Task *t);
void func_01B00590(W3Task *t);
void func_01B00628(W3Task *t);
void func_01B006C8(W3Task *t);
void func_01B00790(W3Task *t);
void func_01B007D0(W3Task *t);
void func_01B007E0(W3Task *t);
void func_01B008A8(W3Task *t);
void func_01B00A20(W3Task *t);
void func_01B00B40(W3Task *t);
void func_01B00CF8(W3Task *t);
void func_01B00D48(W3Task *t);
void func_01B00EF0(W3Task *t);
void func_01B00F40(W3Task *t);

void func_01B00490(W3Task *t)
{
    D_01B01158 = 0;
    /* The original passes the character number where the callee expects a Chr pointer. */
    rcefBindEffDrawOff((struct Chr *)(sptr)g_RcefMainCaster);
    rcefTaskSetSeq(t, func_01B004E0);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B004E0(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00528);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00528(W3Task *t)
{
    rcefSetChrDirTarget2(D_00313CB0.caster, D_00313CB0.targets[D_01B01158], 1, 2);
    rcefTaskSetSeq(t, func_01B00590);
    rcefTaskWait(t, 3);
}

void func_01B00590(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 186);
    rcefTaskSetSeq(t, func_01B00628);
    rcefTaskWait(t, 22);
}

void func_01B005D8(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B007E0);
    rcefTaskSetSeq(t, func_01B00628);
    rcefTaskWait(t, 1);
}

void func_01B00628(W3Task *t)
{
    W3Task *r;

    rcefMainCreateTask(&D_00313CB0, func_01B007E0);
    r = RcefStartTask(&D_00313CB0, func_01B008A8);
    r->frame[r->sp].count = D_01B01158;
    rcefTaskSetSeq(t, func_01B006C8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = D_00313CB0.caster;
}

void func_01B006C8(W3Task *t)
{
    int caster = D_00313CB0.caster;

    if (++D_01B01158 < D_00313CB0.target_count) {
        rcefSetMotion(caster, 187);
        rcefTaskSetSeqCont(t, func_01B00528);
    } else {
        rcefSetMotion(caster, 188);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(t, func_01B00790);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
    }
}

void func_01B00790(W3Task *t)
{
    rcefBindEffDrawOn((struct Chr *)(sptr)g_RcefMainCaster);
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B007D0);
}

void func_01B007D0(W3Task *t)
{
    t->flags |= 4;
}

void func_01B007E0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 15);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = 1.0f;
    o->pos[2] = -2.5f;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B007D0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B008A8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float q[4];
    float n[4];
    float k;
    int steps;
    int chr;

    chr = D_00313CB0.targets[t->frame[t->sp].count];
    rcefGetChrPos(D_00313CB0.caster, 15, p);
    rcefGetChrPosOpt(chr, 6, q);
    VEC3_SUB(n, q, p);
    steps = (int)(rcVec3fLength((Vec4 *)n) / 6.0f);
    k = 1.0f / (float)steps;
    VEC3_SCALE(n, n, k);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = n[0];
    o->vel[1] = n[1];
    o->vel[2] = n[2];
    o->vel[3] = 0;
    o->scale[0] = 0.17f;
    o->scale[1] = 0.17f;
    o->scale[2] = 0.17f;
    o->scale[3] = 0;
    t->frame[t->sp].arg1 = steps;
    rcefPlaySe(0);
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B00A20);
}

void func_01B00A20(W3Task *t)
{
    W3Task *r;

    t->frame[t->sp].arg1--;
    if (t->frame[t->sp].arg1 > 0) {
        r = RcefStartTask(&D_00313CB0, func_01B00B40);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&D_00313CB0, func_01B00D48);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&D_00313CB0, func_01B00D48);
        r->frame[r->sp].count = (sptr)t;
    } else {
        int c;

        r = RcefStartTask(&D_00313CB0, func_01B00F40);
        c = t->frame[t->sp].count;
        r->frame[r->sp].count = c;
        t->flags |= 4;
    }
}

void func_01B00B40(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *par = (RcefObj *)t->frame[t->sp].count;
    float p[4];
    float q[4];
    float a;
    float b;
    float c;
    float k;
    int ki;

    a = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    b = (float)func_002EFD78() * 4.656612873077393e-10f * 0.15f + 0.15f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(p, par->pos);
    VEC3_COPY(q, par->vel);
    k = 0.06f;
    VEC3_SCALE_L(q, q, k);
    c = (float)func_002EFD78() * 4.656612873077393e-10f * 0.1f + 0.1f;
    q[1] = q[1] - c;
    o->rot[2] = a;
    o->scale[0] = b;
    o->scale[1] = b;
    o->scale[2] = b;
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale_vel[0] = 0.008f;
    o->scale_vel[1] = 0.008f;
    o->scale_vel[2] = 0.008f;
    o->scale_vel[3] = 0;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
    rcefTaskSetSeq(t, func_01B00CF8);
    rcefTaskWait(t, 20);
}

void func_01B00CF8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.08f;
    rcefTaskSetSeq(t, func_01B007D0);
    rcefTaskWait(t, 12);
}

void func_01B00D48(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *par = (RcefObj *)t->frame[t->sp].count;
    float p[4];
    float q[4];
    float a;
    float b;
    float k;
    int ki;

    a = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    b = (float)func_002EFD78() * 4.656612873077393e-10f * 0.15f + 0.25f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(p, par->pos);
    VEC3_COPY(q, par->vel);
    k = 0.1f;
    VEC3_SCALE(q, q, k);
    o->rot[2] = a;
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[0] = b;
    o->scale[1] = b;
    o->scale[2] = b;
    o->scale[3] = 0;
    o->rgba[0] = 1.42f;
    o->rgba[1] = 1.11f;
    o->rgba[2] = 0.8f;
    o->rgba[3] = 1.0f;
    rcefObjAnimeStart(&D_00313CB0, o, 1);
    rcefTaskSetSeq(t, func_01B00EF0);
    rcefTaskWait(t, 10);
}

void func_01B00EF0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.16f;
    rcefTaskSetSeq(t, func_01B007D0);
    rcefTaskWait(t, 6);
}

void func_01B00F40(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int chr = D_00313CB0.targets[t->frame[t->sp].count];

    rcefSetDamage(chr, 0);
    rcefObjAttachChrOpt(o, chr, 6);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[2] = -4.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.3f;
    o->scale[1] = 0.3f;
    o->scale[2] = 0.3f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, func_01B007D0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01160, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00450, (struct HeapMgr *)D_01B00458);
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

int func_01B01130(void) { return 0; }
int func_01B01138(void) { return 0; }
int func_01B01140(void) { return 0; }
int func_01B01148(void) { return 0; }
