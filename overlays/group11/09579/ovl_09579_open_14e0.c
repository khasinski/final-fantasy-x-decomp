#include "rcef_overlay.h"
#include "externs.h"

#define VEC3_COPY(d, a) \
    __asm__ volatile(".set noreorder\n\tlqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)\n\t.set reorder" : : "r"(d), "r"(a) : "memory")


extern void func_01B00A68(W3Task *);
extern void func_01B015B0(W3Task *);
extern void rcefMainKickPar(RcefMainCtx *, RcefObj *, int, int);

void func_01B014E0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba[2] = 1.0f;
    o->scale[0] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[2] = 1.0f;
    o->scale[3] = 0.0f;
    o->rgba[0] = 1.0f;
    o->rgba[1] = 1.0f;
    o->rgba[3] = 0.0f;
    o->rgba_vel[3] = 1.0f / (float)(D_01B01AB8 / 4);
    rcefMainKickPar(&D_00313CB0, o, 0, 3);
    rcefTaskSetSeq(t, func_01B015B0);
    rcefTaskWait(t, D_01B01AB8 / 4);
}

void func_01B015B0(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int dur = D_01B01AB8 - (D_01B01AB8 / 4);

    o->rgba_vel[3] = -1.0f / (float)dur;
    rcefTaskSetSeq(t, func_01B00A68);
    rcefTaskWait(t, dur);
}

void func_01B01630(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float pos[4];
    float vel[4];
    float rotz;
    float sc;
    RcefObj *parent;

    parent = (RcefObj *)t->frame[t->sp].count;
    VEC3_COPY(pos, parent->pos);
    vel[0] = (float)func_002EFD78() * 4.6566128730773926e-10f - 0.5f;
    vel[1] = (float)func_002EFD78() * 4.6566128730773926e-10f - 0.5f;
    vel[2] = (float)func_002EFD78() * 4.6566128730773926e-10f - 0.5f;
    rotz = (float)func_002EFD78() * 4.6566128730773926e-10f * 360.0f;
    sc = (float)func_002EFD78() * 4.6566128730773926e-10f * 0.24f + 0.08f;
    o->flagsBC |= 0x4000;
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0.0f;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = rotz;
    o->rot[3] = 0;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->scale[3] = 0.0f;
    o->rgba[3] = D_01B01AC0;
    o->rgba_vel[0] = 0.0f;
    o->rgba_vel[1] = 0.0f;
    o->rgba_vel[2] = 0.0f;
    o->rgba_vel[3] = -0.05f;
    rcefObjAnimeStart(&D_00313CB0, o, 1);
    rcefTaskSetSeq(t, func_01B00A68);
    rcefTaskWait(t, 20);
}
