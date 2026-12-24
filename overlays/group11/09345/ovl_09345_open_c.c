/* Battle-effect overlay 09345: 0x01B01018..0x01B01604 */
#include "rcef_overlay.h"
#include "vu0.h"

extern float g_projectile_landing_positions[][4];
extern int g_volley_target_ids[];

void rcefObjAttachChr(RcefObj *o, int chr, int bone);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);
float rcefGetChrDir(int chr);

void all_attack_task_end_seq(W3Task *t);
void all_attack_upper_muzzle_burst_seq(W3Task *t);
void all_attack_lower_muzzle_burst_seq(W3Task *t);
void all_attack_projectile_impact_seq(W3Task *t);
void all_attack_impact_blast_se_seq(W3Task *t);
void all_attack_impact_se_wait_seq(W3Task *t);
void all_attack_impact_blast_seq(W3Task *t);

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

void all_attack_upper_muzzle_glow_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefMainCtx *c = &g_RcefMainCtx;

    rcefObjAttachChr(o, c->caster, 0x18);
    o->pos[0] = 0.0f;
    o->pos[1] = 23.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 180.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    o->scale[3] = 0;
    rcefMainKickPar(c, o, 0, 3);
    rcefTaskSetSeq(t, all_attack_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void all_attack_lower_muzzle_glow_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefMainCtx *c = &g_RcefMainCtx;

    rcefObjAttachChr(o, c->caster, 0x25);
    o->pos[0] = 0.0f;
    o->pos[1] = -23.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    o->scale[3] = 0;
    rcefMainKickPar(c, o, 0, 3);
    rcefTaskSetSeq(t, all_attack_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void all_attack_spawn_muzzle_pair_seq(W3Task *t)
{
    RcefMainCtx *c = &g_RcefMainCtx;

    rcefMainCreateTask(c, all_attack_upper_muzzle_burst_seq);
    rcefMainCreateTask(c, all_attack_lower_muzzle_burst_seq);
    t->flags |= 4;
}

void all_attack_upper_muzzle_burst_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefMainCtx *c = &g_RcefMainCtx;

    rcefObjAttachChr(o, c->caster, 0x18);
    o->pos[0] = 0.0f;
    o->pos[1] = 23.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 180.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.02f;
    o->scale[1] = 0.02f;
    o->scale[2] = 0.02f;
    o->scale[3] = 0;
    rcefMainKickPar(c, o, 0, 4);
    rcefTaskSetSeq(t, all_attack_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void all_attack_lower_muzzle_burst_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefMainCtx *c = &g_RcefMainCtx;

    rcefObjAttachChr(o, c->caster, 0x25);
    o->pos[0] = 0.0f;
    o->pos[1] = -23.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.02f;
    o->scale[1] = 0.02f;
    o->scale[2] = 0.02f;
    o->scale[3] = 0;
    rcefMainKickPar(c, o, 0, 4);
    rcefTaskSetSeq(t, all_attack_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void all_attack_projectile_launch_seq(W3Task *t)
{
    float p0[4];
    float p1[4];
    float vel[4];
    float acc[4];
    RcefObj *o = (RcefObj *)t;
    int idx = t->frame[t->sp].count;
    float g = 0.6f;
    float z;

    VEC3_COPY(p0, o->pos);
    VEC3_COPY(p1, g_projectile_landing_positions[idx]);
    VEC3_SUB(vel, p1, p0);
    VEC3_SCALE(vel, vel, 1.0f / 30.0f);
    vel[1] -= 9.6f;
    z = 0.0f;
    acc[3] = z;
    acc[2] = z;
    acc[0] = z;
    acc[1] = g;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = z;
    o->acc[0] = z;
    o->acc[1] = g;
    o->acc[2] = z;
    o->acc[3] = z;
    o->scale[0] = 0.06f;
    o->scale[1] = 0.06f;
    o->scale[2] = 0.06f;
    o->scale[3] = z;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, all_attack_projectile_impact_seq);
    rcefTaskWait(t, 20);
}

void all_attack_projectile_impact_seq(W3Task *t)
{
    int idx = t->frame[t->sp].count;
    RcefObj *o;
    float ang;
    float *p;

    if (idx & 1) {
        o = rcefMainCreateTask(&g_RcefMainCtx, all_attack_impact_blast_seq);
    } else {
        o = rcefMainCreateTask(&g_RcefMainCtx, all_attack_impact_blast_se_seq);
    }
    ang = rcefGetChrDir(g_volley_target_ids[idx / 2]);
    p = g_projectile_landing_positions[idx];
    o->pos[0] = p[0];
    o->pos[1] = p[1] - 0.1f;
    o->pos[2] = p[2];
    o->pos[3] = 0.0f;
    o->rot[0] = 0.0f;
    o->rot[1] = (-ang - 1.5707964f) * 57.29578f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    rcefTaskSetSeq(t, all_attack_task_end_seq);
    rcefTaskWait(t, 10);
}

void all_attack_impact_blast_se_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjSetMode(o, 0x40);
    o->scale[0] = 0.05f;
    o->scale[1] = 0.05f;
    o->scale[2] = 0.05f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, all_attack_impact_se_wait_seq);
    rcefTaskWait(t, 9);
}
