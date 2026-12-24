/* EE Battle-Effect Overlay: group 0x11, file 09404 (part 1: 0x01B00738..0x01B00D68, 15 functions) */
#include "rcef_overlay.h"

extern RcefObj *g_shell_obj;
extern s32 g_smoke_trail_frames_left;
extern s32 g_RcefMainCaster;

void rcefColorFade(unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, int frames);

void rcef_seq_ready0_wait_motion(W3Task *t);
void mortar_seq_windup_motion_184_wait(W3Task *t);
void mortar_seq_aim_motion_185(W3Task *t);
void mortar_seq_darken_and_charge(W3Task *t);
void mortar_seq_fire_motion_delay24(W3Task *t);
void mortar_seq_launch_shell_wait_motion(W3Task *t);
void mortar_seq_recoil_motion_delay30(W3Task *t);
void mortar_seq_impact_flash_damage(W3Task *t);
void mortar_seq_restore_color_delay20(W3Task *t);
void mortar_seq_end_motion_188_wait(W3Task *t);
void rcef_seq_reset_caster_wait_only(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void mortar_charge_par_task(W3Task *t);
void mortar_muzzle_par_task(W3Task *t);
extern void mortar_shell_arc_par_task(W3Task *t);
extern void mortar_ground_blast_par_task(W3Task *t);

void mortar_seq_init_wait_cue(W3Task *t)
{
    g_shell_obj = 0;
    g_smoke_trail_frames_left = 60;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, mortar_seq_darken_and_charge);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void mortar_seq_windup_motion_184_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 184);
    rcefTaskSetSeq(t, mortar_seq_aim_motion_185);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void mortar_seq_aim_motion_185(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 185);
    rcefTaskSetSeq(t, mortar_seq_darken_and_charge);
}

void mortar_seq_darken_and_charge(W3Task *t)
{
    rcefColorSet(0, 0, 0, 0x40, 15);
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_charge_par_task);
    rcefTaskSetSeq(t, mortar_seq_fire_motion_delay24);
    rcefTaskWait(t, 36);
}

void mortar_seq_fire_motion_delay24(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 186);
    rcefTaskSetSeq(t, mortar_seq_launch_shell_wait_motion);
    rcefTaskWait(t, 24);
}

void mortar_seq_launch_shell_wait_motion(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;
    RcefObj *r;

    rcefColorFade(0xFF, 0xFF, 0xFF, 0x80, 0, 0, 0, 0x40, 8);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_muzzle_par_task);
    r = rcefMainCreateTask(&g_RcefMainCtx, mortar_shell_arc_par_task);
    g_shell_obj = r;
    rcefTaskSetSeq(t, mortar_seq_recoil_motion_delay30);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void mortar_seq_recoil_motion_delay30(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 187);
    rcefTaskSetSeq(t, mortar_seq_impact_flash_damage);
    rcefTaskWait(t, 30);
}

void mortar_seq_impact_flash_damage(W3Task *t)
{
    rcefColorFade(0xFF, 0xFF, 0xFF, 0x80, 0, 0, 0, 0x40, 12);
    rcefPlaySe(1);
    rcefSetDamage(-5, 0);
    rcefMainCreateTask(&g_RcefMainCtx, mortar_ground_blast_par_task);
    rcefTaskSetSeq(t, mortar_seq_restore_color_delay20);
    rcefTaskCallSeq(t, rcefTaskWaitColorSeq);
}

void mortar_seq_restore_color_delay20(W3Task *t)
{
    rcefColorFade(0, 0, 0, 0x40, 0, 0, 0, 0, 15);
    rcefTaskSetSeq(t, mortar_seq_end_motion_188_wait);
    rcefTaskWait(t, 20);
}

void mortar_seq_end_motion_188_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 188);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_only);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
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

void mortar_charge_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.caster, 6);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -20.0f;
    o->pos[3] = 0;
    o->rot[0] = -15.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.25f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 3);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void mortar_muzzle_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.caster, 6);
    o->pos[0] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -13.0f;
    o->pos[3] = 0;
    o->rot[0] = -15.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = 0.0f;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.15f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}
