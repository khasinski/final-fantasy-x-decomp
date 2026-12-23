/* EE Battle-Effect Overlay: group 0x11, file 09426
 * Load base: 0x01B00000, .text: 0x01B00760..0x01B01738 (32 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern int D_01B00720[];
extern u8 D_01B00728[];
extern RcefObj *D_01B01740;
extern RcefObj *D_01B01744;
extern int D_01B01748;
extern int D_01B0174C;
extern int D_01B01750;
extern float D_01B01760[3];
extern float D_01B01770[4];
extern float D_01B01780[4];
extern float D_01B01790[4];
extern u8 D_01B017A0[];
extern s32 g_RcefMainCaster;

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)
#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

void rcefGetChrElemPos(int chr, int a1, float out1[4], float out2[4]);
void rcefGetChrPosOpt(int chr, int a1, float out[4]);
void rcVec3fMul(float *out, float *a, float *b);
void rcefMainKickPar_k(RcefMainCtx *ctx, RcefObj *o, int idx, int sub) __asm__("rcefMainKickPar");
float rcVec3fLength(Vec4 *v);
void rcVec3fNormalize(Vec4 *v);

void rcefTaskWaitAnimeEndSeq(W3Task *t);
void megiddo_flame_ready_seq(W3Task *t);
void megiddo_flame_cast_motion_seq(W3Task *t);
void megiddo_flame_charge_motion_seq(W3Task *t);
void megiddo_flame_charge_start_seq(W3Task *t);
void megiddo_flame_orb_start_seq(W3Task *t);
void megiddo_flame_orb_delay_seq(W3Task *t);
void megiddo_flame_orb_spawn_seq(W3Task *t);
void megiddo_flame_recover_motion_seq(W3Task *t);
void megiddo_flame_finish_seq(W3Task *t);
void megiddo_flame_task_end_seq(W3Task *t);
void megiddo_flame_caster_spark_seq(W3Task *t);
void megiddo_flame_orb_charge_seq(W3Task *t);
void megiddo_flame_orb_launch_seq(W3Task *t);
void megiddo_flame_orb_impact_seq(W3Task *t);
void megiddo_flame_follow_orb_pos_seq(W3Task *t);
void megiddo_flame_ember_emitter_seq(W3Task *t);
void megiddo_flame_impact_hit_seq(W3Task *t);
void megiddo_flame_orb_flare_seq(W3Task *t);
void megiddo_flame_orb_ember_seq(W3Task *t);
void megiddo_flame_charge_aura_seq(W3Task *t);
void megiddo_flame_shadow_init_seq(W3Task *t);
void megiddo_flame_shadow_track_seq(W3Task *t);

void megiddo_flame_init_seq(W3Task *t)
{
    RcefObj **p = &D_01B01740;

    D_01B01744 = 0;
    *p = 0;
    rcefTaskSetSeq(t, megiddo_flame_ready_seq);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void megiddo_flame_ready_seq(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, megiddo_flame_charge_start_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void megiddo_flame_cast_motion_seq(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 184);
    rcefTaskSetSeq(t, megiddo_flame_charge_motion_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void megiddo_flame_charge_motion_seq(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 185);
    rcefTaskSetSeq(t, megiddo_flame_charge_start_seq);
}

void megiddo_flame_charge_start_seq(W3Task *t)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&D_00313CB0, megiddo_flame_charge_aura_seq);
    rcefTaskSetSeq(t, megiddo_flame_orb_start_seq);
    rcefTaskWait(t, 35);
}

void megiddo_flame_orb_start_seq(W3Task *t)
{
    rcefTaskSetSeq(t, megiddo_flame_orb_delay_seq);
}

void megiddo_flame_orb_delay_seq(W3Task *t)
{
    D_01B01748 = 0;
    D_01B0174C = D_01B01750;
    rcefTaskSetSeq(t, megiddo_flame_orb_spawn_seq);
    rcefTaskWait(t, 8);
}

void megiddo_flame_orb_spawn_seq(W3Task *t)
{
    RcefObj *r = rcefMainCreateTask(&D_00313CB0, megiddo_flame_orb_charge_seq);

    D_01B01740 = r;
    rcefTaskSetSeq(t, megiddo_flame_recover_motion_seq);
    rcefTaskWait(t, 20);
}

void megiddo_flame_recover_motion_seq(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 186);
    rcefTaskSetSeq(t, megiddo_flame_finish_seq);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void megiddo_flame_finish_seq(W3Task *t)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
}

void megiddo_flame_task_end_seq(W3Task *t)
{
    t->flags |= 4;
}

void megiddo_flame_caster_spark_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 41);
    rcefObjSetMode(o, 0x100);
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[1] = o->pos[0] = 2.5f;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.02f;
    rcefMainKickPar_k(&D_00313CB0, o, 0, 0);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void megiddo_flame_orb_charge_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt;
    int n;
    float fs;
    float *v = D_01B01780;
    int c;

    c = D_00313CB0.caster;
    D_01B01780[0] = 2.5f;
    v[1] = 2.5f;
    tgt = D_00313CB0.targets[0];
    v[2] = 0;
    v[3] = 0;
    rcefGetChrElemPos(c, 41, v, D_01B01760);
    fs = 0.03f;
    if (D_01B01748 == 0) {
        rcefMainKickPar_k(&D_00313CB0, o, 0, 2);
    }
    n = ++D_01B01748;
    if (n < 50) {
        if (n < 25) {
            fs = (float)n * fs / 25.0f;
        }
    } else {
        int ki;
        int len;
        RcefObj *r;

        rcefGetChrPosOpt(tgt, 2, D_01B01770);
        VEC3_SUB(D_01B01790, D_01B01770, D_01B01760);
        len = (int)(rcVec3fLength((Vec4 *)D_01B01790) * 0.125f);
        D_01B01750 = len;
        D_01B0174C = len;
        VEC3_SCALE(D_01B01790, D_01B01790, 1.0f / (float)len);
        r = rcefMainCreateTask(&D_00313CB0, megiddo_flame_shadow_init_seq);
        D_01B01744 = r;
        rcefTaskSetSeqCont(t, megiddo_flame_orb_launch_seq);
    }
    o->pos[0] = D_01B01760[0];
    o->pos[1] = D_01B01760[1];
    o->pos[2] = D_01B01760[2];
    o->scale[2] = o->scale[1] = o->scale[0] = fs;
    o->pos[3] = 0.0f;
    o->scale[3] = 0;
}

void megiddo_flame_orb_launch_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float a[4];
    float b[4];
    float c[4];
    float m;
    float c0;
    float c1;
    float c2;

    VEC3_COPY(a, D_01B01790);
    rcVec3fNormalize((Vec4 *)a);
    b[1] = -1.0f;
    b[0] = 0;
    b[2] = 0;
    b[3] = 0;
    rcVec3fMul(c, a, b);
    VEC3_SCALE(c, c, 0.2f);
    c0 = c[0];
    c1 = c[1];
    c2 = c[2];
    m = (float)(D_01B01750 / 2 + 1);
    D_01B01790[0] += -c0 * m;
    D_01B01790[1] += -c1 * m;
    D_01B01790[2] += -c2 * m;
    o->pos[0] = D_01B01760[0];
    o->pos[1] = D_01B01760[1];
    o->pos[2] = D_01B01760[2];
    o->pos[3] = 0.0f;
    o->vel[0] = D_01B01790[0];
    o->vel[1] = D_01B01790[1];
    o->vel[2] = D_01B01790[2];
    o->vel[3] = 0;
    o->acc[3] = 0.0f;
    o->scale[3] = 0;
    o->acc[0] = c0;
    o->acc[1] = c1;
    o->acc[2] = c2;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.03f;
    rcefMainCreateTask(&D_00313CB0, megiddo_flame_ember_emitter_seq);
    D_01B01744->pos[0] = D_01B01760[0];
    D_01B01744->pos[1] = -0.1f;
    D_01B01744->pos[2] = D_01B01760[2];
    D_01B01744->pos[3] = 0.0f;
    rcefTaskSetSeq(t, megiddo_flame_orb_impact_seq);
    rcefTaskWait(t, D_01B01750);
}

void megiddo_flame_orb_impact_seq(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, megiddo_flame_impact_hit_seq);
    t->flags |= 4;
}

void megiddo_flame_follow_orb_pos_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    int c = t->frame[t->sp].count;

    c++;

    if (c >= D_01B01750) {
        t->flags |= 4;
    } else {
        VEC3_COPY(p, o->pos);
        D_01B01744->pos[0] = p[0];
        t->frame[t->sp].count = c;
        D_01B01744->pos[1] = p[1];
        D_01B01744->pos[2] = p[2];
        D_01B01744->pos[3] = 0.0f;
    }
}

void megiddo_flame_ember_emitter_seq(W3Task *t)
{
    if (--D_01B0174C >= 0) {
        int i;

        for (i = 0; i < 6; i++) {
            rcefMainCreateTask(&D_00313CB0, megiddo_flame_orb_ember_seq);
        }
    } else {
        rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    }
}

void megiddo_flame_impact_hit_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt = D_00313CB0.targets[0];

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, D_00313CB0.targets[0], 6);
    rcefObjSetMode(o, 0x40);
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.075f;
    rcefMainKickPar_k(&D_00313CB0, o, 0, 1);
    rcefSetDamage(tgt, 0);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void megiddo_flame_orb_flare_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float fs;
    float q[4];
    float sc;

    fs = (float)func_002EFD78() * 4.656613e-10f * 360.0f;
    sc = (float)func_002EFD78() * 4.656613e-10f * 0.1f + 0.1f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(q, D_01B01740->pos);
    o->rot[2] = fs;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->pos[0] = q[0];
    o->pos[1] = q[1];
    o->pos[2] = q[2];
    o->scale[2] = o->scale[1] = o->scale[0] = sc;
    o->rgba_vel[3] = -0.09f;
    rcefObjAnimeStart(&D_00313CB0, o, 0);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

void megiddo_flame_orb_ember_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float fs;
    float p[4];
    float q[4];
    float k = 4.656613e-10f;
    float c12;
    float c06;

    fs = (float)func_002EFD78() * k * 0.005f + 0.005f;
    c12 = 1.2f;
    c06 = 0.6f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(p, D_01B01740->pos);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    VEC3_COPY(q, D_01B01740->vel);
    {

        OVL_VEC3_SCALE_INPLACE_NR(q, -0.2f);
    }
    q[0] += (float)func_002EFD78() * k * c12 - c06;
    q[1] += (float)func_002EFD78() * k * c12 - c06;
    q[2] += (float)func_002EFD78() * k * c12 - c06;
    o->scale[2] = o->scale[1] = o->scale[0] = fs;
    o->vel[3] = 0;
    o->scale[3] = 0;
    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->rgba[0] = 1.0f;
    o->rgba[1] = 0.2f;
    o->rgba[2] = 0.2f;
    o->rgba[3] = 1.0f;
    o->rgba_vel[3] = -0.09f;
    rcefObjAnimeStart(&D_00313CB0, o, 1);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

void megiddo_flame_charge_aura_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 41);
    rcefObjSetMode(o, 0x100);
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[1] = o->pos[0] = 2.5f;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.04f;
    rcefMainKickPar_k(&D_00313CB0, o, 0, 3);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void megiddo_flame_shadow_init_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->scale[3] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 3.0f;
    o->rot[0] = 90.0f;
    o->rgba[1] = o->rgba[0] = 1.0f;
    o->rgba[2] = 1.0f;
    o->rgba[3] = 0.4f;
    rcefObjSetupDraw(&D_00313CB0, o, 2);
    ((u8 *)o)[0x3D8] = 0x48;
    rcefTaskSetSeq(t, megiddo_flame_shadow_track_seq);
}

void megiddo_flame_shadow_track_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    int c = t->frame[t->sp].count;

    c++;

    if (c >= D_01B01750) {
        t->flags |= 4;
    } else {
        VEC3_COPY(p, D_01B01740->pos);
        t->frame[t->sp].count = c;
        o->pos[0] = p[0];
        o->pos[1] = -0.1f;
        o->pos[2] = p[2];
        o->pos[3] = 0.0f;
    }
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B017A0, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00720, (struct HeapMgr *)D_01B00728);
    rcefMainCreateTask(&D_00313CB0, megiddo_flame_init_seq);
    return 0;
}

int rcef_ovl_fini(void)
{
    rcefMainFini((W3ObjBig *)&D_00313CB0);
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

int func_01B01718(void) { return 0; }
int func_01B01720(void) { return 0; }
int func_01B01728(void) { return 0; }
int func_01B01730(void) { return 0; }
