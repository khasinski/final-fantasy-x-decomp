/* EE Battle-Effect Overlay: group 0x11, file 09238
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B00C70 (23 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B00450[];
extern u8 D_01B00458[0x38];
extern void *D_01B00C78;
extern int D_01B00C7C;
extern u8 D_01B00C80[];
extern s32 g_RcefMainCaster;

void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefChrNew(void *obj, int a1, int a2, int a3);
void rcefChrDraw(void *obj);

void func_01B004D8(W3Task *t);
void func_01B00520(W3Task *t);
void func_01B00568(W3Task *t);
void func_01B005E0(W3Task *t);
void func_01B00630(W3Task *t);
void func_01B006A0(W3Task *t);
void func_01B006E0(W3Task *t);
void func_01B006F0(W3Task *t);
void func_01B007B0(W3Task *t);
void func_01B009C8(W3Task *t);
void func_01B00AB8(W3Task *t);

void func_01B00490(W3Task *t)
{
    D_01B00C78 = 0;
    D_01B00C7C = 0;
    rcefTaskSetSeq(t, func_01B004D8);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void func_01B004D8(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, func_01B00520);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void func_01B00520(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 98);
    rcefTaskSetSeq(t, func_01B00568);
    rcefTaskWait(t, 43);
}

void func_01B00568(W3Task *t)
{
    rcefPlaySe(0);
    rcefPlaySe(1);
    rcefMainCreateTask(&D_00313CB0, func_01B006F0);
    rcefMainCreateTask(&D_00313CB0, func_01B007B0);
    rcefTaskSetSeq(t, func_01B005E0);
    rcefTaskWait(t, 10);
}

void func_01B005E0(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, func_01B009C8);
    rcefTaskSetSeq(t, func_01B00630);
    rcefTaskWait(t, 2);
}

void func_01B00630(W3Task *t)
{
    rcefSetDamage(D_00313CB0.targets[0], 0);
    rcefTaskSetSeq(t, func_01B006A0);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = D_00313CB0.caster;
}

void func_01B006A0(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, func_01B006E0);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void func_01B006E0(W3Task *t)
{
    t->flags |= 4;
}

void func_01B006F0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 140);
    o->pos[0] = -1.9f;
    o->pos[1] = 0;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = 90.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    o->scale[3] = 0;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, func_01B006E0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B007B0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float q[4];
    float e[4];
    float d[4];
    float m[4];
    float k;

    o->flagsBC |= 0x2000;
    rcefGetChrPos(D_00313CB0.caster, 140, p);
    rcefGetChrPosOpt(D_00313CB0.targets[0], 6, q);
    VEC3_SUB(d, q, p);
    rcVec3fNormalize((Vec4 *)d);
    k = 14.0f;
    VEC3_SCALE(m, d, k);
    VEC3_SUB(p, p, m);
    k = 18.0f;
    VEC3_SCALE(m, d, k);
    VEC3_SUB(q, q, m);
    VEC3_SUB(e, q, p);
    k = 0.1f;
    VEC3_SCALE(e, e, k);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->vel[0] = e[0];
    o->vel[1] = e[1];
    o->vel[2] = e[2];
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[0] = 90.0f;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.05f;
    o->scale[1] = 0.4f;
    o->scale[2] = 0.05f;
    o->scale[3] = 0;
    o->scale_vel[0] = -0.00049f;
    o->scale_vel[1] = 0.01f;
    o->scale_vel[2] = -0.0049f;
    o->scale_vel[3] = 0;
    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.09f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, func_01B006E0);
    rcefTaskWait(t, 10);
}

void func_01B009C8(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(2);
    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 6);
    rcefObjSetMode(o, 16);
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, func_01B006E0);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void func_01B00A68(W3Task *t)
{
    D_01B00C78 = rcefChrAlloc();
    rcefChrNew(D_01B00C78, D_00313E50, 1, 1);
    rcefTaskSetSeq(t, func_01B00AB8);
}

void func_01B00AB8(W3Task *t)
{
    rcefChrDraw(D_01B00C78);
    if (++D_01B00C7C >= 60) {
        rcefChrDelete(D_01B00C78);
        rcefTaskSetSeq(t, func_01B006E0);
    }
}

void func_01B00B30(W3Task *t)
{
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B00C80, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00450, (struct HeapMgr *)D_01B00458);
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

int func_01B00C50(void)
{
    return 0;
}

int func_01B00C58(void)
{
    return 0;
}

int func_01B00C60(void)
{
    return 0;
}

int func_01B00C68(void)
{
    return 0;
}
