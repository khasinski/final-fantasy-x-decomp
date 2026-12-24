/* Effect 09570 (Slime): the caster shoots at every target, one after the other. For each target a chain of RCEF tasks
 * turns the caster, starts a particle at its bone 49 and sends a second particle from there, which reaches the target
 * after 8 frames. Then a third particle and the damage follow. After the last shot the caster plays its end motion. */
/* EE Battle-Effect Overlay: group 0x11, file 09570
 * Load base: 0x01B00000, .text: 0x01B00580..0x01B00DD8 (24 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcefSetChrDirTarget2(int a0, int a1, int a2, int a3);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
float rcVec3fLength(Vec4 *v);

void rcef_seq_ready0_wait_motion(W3Task *t);
void slime_seq_aim_first_target(W3Task *t);
void slime_seq_spit_muzzle_first(W3Task *t);
void slime_seq_launch_first_and_branch(W3Task *t);
void slime_seq_aim_next_target(W3Task *t);
void slime_seq_spit_muzzle_next(W3Task *t);
void slime_seq_launch_next_and_loop(W3Task *t);
void slime_seq_end_motion_wait(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void slime_spit_muzzle_par_task(W3Task *t);
void slime_projectile_par_task(W3Task *t);
void slime_splash_delay_task(W3Task *t);
void slime_splash_hit_and_damage(W3Task *t);

void slime_seq_wait_cue_idle(W3Task *t)
{
    g_target_index = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, slime_seq_aim_first_target);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void slime_seq_aim_first_target(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetChrDirTarget2(caster, g_RcefMainCtx.targets[0], 2, 4);
    rcefSetMotion(caster, 186);
    rcefTaskSetSeq(t, slime_seq_spit_muzzle_first);
    rcefTaskWait(t, 35);
}

void slime_seq_spit_muzzle_first(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, slime_spit_muzzle_par_task);
    rcefTaskSetSeqCont(t, slime_seq_launch_first_and_branch);
}

void slime_seq_launch_first_and_branch(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, slime_projectile_par_task);
    g_target_index++;
    if (g_RcefMainCtx.target_count >= 2) {
        rcefTaskSetSeq(t, slime_seq_aim_next_target);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
    } else {
        rcefTaskSetSeq(t, slime_seq_end_motion_wait);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
    }
}

void slime_seq_aim_next_target(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetChrDirTarget2(caster, g_RcefMainCtx.targets[g_target_index], 4, 8);
    rcefSetMotion(caster, 187);
    rcefTaskSetSeq(t, slime_seq_spit_muzzle_next);
    rcefTaskWait(t, 30);
}

void slime_seq_spit_muzzle_next(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, slime_spit_muzzle_par_task);
    rcefTaskSetSeqCont(t, slime_seq_launch_next_and_loop);
}

void slime_seq_launch_next_and_loop(W3Task *t)
{
    W3Task *r = RcefStartTask(&g_RcefMainCtx, slime_projectile_par_task);
    int i;

    i = g_target_index;
    r->frame[r->sp].count = i;
    g_target_index = i + 1;
    if (i + 1 < g_RcefMainCtx.target_count) {
        rcefTaskSetSeqCont(t, slime_seq_aim_next_target);
    } else {
        rcefTaskSetSeqCont(t, slime_seq_end_motion_wait);
    }
}

void slime_seq_end_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_reset_caster_motion(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void slime_spit_muzzle_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 49);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[2] = -5.0f;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void slime_projectile_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float q[4];
    float d[4];
    int caster = g_RcefMainCtx.caster;
    int idx;
    int tgt;
    W3Task *r;
    float k;

    rcefPlaySe(0);
    idx = t->frame[t->sp].count;
    tgt = g_RcefMainCtx.targets[idx];
    r = RcefStartTask(&g_RcefMainCtx, slime_splash_delay_task);
    r->frame[r->sp].count = idx;
    rcefGetChrPos(caster, 49, p);
    rcefGetChrPosOpt(tgt, 6, q);
    VEC3_SUB(d, q, p);
    rcVec3fLength((Vec4 *)d);
    k = 0.125f;
    VEC3_SCALE(d, d, k);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->vel[0] = d[0];
    o->vel[1] = d[1];
    o->vel[2] = d[2];
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 8);
}

void slime_splash_delay_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[t->frame[t->sp].count], 6);
    rcefObjSetMode(o, 16);
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.15f;
    rcefTaskSetSeq(t, slime_splash_hit_and_damage);
    rcefTaskWait(t, 8);
}

void slime_splash_hit_and_damage(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefSetDamage(g_RcefMainCtx.targets[t->frame[t->sp].count], 0);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, slime_seq_wait_cue_idle);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&g_RcefMainCtx);
    return 0;
}

int rcef_ovl_callback14_stub(void) { return 0; }
int rcef_ovl_callback18_stub(void) { return 0; }
int rcef_ovl_callback3c_stub(void) { return 0; }
int rcef_ovl_callback20_stub(void) { return 0; }
