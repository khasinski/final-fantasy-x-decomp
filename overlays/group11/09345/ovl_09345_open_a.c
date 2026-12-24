/* Battle-effect overlay 09345: 0x01B00BA8..0x01B00D28 */
#include "rcef_overlay.h"

void rcefPlaySe(int a0);
void rcefGetChrElemPos(int chr, int bone, float *in_off, float *out_pos);
void rcefTaskWaitMotionSeq(W3Task *t);

void all_attack_second_volley_motion_seq(W3Task *t);
void all_attack_projectile_launch_seq(W3Task *t);
void all_attack_damage_delay_seq(W3Task *t);

void all_attack_first_volley_fire_seq(W3Task *t)
{
    float off[4];
    float pos[4];
    RcefMainCtx *c = &g_RcefMainCtx;
    int caster = c->caster;
    RcefObj *o;

    rcefPlaySe(0);
    o = rcefMainCreateTask(c, all_attack_projectile_launch_seq);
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

    o = rcefMainCreateTask(c, all_attack_projectile_launch_seq);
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

    rcefMainCreateTask(c, all_attack_damage_delay_seq);
    rcefTaskSetSeq(t, all_attack_second_volley_motion_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}
