/* Effect 09356 (Thrust Kick): whole scene as steps of the resident RCEF task system. The caster approaches the first
 * target, kicks and moves back, with particles on caster and target. If the damage data says that the target gets the
 * Eject status, the target is thrown up while it turns over and then shot away with a white flash; otherwise it only
 * plays a damage motion on its place. Both ways apply the damage. */
/* EE Battle-Effect Overlay: group 0x11, file 09356 (group_index 300)
 * Load base: 0x01B00000, .text: 0x01B005F8..0x01B013C0 (27 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern int rcefGetChrElemNo(int, int);

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_motion_frame;
extern int D_01B013C0[];
extern u8 g_target_base_mtx[];
extern float g_target_offset[4];
extern float g_target_velocity[4];
extern float g_target_accel[4];
extern float g_target_scale[3];
extern Chr *g_target_chr;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

void rcefPlaySe(int se_id);
void rcefSetMove(int chr_id, int a1, int a2, int a3, int t0, int t1, float f12, float f13, float f14, float f15, float f16);
void rcefSetMotion(int chr_id, int motion_id);
float rcefGetChrDir(int chr_id);
float rcefLerp(int a0, float f12, float f13, float f14);
void rcefBlurStart(int a0, int a1, int a2);
void rcefSetChrBaseMatrix(s32 id, float *src, float *dst);
void rcefResetChrBaseMatrix(int chr_id);
void rcefCalcChrElemRotMatrix(int chr_id, int a1, void *out, float *in);
void rcefColorFade(unsigned char a0, unsigned char a1, unsigned char a2, unsigned char a3, unsigned char t0, unsigned char t1, unsigned char t2, unsigned char t3, int s0);
void MsDamageSetMotion(int chr_id, int a1, int a2);

void rcef_seq_ready0_wait_motion(W3Task *t);
void thrust_kick_seq_approach_kick_motion(W3Task *t);
void thrust_kick_seq_impact_burst_delay24(W3Task *t);
void thrust_kick_seq_wait_kick_motion(W3Task *t);
void thrust_kick_seq_retreat_motion_178(W3Task *t);
void thrust_kick_seq_land_motion_179(W3Task *t);
void rcef_seq_reset_caster_wait_sound(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void thrust_kick_caster_opt7_par_task(W3Task *t);
void thrust_kick_target_opt6_par_task(W3Task *t);
void thrust_kick_target_dust_delay23(W3Task *t);
void thrust_kick_kick_par2_wait(W3Task *t);
void thrust_kick_eject_setup_delay18(W3Task *t);
void thrust_kick_eject_spin_phase1(W3Task *t);
void thrust_kick_eject_spin_phase2(W3Task *t);
void thrust_kick_stagger_setup_delay18(W3Task *t);
void thrust_kick_stagger_step_task(W3Task *t);

void thrust_kick_seq_init_stream1_wait_cue(W3Task *t)
{
    int c;
    float z = 0;

    c = g_RcefMainCtx.targets[0];
    D_01B013C0[4] = 0;
    g_target_offset[0] = g_target_offset[1] = g_target_offset[2] = g_target_offset[3] = z;
    g_target_velocity[0] = g_target_velocity[1] = g_target_velocity[2] = g_target_velocity[3] = z;
    g_target_accel[0] = g_target_accel[1] = g_target_accel[2] = g_target_accel[3] = z;
    g_target_chr = rcefGetChrHandle(c);
    Ch_GetScale(g_target_chr, &g_target_scale[0], &g_target_scale[1], &g_target_scale[2]);
    rcefPlayStream(1, 0);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, thrust_kick_seq_approach_kick_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void thrust_kick_seq_approach_kick_motion(W3Task *t)
{
    int v;
    int tgt = g_RcefMainCtx.targets[0];
    int caster = g_RcefMainCtx.caster;
    float z;

    rcefPlaySe(0);
    MsGetDamageStatus(g_RcefMainCtx.eff_id, tgt, 0, 0, &v, 0, 0, 0);
    if ((v >> BTL_ST2_EJECT) & 1) {
        rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_eject_setup_delay18);
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_stagger_setup_delay18);
    }
    z = 0;
    rcefSetMove(caster, 2, 0, 20, 32, 32, z, 15.0f, z, z, z);
    rcefSetMotion(caster, 176);
    rcefTaskSetSeq(t, thrust_kick_seq_impact_burst_delay24);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void thrust_kick_seq_impact_burst_delay24(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_caster_opt7_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_target_opt6_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_target_dust_delay23);
    rcefSetMotion(caster, 177);
    rcefTaskSetSeq(t, thrust_kick_seq_wait_kick_motion);
    rcefTaskWait(t, 24);
}

void thrust_kick_seq_wait_kick_motion(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefTaskSetSeq(t, thrust_kick_seq_retreat_motion_178);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void thrust_kick_seq_retreat_motion_178(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMove(caster, 1, 0, 10, 32, 32, 0, 0, 1.0f, 0.4f, 0);
    rcefSetMotion(caster, 178);
    rcefTaskSetSeq(t, thrust_kick_seq_land_motion_179);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void thrust_kick_seq_land_motion_179(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 179);
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_sound);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_reset_caster_wait_sound(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitSoundCueSeq);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void thrust_kick_caster_opt7_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int caster = g_RcefMainCtx.caster;

    rcefObjSetMode(o, 16);
    rcefObjAttachChrOpt(o, caster, 7);
    o->pos[0] = 0;
    o->pos[1] = 5.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 180.0f;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void thrust_kick_target_opt6_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 6);
    o->scale[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void thrust_kick_target_dust_delay23(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainFirstTarget, 6);
    rcefObjSetMode(o, 64);
    o->pos[0] = 0;
    o->pos[1] = -7.0f;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    rcefTaskSetSeq(t, thrust_kick_kick_par2_wait);
    rcefTaskWait(t, 23);
}

void thrust_kick_kick_par2_wait(W3Task *t)
{
    rcefMainKickPar(&g_RcefMainCtx, (RcefObj *)t, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void thrust_kick_eject_setup_delay18(W3Task *t)
{
    float y = g_target_scale[1];

    g_target_velocity[1] = y * -2.5f;
    g_target_accel[1] = y * 4.75f / 20.0f;
    rcefTaskSetSeq(t, thrust_kick_eject_spin_phase1);
    rcefTaskWait(t, 18);
}

#define SHARED_FN thrust_kick_eject_spin_phase1
#define SHARED_S1 g_target_motion_frame
#define SHARED_S2 g_target_base_mtx
#define SHARED_S3 g_target_offset
#define SHARED_S4 g_target_velocity
#define SHARED_S5 g_target_accel
#define SHARED_S6 g_target_scale
#define SHARED_S7 thrust_kick_eject_spin_phase2
#include "shared/func_01B00D30_09356.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7

void thrust_kick_eject_spin_phase2(W3Task *t)
{
    int tgt = g_RcefMainFirstTarget;
    int hnd;
    float p[4];

    hnd = rcefGetChrElemNo(tgt, 6);
    p[0] = 0;
    p[1] = rcefGetChrDir(tgt);
    p[2] = (float)g_target_motion_frame * 1.5707964f / 30.0f + 3.1415927f;
    rcefCalcChrElemRotMatrix(tgt, hnd, g_target_base_mtx, p);
    VEC3_ADD(g_target_base_mtx + 48, g_target_base_mtx + 48, g_target_offset);
    VEC3_ADD(g_target_offset, g_target_offset, g_target_velocity);
    VEC3_ADD(g_target_velocity, g_target_velocity, g_target_accel);
    rcefSetChrBaseMatrix(tgt, (float *)g_target_base_mtx, 0);
    if (g_target_motion_frame == 5) {
        rcefColorFade(255, 255, 255, 64, 0, 0, 0, 0, 16);
    }
    g_target_motion_frame++;
    if (g_target_motion_frame >= 31) {
        rcefSetDamage(tgt, 0);
        rcefResetChrBaseMatrix(tgt);
        rcefTaskSetSeq(t, rcef_seq_task_finish);
    }
}

void thrust_kick_stagger_setup_delay18(W3Task *t)
{
    g_target_velocity[1] = g_target_accel[1] = 0;
    rcefTaskSetSeq(t, thrust_kick_stagger_step_task);
    rcefTaskWait(t, 18);
}

void thrust_kick_stagger_step_task(W3Task *t)
{
    int tgt = g_RcefMainFirstTarget;
    int hnd;
    float p[4];
    float z;

    hnd = rcefGetChrElemNo(tgt, 6);
    if (g_target_motion_frame == 0) {
        MsDamageSetMotion(tgt, 5, 1);
    }
    z = 0;
    p[0] = z;
    p[1] = rcefGetChrDir(tgt);
    p[2] = z;
    rcefCalcChrElemRotMatrix(tgt, hnd, g_target_base_mtx, p);
    VEC3_ADD(g_target_base_mtx + 48, g_target_base_mtx + 48, g_target_offset);
    VEC3_ADD(g_target_offset, g_target_offset, g_target_velocity);
    VEC3_ADD(g_target_velocity, g_target_velocity, g_target_accel);
    rcefSetChrBaseMatrix(tgt, (float *)g_target_base_mtx, 0);
    g_target_motion_frame++;
    if (g_target_motion_frame >= 21) {
        rcefSetDamage(tgt, 0);
        rcefResetChrBaseMatrix(tgt);
        t->flags |= 4;
    }
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_seq_init_stream1_wait_cue);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((void *)&g_RcefMainCtx);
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
