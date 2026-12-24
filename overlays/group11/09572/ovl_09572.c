/* EE Battle-Effect Overlay: group 0x11, file 09572 (group_index 528)
 * Load base: 0x01B00000, .text: 0x01B00580..0x01B00CB8
 *
 * Effect scene: a shielding aura blinks on the target while its mesh alpha
 * pulses, then sparks burst upward and the target flashes twice.
 */
#include "rcef_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[8];
extern int g_shell_break_frame; /* blink tick counter */

void rcef_seq_ready0_wait_motion(W3Task *t);
void broken_shell_seq_start_motion(W3Task *t);
void broken_shell_seq_crack_and_fade(W3Task *t);
void rcef_seq_advance_finish(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void broken_shell_spark_par_task(W3Task *t);
void broken_shell_shatter_par_task(W3Task *o);
void broken_shell_caster_motion_194_wait(W3Task *t);
void rcef_seq_reset_caster_and_finish(W3Task *t);
void broken_shell_seq_init_wait_cue(W3Task *t)
{
    Chr *chr = rcefGetChrHandle(g_RcefMainCtx.caster);

    Ch_ModelSetAlpha(chr, 1, 1.0f);
    Ch_ModelSetHide(chr, 1, 0);
    g_shell_break_frame = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, broken_shell_seq_start_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void broken_shell_seq_start_motion(W3Task *t)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, broken_shell_caster_motion_194_wait);
    rcefTaskSetSeqCont(t, broken_shell_seq_crack_and_fade);
}

void broken_shell_seq_crack_and_fade(W3Task *t)
{
    Chr *chr = rcefGetChrHandle(g_RcefMainCtx.caster);
    RcefObj *o = (RcefObj *)t;

    if (g_shell_break_frame < 20) {
        if ((g_shell_break_frame & 7) == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, broken_shell_spark_par_task);
        }
    } else if (g_shell_break_frame < 70) {
        if (g_shell_break_frame % 5 == 0) {
            rcefMainCreateTask(&g_RcefMainCtx, broken_shell_spark_par_task);
        }
    } else if (g_shell_break_frame % 3 == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, broken_shell_spark_par_task);
    }
    if (g_shell_break_frame >= 100) {
        if (g_shell_break_frame == 100) {
            rcefMainCreateTask(&g_RcefMainCtx, broken_shell_shatter_par_task);
        }
        if (g_shell_break_frame < 120) {
            float v = (float)(g_shell_break_frame - 100) / 20.0f;

            Ch_ModelSetAlpha(chr, 1, 1.0f - v);
        } else {
            Ch_ModelSetHide(chr, 1, 1);
            rcefTaskSetSeq(t, rcef_seq_advance_finish);
            rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
        }
    }
    g_shell_break_frame = g_shell_break_frame + 1;
}

void rcef_seq_advance_finish(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}
/* rising spark with a random jitter, spawned at the target */
void broken_shell_spark_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float dir[4] __attribute__((aligned(16))); /* VU0 reads and writes a full quadword. */
    float pos[3];
    float vel[3];
    float k = 4.656612873077393e-10f;
    float one = 1.0f;
    float h;
    int caster = g_RcefMainCtx.caster;

    dir[0] = (float)rand() * k * 2.0f - one;
    dir[1] = (float)rand() * k * 2.0f - one;
    dir[2] = (float)rand() * k * 2.0f - one;
    sceVu0Normalize(dir, dir);
    h = (float)rand() * k * 20.0f + 10.0f;
    sceVu0ScaleVectorXYZ(pos, dir, h);
    sceVu0ScaleVectorXYZ(vel, dir, 0.1f);
    o->flagsBC |= 0x2000;
    rcefObjAttachChr(o, caster, 235);
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0;
    o->rot[0] = 90.0f;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.75f;
    o->scale[1] = 0.75f;
    o->scale[2] = 0.75f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

/* target flash: bind to the caster's chr, tint, kick a spark */
void broken_shell_shatter_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    o->flagsBC |= 0x10;
    rcefObjAttachChr(o, caster, 235);
    o->pos[0] = 0;
    o->pos[1] = 15.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->rot[0] = -30.0f;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.65f;
    o->scale[1] = 0.65f;
    o->scale[2] = 0.65f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(&o->task, rcef_seq_task_finish);
    rcefTaskCallSeq(&o->task, rcefTaskWaitParEndSeq);
}

/* second flash on the same target (bigger, tinted red) */
void broken_shell_caster_motion_194_wait(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefSetMotion(caster, 194);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_and_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_reset_caster_and_finish(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefResetCasterMotion();
    o->task.flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E40000, 0x000C0000, (u8 *)0x01D40000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, broken_shell_seq_init_wait_cue);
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
