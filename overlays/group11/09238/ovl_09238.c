/* Effect 09238 (Gastric Juice, Mega Gastric Juice): The whole scene, a chain of steps run by the rcef task system. 43
 * frames into its motion the caster fires: one particle at its joint 140, and a stretched one that flies to the first
 * target in 10 frames. Then the hit particle starts on the target and two frames later the damage is applied. Full-
 * Auto (09239) uses the same shot fourteen times. */
/* EE Battle-Effect Overlay: group 0x11, file 09238
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B00C70 (23 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern void *g_target_rcef_chr;
extern int g_target_rcef_chr_frame;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefChrNew(void *obj, int a1, int a2, int a3);
void rcefChrDraw(void *obj);

void rcef_seq_ready0_wait_motion(W3Task *t);
void gastric_juice_seq_windup_delay(W3Task *t);
void gastric_juice_seq_fire_bolt(W3Task *t);
void gastric_juice_seq_spawn_impact(W3Task *t);
void gastric_juice_seq_damage_wait_motion(W3Task *t);
void rcef_seq_reset_caster_wait_only(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void gastric_juice_muzzle_par_task(W3Task *t);
void gastric_juice_bolt_par_task(W3Task *t);
void gastric_juice_impact_par_task(W3Task *t);
void gastric_juice_chr_overlay_draw(W3Task *t);

void gastric_juice_seq_wait_cue_idle(W3Task *t)
{
    g_target_rcef_chr = 0;
    g_target_rcef_chr_frame = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, gastric_juice_seq_windup_delay);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void gastric_juice_seq_windup_delay(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 98);
    rcefTaskSetSeq(t, gastric_juice_seq_fire_bolt);
    rcefTaskWait(t, 43);
}

void gastric_juice_seq_fire_bolt(W3Task *t)
{
    rcefPlaySe(0);
    rcefPlaySe(1);
    rcefMainCreateTask(&g_RcefMainCtx, gastric_juice_muzzle_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, gastric_juice_bolt_par_task);
    rcefTaskSetSeq(t, gastric_juice_seq_spawn_impact);
    rcefTaskWait(t, 10);
}

void gastric_juice_seq_spawn_impact(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, gastric_juice_impact_par_task);
    rcefTaskSetSeq(t, gastric_juice_seq_damage_wait_motion);
    rcefTaskWait(t, 2);
}

void gastric_juice_seq_damage_wait_motion(W3Task *t)
{
    rcefSetDamage(g_RcefMainCtx.targets[0], 0);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = g_RcefMainCtx.caster;
}

void rcef_seq_reset_caster_wait_only(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void gastric_juice_muzzle_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 140);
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
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void gastric_juice_bolt_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float q[4];
    float e[4];
    float d[4];
    float m[4];
    float k;

    o->flagsBC |= 0x2000;
    rcefGetChrPos(g_RcefMainCtx.caster, 140, p);
    rcefGetChrPosOpt(g_RcefMainCtx.targets[0], 6, q);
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
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 10);
}

void gastric_juice_impact_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefPlaySe(2);
    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 6);
    rcefObjSetMode(o, 16);
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void gastric_juice_chr_overlay_init(W3Task *t)
{
    g_target_rcef_chr = rcefChrAlloc();
    rcefChrNew(g_target_rcef_chr, g_RcefMainFirstTarget, 1, 1);
    rcefTaskSetSeq(t, gastric_juice_chr_overlay_draw);
}

void gastric_juice_chr_overlay_draw(W3Task *t)
{
    rcefChrDraw(g_target_rcef_chr);
    if (++g_target_rcef_chr_frame >= 60) {
        rcefChrDelete(g_target_rcef_chr);
        rcefTaskSetSeq(t, rcef_seq_task_finish);
    }
}

void gastric_juice_chr_overlay_finish(W3Task *t)
{
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, gastric_juice_seq_wait_cue_idle);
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
