/* EE Battle-Effect Overlay: group 0x11, file 09573
 * Load base: 0x01B00000, .text: 0x01B006C0..0x01B01130 (25 functions)
 */
#include "rcef_overlay.h"

extern int D_01B00680[];
extern u8 D_01B00688[];
extern int D_01B01138;  /* frame counter */
extern int *D_01B0113C; /* screen-effect object */
extern int D_01B01140;  /* caster */
extern struct Chr *D_01B01144;  /* caster chr handle */
extern u8 D_01B01150[];
extern s32 g_RcefMainCaster;

void rcefMainColorUpdate(void);
void rcefColorSetManual(int a0);
void *rcefChrAlloc(void);
void rcefChrDelete(void *obj);
void rcefChrNew(void *obj, int a1, int a2, int a3);
void rcefChrDraw(void *obj);
void Ch_EffectSetEffectLevel(struct Chr *h, int a1);
struct Chr;
void op_et_bindeff_off_signal(struct Chr *chr);
int MsSetChrVisible(int chr, int a1);
void MsEffectEndMotion(int chr, int a1);
void func_0019FDF0(RcefMainCtx *ctx);

void func_01B00760(W3Task *t);
void func_01B007A8(W3Task *t);
void func_01B00828(W3Task *t);
void func_01B00860(W3Task *t);
void func_01B008A0(W3Task *t);
void func_01B008F8(W3Task *t);
void func_01B00908(W3Task *t);
void func_01B009B0(W3Task *t);
void func_01B00BF0(W3Task *t);
void func_01B00C90(W3Task *t);
void func_01B00D00(W3Task *t);
void func_01B00D40(W3Task *t);
void func_01B00DB0(W3Task *t);
void func_01B00E78(W3Task *t);
void func_01B00EF0(W3Task *t);

void func_01B006C0(W3Task *t)
{
    int caster = g_RcefMainCaster;
    struct Chr *h;

    D_01B01140 = caster;
    h = rcefGetChrHandle(caster);
    D_01B01144 = h;
    Ch_ModelSetHide(h, 0, 0);
    Ch_ModelSetHide(D_01B01144, 1, 1);
    Ch_ModelSetHide(D_01B01144, 2, 0);
    D_01B01138 = 0;
    D_01B0113C = 0;
    rcefTaskSetSeq(t, func_01B00760);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00760(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B007A8);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B007A8(W3Task *t)
{
    rcefPlaySe(0);
    op_et_bindeff_off_signal(D_01B01144);
    Ch_EffectSetEffectLevel(D_01B01144, 0);
    rcefMainCreateTask(&D_00313CB0, func_01B00C90);
    rcefMainCreateTask(&D_00313CB0, func_01B00D40);
    rcefTaskSetSeq(t, func_01B00828);
}

void func_01B00828(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00860);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B00860(W3Task *t)
{
    rcefColorSwap();
    rcefTaskSetSeq(t, func_01B008A0);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
}

void func_01B008A0(W3Task *t)
{
    int caster = g_RcefMainCaster;

    MsSetChrVisibleAppear(caster, 0);
    MsEffectEndMotion(caster, 1);
    rcefTaskSetSeq(t, func_01B008F8);
}

void func_01B008F8(W3Task *t)
{
    t->flags |= 4;
}

void func_01B00908(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.caster, 0);
    o->pos[0] = 0;
    o->pos[1] = -0.1f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, func_01B008F8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B009B0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float d[4] __attribute__((aligned(16))); /* VU0 reads and writes a full quadword. */
    float q[4];
    float k = 4.656612873077393e-10f;
    float one = 1.0f;
    float s;
    float h;
    int caster = D_00313CB0.caster;

    d[0] = (float)func_002EFD78() * k * 2.0f - one;
    d[1] = -((float)func_002EFD78() * k) * 0.5f - 0.5;
    d[2] = (float)func_002EFD78() * k * 2.0f - one;
    sceVu0Normalize(d, d);
    sceVu0ScaleVectorXYZ(q, d, 0.001f);
    h = (float)func_002EFD78() * k * 5.0f + 20.0f;
    sceVu0ScaleVectorXYZ(d, d, h);
    d[1] = d[1] * 0.8f;
    d[2] = d[2] * 1.8f;
    s = (float)func_002EFD78() * k * 0.15f + 0.1f;
    o->flagsBC |= 0x2000;
    rcefObjAttachChrOpt(o, caster, 0);
    o->scale[0] = s;
    o->scale[1] = s;
    o->scale[2] = s;
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->pos[0] = d[0];
    o->pos[1] = d[1];
    o->pos[2] = d[2];
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->rot[0] = 90.0f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B008F8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00BF0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.caster, 0);
    o->pos[0] = 0;
    o->pos[1] = -10.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.3f;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B008F8);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00C90(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 74);
    rcefTaskSetSeq(t, func_01B00D00);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00D00(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 75);
    t->flags |= 4;
}

void func_01B00D40(W3Task *t)
{
    void *o = rcefChrAlloc();

    D_01B0113C = o;
    rcefChrNew(o, D_01B01140, 1, 1);
    rcefColorSet(0, 0, 0, 64, 15);
    rcefColorSetManual(1);
    rcefTaskSetSeq(t, func_01B00DB0);
}

void func_01B00DB0(W3Task *t)
{
    int n;

    n = ++D_01B01138;
    if (n < 150) {
        if (n < 75) {
            if (n % 12 == 0) {
                rcefMainCreateTask(&D_00313CB0, func_01B009B0);
            }
        } else if ((n & 7) == 0) {
            rcefMainCreateTask(&D_00313CB0, func_01B009B0);
        }
    } else {
        rcefMainCreateTask(&D_00313CB0, func_01B00908);
        D_01B01138 = 0;
        rcefTaskSetSeq(t, func_01B00E78);
    }
    rcefMainColorUpdate();
    rcefChrDraw(D_01B0113C);
}

void func_01B00E78(W3Task *t)
{
    D_01B01138 = D_01B01138 + 1;
    if (D_01B01138 >= 5) {
        D_01B0113C[4] &= ~8;
        D_01B01138 = 0;
        rcefTaskSetSeq(t, func_01B00EF0);
    }
    rcefMainColorUpdate();
    rcefChrDraw(D_01B0113C);
}

void func_01B00EF0(W3Task *t)
{
    if (D_01B01138 < 50) {
        if ((D_01B01138 & 7) == 0) {
            rcefMainCreateTask(&D_00313CB0, func_01B009B0);
        }
    }
    ((u8 *)D_01B0113C)[0x2B] = (130 - D_01B01138) * 128 / 130;
    if (D_01B01138 != 130) {
        rcefMainColorUpdate();
    }
    rcefChrDraw(D_01B0113C);
    D_01B01138 = D_01B01138 + 1;
    if (D_01B01138 > 130) {
        rcefSetDamage(D_01B01140, 10);
        MsSetChrVisible(D_01B01140, 0);
        rcefChrDelete(D_01B0113C);
        rcefColorSetManual(0);
        t->flags |= 4;
        D_01B0113C = 0;
    }
}

int func_01B01000(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01150, 0x01E40000, 0x000C0000, (u8 *)0x01D40000, 1, D_01B00680, (struct HeapMgr *)D_01B00688);
    rcefMainCreateTask(&D_00313CB0, func_01B006C0);
    return 0;
}

int func_01B01070(void)
{
    func_0019FDF0(&D_00313CB0);
    return 0;
}

int func_01B01098(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int func_01B010C0(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int func_01B010E8(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
    return 0;
}

int func_01B01110(void) { return 0; }
int func_01B01118(void) { return 0; }
int func_01B01120(void) { return 0; }
int func_01B01128(void) { return 0; }
