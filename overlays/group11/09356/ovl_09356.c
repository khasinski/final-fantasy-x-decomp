/* EE Battle-Effect Overlay: group 0x11, file 09356 (group_index 300)
 * Load base: 0x01B00000, .text: 0x01B005F8..0x01B013C0 (27 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern int rcefGetChrElemNo(int, int);

extern int D_01B005B8[];
extern u8 D_01B005C0[0x38];
extern int D_01B013D0;
extern int D_01B013C0[];
extern u8 D_01B013E0[];
extern float D_01B01420[4];
extern float D_01B01430[4];
extern float D_01B01440[4];
extern float D_01B01450[3];
extern Chr *D_01B01460;
extern u8 D_01B01470[];
extern s32 g_RcefMainCaster;

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_SCALEF(d, a, kf, tmp) \
    OVL_VEC3_SCALE_F(d, a, kf, tmp)

int func_001BB930_x(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5) __asm__("MsGetDamageStatus");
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

    c = D_00313CB0.targets[0];
    D_01B013C0[4] = 0;
    D_01B01420[0] = D_01B01420[1] = D_01B01420[2] = D_01B01420[3] = z;
    D_01B01430[0] = D_01B01430[1] = D_01B01430[2] = D_01B01430[3] = z;
    D_01B01440[0] = D_01B01440[1] = D_01B01440[2] = D_01B01440[3] = z;
    D_01B01460 = rcefGetChrHandle(c);
    Ch_GetScale(D_01B01460, &D_01B01450[0], &D_01B01450[1], &D_01B01450[2]);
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
    int tgt = D_00313CB0.targets[0];
    int caster = D_00313CB0.caster;
    float z;

    rcefPlaySe(0);
    func_001BB930_x(D_00313CB0.eff_id, tgt, 0, 0, &v, 0, 0, 0);
    if ((v >> 8) & 1) {
        rcefMainCreateTask(&D_00313CB0, thrust_kick_eject_setup_delay18);
    } else {
        rcefMainCreateTask(&D_00313CB0, thrust_kick_stagger_setup_delay18);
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
    int caster = D_00313CB0.caster;

    rcefMainCreateTask(&D_00313CB0, thrust_kick_caster_opt7_par_task);
    rcefMainCreateTask(&D_00313CB0, thrust_kick_target_opt6_par_task);
    rcefMainCreateTask(&D_00313CB0, thrust_kick_target_dust_delay23);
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
    int caster = D_00313CB0.caster;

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
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void thrust_kick_target_opt6_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 6);
    o->scale[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void thrust_kick_target_dust_delay23(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, D_00313E50, 6);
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
    rcefMainKickPar(&D_00313CB0, (RcefObj *)t, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void thrust_kick_eject_setup_delay18(W3Task *t)
{
    float y = D_01B01450[1];

    D_01B01430[1] = y * -2.5f;
    D_01B01440[1] = y * 4.75f / 20.0f;
    rcefTaskSetSeq(t, thrust_kick_eject_spin_phase1);
    rcefTaskWait(t, 18);
}

#define SHARED_FN thrust_kick_eject_spin_phase1
#define SHARED_S1 D_01B013D0
#define SHARED_S2 D_01B013E0
#define SHARED_S3 D_01B01420
#define SHARED_S4 D_01B01430
#define SHARED_S5 D_01B01440
#define SHARED_S6 D_01B01450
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
    int tgt = D_00313E50;
    int hnd;
    float p[4];

    hnd = rcefGetChrElemNo(tgt, 6);
    p[0] = 0;
    p[1] = rcefGetChrDir(tgt);
    p[2] = (float)D_01B013D0 * 1.5707964f / 30.0f + 3.1415927f;
    rcefCalcChrElemRotMatrix(tgt, hnd, D_01B013E0, p);
    VEC3_ADD(D_01B013E0 + 48, D_01B013E0 + 48, D_01B01420);
    VEC3_ADD(D_01B01420, D_01B01420, D_01B01430);
    VEC3_ADD(D_01B01430, D_01B01430, D_01B01440);
    rcefSetChrBaseMatrix(tgt, (float *)D_01B013E0, 0);
    if (D_01B013D0 == 5) {
        rcefColorFade(255, 255, 255, 64, 0, 0, 0, 0, 16);
    }
    D_01B013D0++;
    if (D_01B013D0 >= 31) {
        rcefSetDamage(tgt, 0);
        rcefResetChrBaseMatrix(tgt);
        rcefTaskSetSeq(t, rcef_seq_task_finish);
    }
}

void thrust_kick_stagger_setup_delay18(W3Task *t)
{
    D_01B01430[1] = D_01B01440[1] = 0;
    rcefTaskSetSeq(t, thrust_kick_stagger_step_task);
    rcefTaskWait(t, 18);
}

void thrust_kick_stagger_step_task(W3Task *t)
{
    int tgt = D_00313E50;
    int hnd;
    float p[4];
    float z;

    hnd = rcefGetChrElemNo(tgt, 6);
    if (D_01B013D0 == 0) {
        MsDamageSetMotion(tgt, 5, 1);
    }
    z = 0;
    p[0] = z;
    p[1] = rcefGetChrDir(tgt);
    p[2] = z;
    rcefCalcChrElemRotMatrix(tgt, hnd, D_01B013E0, p);
    VEC3_ADD(D_01B013E0 + 48, D_01B013E0 + 48, D_01B01420);
    VEC3_ADD(D_01B01420, D_01B01420, D_01B01430);
    VEC3_ADD(D_01B01430, D_01B01430, D_01B01440);
    rcefSetChrBaseMatrix(tgt, (float *)D_01B013E0, 0);
    D_01B013D0++;
    if (D_01B013D0 >= 21) {
        rcefSetDamage(tgt, 0);
        rcefResetChrBaseMatrix(tgt);
        t->flags |= 4;
    }
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01470, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B005B8, (struct HeapMgr *)D_01B005C0);
    rcefMainCreateTask(&D_00313CB0, thrust_kick_seq_init_stream1_wait_cue);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((void *)&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env(void)
{
    rcefMainSetEnv(&D_00313CB0);
    return 0;
}

int rcef_ovl_set_env2(void)
{
    rcefMainSetEnv2(&D_00313CB0);
    return 0;
}

int rcef_ovl_run_after(void)
{
    rcefMainProcRunAfter(&D_00313CB0);
    return 0;
}

int func_01B013A0(void) { return 0; }
int func_01B013A8(void) { return 0; }
int func_01B013B0(void) { return 0; }
int func_01B013B8(void) { return 0; }
