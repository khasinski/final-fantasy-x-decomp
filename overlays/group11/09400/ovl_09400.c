/* EE Battle-Effect Overlay: group 0x11, file 09400
 * Load base: 0x01B00000, .text: 0x01B00418..0x01B00D60 (24 functions)
 *
 * Wave of motes sweeping between the caster and the first target, followed by
 * damage-motion cues on the target.
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B003D8[];
extern u8 D_01B003E0[0x38];
extern int D_01B00D68;
extern u8 D_01B00D70[];
extern s32 g_RcefMainCaster;

float func_001A30E0_f(int chr_id) __asm__("rcefGetChrEyeHeight");
float func_001A3140_f(int chr_id) __asm__("rcefGetChrWidth");

void func_01B00458(W3Task *t);
void func_01B004A0(W3Task *t);
void func_01B00510(W3Task *t);
void func_01B00570(W3Task *t);
void func_01B00600(W3Task *t);
void func_01B00670(W3Task *t);
void func_01B006A0(W3Task *t);
void func_01B006B0(W3Task *t);
void func_01B00928(W3Task *t);
void func_01B00968(W3Task *t);
void func_01B00B18(W3Task *t);
void func_01B00B50(W3Task *t);
void func_01B00BA0(W3Task *t);
void func_01B00BF0(W3Task *t);

void func_01B00418(W3Task *t)
{
    D_01B00D68 = 0;
    rcefTaskSetSeq(t, func_01B00458);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B00458(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B004A0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B004A0(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, func_01B00510);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00510(W3Task *t)
{
    rcefSetMotion(D_00313CB0.caster, 179);
    rcefMainCreateTask(&D_00313CB0, func_01B00B18);
    rcefPlaySe(0);
    rcefTaskSetSeqCont(t, func_01B00570);
}

void func_01B00570(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B006B0);
    rcefMainCreateTask(&D_00313CB0, func_01B006B0);
    if (++D_01B00D68 >= 60) {
        rcefTaskSetSeq(t, func_01B00600);
    }
}

void func_01B00600(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(t, func_01B00670);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void func_01B00670(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B006A0);
}

void func_01B006A0(W3Task *t)
{
    t->flags |= 4;
}

void func_01B006B0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float m1[16];
    float m2[16];
    float va[4];
    float vb[4];
    float d[4];
    int caster = D_00313CB0.caster;
    int tgt = D_00313CB0.targets[0];
    float a, b, lc, lt, hc, ht, x;
    float k;
    int ki;

    a = (float)func_002EFD78() * 4.656612873077393e-10f;
    b = (float)func_002EFD78() * 4.656612873077393e-10f;
    rcefGetChrMatrixOpt(caster, 0, m1);
    rcefGetChrMatrixOpt(tgt, 0, m2);
    lc = func_001A30E0_f(caster);
    lt = func_001A30E0_f(tgt);
    hc = func_001A3140_f(caster);
    ht = func_001A3140_f(tgt);
    va[3] = 1.0f;
    vb[3] = 1.0f;
    vb[2] = -ht;
    vb[0] = (a * ht + a * ht) - ht;
    va[0] = (a * hc + a * hc) - hc;
    va[1] = -b * lc;
    x = -hc;
    va[2] = x + x;
    vb[1] = -b * lt;
    sceVu0ApplyMatrix(va, m1, va);
    sceVu0ApplyMatrix(vb, m2, vb);
    VEC3_SUB(d, vb, va);
    k = 0.06666667f;
    VEC3_SCALE(d, d, k);
    ki = o->flagsBC | 0x2000;
    o->flagsBC = ki;
    o->pos[0] = va[0];
    o->pos[1] = va[1];
    o->pos[2] = va[2];
    o->vel[0] = d[0];
    o->vel[1] = d[1];
    o->vel[2] = d[2];
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.01f;
    rcefObjSetupDraw(&D_00313CB0, o, 1);
    *((u8 *)o + 984) = 66;
    if (func_002EFD78() % 6 < 3) {
        rcefTaskSetSeq(t, func_01B00928);
        rcefTaskWait(t, 15);
    } else {
        rcefTaskSetSeq(t, func_01B006A0);
        rcefTaskWait(t, 30);
    }
}

void func_01B00928(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B00968);
    t->flags |= 4;
}

void func_01B00968(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float m[16];
    float w[4];
    int tgt = D_00313CB0.targets[0];
    float l, h, x, y, ang, z;

    rcefGetChrMatrixOpt(tgt, 0, m);
    l = func_001A30E0_f(tgt);
    h = func_001A3140_f(tgt);
    x = (float)func_002EFD78() * 4.656612873077393e-10f;
    x = x * h;
    x = x + x;
    w[0] = x - h;
    y = (float)func_002EFD78() * 4.656612873077393e-10f;
    w[3] = 1.0f;
    w[2] = -h * 0.5f;
    w[1] = y * -l;
    sceVu0ApplyMatrix(w, m, w);
    ang = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    z = (float)func_002EFD78() * 4.656612873077393e-10f * 0.05f + 0.05f;
    o->rot[2] = ang;
    o->flagsBC |= 0x4000;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->pos[0] = w[0];
    o->pos[1] = w[1];
    o->pos[2] = w[2];
    o->scale[2] = o->scale[1] = o->scale[0] = z;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
    rcefTaskSetSeq(t, func_01B006A0);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

void func_01B00B18(W3Task *t)
{
    rcefTaskSetSeq(t, func_01B00B50);
    rcefTaskWait(t, 15);
}

void func_01B00B50(W3Task *t)
{
    MsDamageSetMotion(D_00313E50, 5, 1);
    rcefTaskSetSeq(t, func_01B00BA0);
    rcefTaskWait(t, 20);
}

void func_01B00BA0(W3Task *t)
{
    MsDamageSetMotion(D_00313E50, 5, 1);
    rcefTaskSetSeq(t, func_01B00BF0);
    rcefTaskWait(t, 20);
}

void func_01B00BF0(W3Task *t)
{
    rcefSetDamage(D_00313E50, 0);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00D70, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B003D8, (struct HeapMgr *)D_01B003E0);
    rcefMainCreateTask(&D_00313CB0, func_01B00418);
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

int func_01B00D40(void) { return 0; }
int func_01B00D48(void) { return 0; }
int func_01B00D50(void) { return 0; }
int func_01B00D58(void) { return 0; }
