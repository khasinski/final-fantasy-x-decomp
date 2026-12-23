/* Battle-effect overlay 09345: 0x01B00DF8..0x01B00F58 */
#include "rcef_overlay.h"

void rcefPlaySe(int a0);
void rcefGetChrElemPos(int chr, int bone, float *in_off, float *out_pos);

void all_attack_recover_motion_seq(W3Task *t);
void all_attack_projectile_launch_seq(W3Task *t);

void all_attack_second_volley_fire_seq(W3Task *t)
{
    float off[4];
    float pos[4];
    RcefMainCtx *c = &g_RcefMainCtx;
    int caster = c->caster;
    RcefObj *o;

    rcefPlaySe(0);
    o = rcefMainCreateTask(c, all_attack_projectile_launch_seq);
    o->task.frame[o->task.sp].count = 2;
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
    o->task.frame[o->task.sp].count = 3;
    off[0] = 0.0f;
    off[1] = -23.0f;
    off[2] = 0.0f;
    off[3] = 0.0f;
    rcefGetChrElemPos(caster, 0x25, off, pos);
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0.0f;

    rcefTaskSetSeq(t, all_attack_recover_motion_seq);
    rcefTaskWait(t, 5);
}
