/* Battle-effect overlay 09345: 0x01B00BA8..0x01B00D28 */
#include "rcef_overlay.h"

void rcefPlaySe(int a0);
void rcefGetChrElemPos(int chr, int bone, float *in_off, float *out_pos);
void rcefTaskWaitMotionSeq(W3Task *t);

void func_01B00D28(W3Task *t);
void func_01B01328(W3Task *t);
void func_01B016C8(W3Task *t);

void func_01B00BA8(W3Task *t)
{
    float off[4];
    float pos[4];
    RcefMainCtx *c = &D_00313CB0;
    int caster = c->caster;
    RcefObj *o;

    rcefPlaySe(0);
    o = rcefMainCreateTask(c, func_01B01328);
    o->task.frame[o->task.sp].count = 0;
    off[0] = 0.0f;
    off[1] = 23.0f;
    off[2] = 0.0f;
    off[3] = 0.0f;
    rcefGetChrElemPos(caster, 0x18, off, pos);
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0.0f;

    o = rcefMainCreateTask(c, func_01B01328);
    o->task.frame[o->task.sp].count = 1;
    off[0] = 0.0f;
    off[1] = -23.0f;
    off[2] = 0.0f;
    off[3] = 0.0f;
    rcefGetChrElemPos(caster, 0x25, off, pos);
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0.0f;

    rcefMainCreateTask(c, func_01B016C8);
    rcefTaskSetSeq(t, func_01B00D28);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}
