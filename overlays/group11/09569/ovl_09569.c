/* Effect 09569 (Megaton): attack on the first target, a chain of RCEF tasks. The caster moves to the target; then a
 * hit particle and the damage start on the target while the caster moves back to its battle position. If the damage
 * does not kill the target, it is also knocked down: it plays the motions 72 to 74 and gets up again as far as its HP
 * state allows. */
/* EE Battle-Effect Overlay: group 0x11, file 09569 (group_index 542)
 * Load base: 0x01B00000, .text: 0x01B00580..0x01B00EB8
 *
 * Effect scene: caster/charge sequence — bind motes on the caster and target,
 * per-target motion cues (72..74, 176..180, 35/36) and a ring flash finish.
 */
#include "rcef_overlay.h"

extern void rcefSetMove(int chr_id, int a1, int a2, int a3, int t0, int t1, float f12, float f13, float f14, float f15, float f16);
extern void rcefResetMotion(int chr_id);
extern int MsGetDamageStatus(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[8];
extern int g_target_will_die; /* current bind target pointer */

void rcef_seq_ready0_wait_motion(W3Task *t);
void megaton_seq_approach_start(W3Task *t);
void megaton_seq_play_se0_wait70(W3Task *t);
void megaton_seq_impact_delay10(W3Task *t);
void megaton_seq_impact_and_retreat(W3Task *t);
void megaton_seq_delay13_to_wait(W3Task *t);
void rcef_seq_wait_only_task(W3Task *t);
void rcef_seq_advance_finish(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void megaton_target_hit_par_task(W3Task *t);
void megaton_caster_motion_176_wait(W3Task *t);
void megaton_caster_motion_177_delay(W3Task *t);
void megaton_caster_motion_178_wait(W3Task *t);
void megaton_caster_motion_179_wait(W3Task *t);
void megaton_caster_motion_180_wait(W3Task *t);
void rcef_seq_reset_caster_and_finish(W3Task *t);
void megaton_target_motion_72_wait(W3Task *t);
void megaton_target_motion_73_delay(W3Task *t);
void megaton_target_motion_74_branch(W3Task *t);
void megaton_target_recovery_motion_wait(W3Task *t);
void rcef_seq_reset_target0_and_finish(W3Task *t);
int rcef_ovl_init(int eff_id);

void megaton_seq_init_status_wait_cue(W3Task *t)
{
    g_target_will_die = MsGetDamageStatus(g_RcefMainCtx.eff_id, g_RcefMainCtx.targets[0], 0, 0, 0, 0, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, megaton_seq_approach_start);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void megaton_seq_approach_start(W3Task *t)
{
    W3Task *task = t;

    rcefSetMove(g_RcefMainCtx.caster, 11, 0, 84, 32, 32, 0.0f, 20.0f, 0.0f, 0.0f, 0.0f);
    rcefMainCreateTask(&g_RcefMainCtx, megaton_caster_motion_176_wait);
    rcefTaskSetSeq(task, megaton_seq_play_se0_wait70);
    rcefTaskWait(task, 13);
}

void megaton_seq_play_se0_wait70(W3Task *t)
{
    rcefPlaySe(0);
    rcefTaskSetSeq(t, megaton_seq_impact_delay10);
    rcefTaskWait(t, 70);
}

void megaton_seq_impact_delay10(W3Task *t)
{
    rcefTaskSetSeq(t, megaton_seq_impact_and_retreat);
    rcefTaskWait(t, 10);
}

/* caster motion 1 + bind check + charge kick */
void megaton_seq_impact_and_retreat(W3Task *t)
{
    W3Task *task = t;

    rcefSetMove(g_RcefMainCtx.caster, 1, 0, 104, 32, 32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    rcefMainCreateTask(&g_RcefMainCtx, megaton_target_hit_par_task);
    if (g_target_will_die == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, megaton_target_motion_72_wait);
    }
    rcefTaskSetSeq(task, rcef_seq_wait_only_task);
    rcefTaskWait(task, 13);
}

void megaton_seq_delay13_to_wait(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_wait_only_task);
    rcefTaskWait(t, 13);
}

void rcef_seq_wait_only_task(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_advance_finish);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_advance_finish(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

/* bind mote on the target */
void megaton_target_hit_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int chr = g_RcefMainCtx.targets[0];

    if (g_target_will_die != 0) {
        rcefSetDamage(chr, 0);
    } else {
        rcefSetDamage(chr, 2);
    }
    rcefObjAttachChrOpt(o, chr, 0);
    rcefObjSetMode(o, 16);
    o->scale[0] = 0.05f;
    o->scale[1] = 0.05f;
    o->scale[2] = 0.05f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* caster motion 176 + frame save */
void megaton_caster_motion_176_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 176);
    rcefTaskSetSeq(t, megaton_caster_motion_177_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 177 */
void megaton_caster_motion_177_delay(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 177);
    rcefTaskSetSeq(t, megaton_caster_motion_178_wait);
    rcefTaskWait(t, 38);
}

/* caster motion 178 + frame save */
void megaton_caster_motion_178_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, megaton_caster_motion_179_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 179 + frame save */
void megaton_caster_motion_179_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 179);
    rcefTaskSetSeq(t, megaton_caster_motion_180_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

/* caster motion 180 + frame save */
void megaton_caster_motion_180_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 180);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_and_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = caster;
}

void rcef_seq_reset_caster_and_finish(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetCasterMotion();
    o->task.flags |= 4;
}

/* target motion 72 + frame save */
void megaton_target_motion_72_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = g_RcefMainCtx.targets[0];

    rcefSetMotion(target, 72);
    rcefTaskSetSeq(t, megaton_target_motion_73_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = target;
}

/* target motion 73 */
void megaton_target_motion_73_delay(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = g_RcefMainCtx.targets[0];

    rcefSetMotion(target, 73);
    rcefTaskSetSeq(t, megaton_target_motion_74_branch);
    rcefTaskWait(t, 15);
}

/* target motion 74 + branch on motion state */
void megaton_target_motion_74_branch(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = g_RcefMainCtx.targets[0];
    rcefSetMotion(target, 74);
    if (MsGetChrStatWeak(target) < 2) {
        rcefTaskSetSeq(t, megaton_target_recovery_motion_wait);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        o->task.frame[o->task.sp].count = target;
    } else {
        rcefTaskSetSeq(t, rcef_seq_reset_target0_and_finish);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        o->task.frame[o->task.sp].count = target;
    }
}

/* target motion 35/36 branch + frame save */
void megaton_target_recovery_motion_wait(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int target = g_RcefMainCtx.targets[0];

    if (MsGetChrStatWeak(target) <= 0) {
        rcefSetMotion(target, 35);
    } else {
        rcefSetMotion(target, 36);
    }
    rcefTaskSetSeq(t, rcef_seq_reset_target0_and_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    o->task.frame[o->task.sp].count = target;
}

/* end target motion + clear flag */
void rcef_seq_reset_target0_and_finish(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetMotion(g_RcefMainCtx.targets[0]);
    o->task.flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, megaton_seq_init_status_wait_cue);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini(&g_RcefMainCtx);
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

int rcef_ovl_callback14_stub(void)
{
    return 0;
}

int rcef_ovl_callback18_stub(void)
{
    return 0;
}

int rcef_ovl_callback3c_stub(void)
{
    return 0;
}

int rcef_ovl_callback20_stub(void)
{
    return 0;
}