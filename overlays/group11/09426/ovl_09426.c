/* EE Battle-Effect Overlay: group 0x11, file 09426
 * Load base: 0x01B00000, .text: 0x01B00760..0x01B01738 (32 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[];
extern RcefObj *g_orb_obj;
extern RcefObj *g_shadow_obj;
extern int g_orb_charge_frame;
extern int g_ember_frames_left;
extern int g_orb_flight_frames;
extern float g_orb_start_pos[3];
extern float g_target_pos[4];
extern float g_orb_bone_offset[4];
extern float g_orb_velocity[4];
extern u8 g_effect_oef2_packet[];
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
    RcefObj **p = &g_orb_obj;

    g_shadow_obj = 0;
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
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_charge_aura_seq);
    rcefTaskSetSeq(t, megiddo_flame_orb_start_seq);
    rcefTaskWait(t, 35);
}

void megiddo_flame_orb_start_seq(W3Task *t)
{
    rcefTaskSetSeq(t, megiddo_flame_orb_delay_seq);
}

void megiddo_flame_orb_delay_seq(W3Task *t)
{
    g_orb_charge_frame = 0;
    g_ember_frames_left = g_orb_flight_frames;
    rcefTaskSetSeq(t, megiddo_flame_orb_spawn_seq);
    rcefTaskWait(t, 8);
}

void megiddo_flame_orb_spawn_seq(W3Task *t)
{
    RcefObj *r = rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_orb_charge_seq);

    g_orb_obj = r;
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

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 41);
    rcefObjSetMode(o, 0x100);
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[1] = o->pos[0] = 2.5f;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.02f;
    rcefMainKickPar_k(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void megiddo_flame_orb_charge_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt;
    int n;
    float fs;
    float *v = g_orb_bone_offset;
    int c;

    c = g_RcefMainCtx.caster;
    g_orb_bone_offset[0] = 2.5f;
    v[1] = 2.5f;
    tgt = g_RcefMainCtx.targets[0];
    v[2] = 0;
    v[3] = 0;
    rcefGetChrElemPos(c, 41, v, g_orb_start_pos);
    fs = 0.03f;
    if (g_orb_charge_frame == 0) {
        rcefMainKickPar_k(&g_RcefMainCtx, o, 0, 2);
    }
    n = ++g_orb_charge_frame;
    if (n < 50) {
        if (n < 25) {
            fs = (float)n * fs / 25.0f;
        }
    } else {
        int ki;
        int len;
        RcefObj *r;

        rcefGetChrPosOpt(tgt, 2, g_target_pos);
        VEC3_SUB(g_orb_velocity, g_target_pos, g_orb_start_pos);
        len = (int)(rcVec3fLength((Vec4 *)g_orb_velocity) * 0.125f);
        g_orb_flight_frames = len;
        g_ember_frames_left = len;
        VEC3_SCALE(g_orb_velocity, g_orb_velocity, 1.0f / (float)len);
        r = rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_shadow_init_seq);
        g_shadow_obj = r;
        rcefTaskSetSeqCont(t, megiddo_flame_orb_launch_seq);
    }
    o->pos[0] = g_orb_start_pos[0];
    o->pos[1] = g_orb_start_pos[1];
    o->pos[2] = g_orb_start_pos[2];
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

    VEC3_COPY(a, g_orb_velocity);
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
    m = (float)(g_orb_flight_frames / 2 + 1);
    g_orb_velocity[0] += -c0 * m;
    g_orb_velocity[1] += -c1 * m;
    g_orb_velocity[2] += -c2 * m;
    o->pos[0] = g_orb_start_pos[0];
    o->pos[1] = g_orb_start_pos[1];
    o->pos[2] = g_orb_start_pos[2];
    o->pos[3] = 0.0f;
    o->vel[0] = g_orb_velocity[0];
    o->vel[1] = g_orb_velocity[1];
    o->vel[2] = g_orb_velocity[2];
    o->vel[3] = 0;
    o->acc[3] = 0.0f;
    o->scale[3] = 0;
    o->acc[0] = c0;
    o->acc[1] = c1;
    o->acc[2] = c2;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.03f;
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_ember_emitter_seq);
    g_shadow_obj->pos[0] = g_orb_start_pos[0];
    g_shadow_obj->pos[1] = -0.1f;
    g_shadow_obj->pos[2] = g_orb_start_pos[2];
    g_shadow_obj->pos[3] = 0.0f;
    rcefTaskSetSeq(t, megiddo_flame_orb_impact_seq);
    rcefTaskWait(t, g_orb_flight_frames);
}

void megiddo_flame_orb_impact_seq(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_impact_hit_seq);
    t->flags |= 4;
}

void megiddo_flame_follow_orb_pos_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    int c = t->frame[t->sp].count;

    c++;

    if (c >= g_orb_flight_frames) {
        t->flags |= 4;
    } else {
        VEC3_COPY(p, o->pos);
        g_shadow_obj->pos[0] = p[0];
        t->frame[t->sp].count = c;
        g_shadow_obj->pos[1] = p[1];
        g_shadow_obj->pos[2] = p[2];
        g_shadow_obj->pos[3] = 0.0f;
    }
}

void megiddo_flame_ember_emitter_seq(W3Task *t)
{
    if (--g_ember_frames_left >= 0) {
        int i;

        for (i = 0; i < 6; i++) {
            rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_orb_ember_seq);
        }
    } else {
        rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    }
}

void megiddo_flame_impact_hit_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt = g_RcefMainCtx.targets[0];

    rcefPlaySe(1);
    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 6);
    rcefObjSetMode(o, 0x40);
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.075f;
    rcefMainKickPar_k(&g_RcefMainCtx, o, 0, 1);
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

    fs = (float)rand() * 4.656613e-10f * 360.0f;
    sc = (float)rand() * 4.656613e-10f * 0.1f + 0.1f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(q, g_orb_obj->pos);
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
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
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

    fs = (float)rand() * k * 0.005f + 0.005f;
    c12 = 1.2f;
    c06 = 0.6f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(p, g_orb_obj->pos);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    VEC3_COPY(q, g_orb_obj->vel);
    {

        OVL_VEC3_SCALE_INPLACE_NR(q, -0.2f);
    }
    q[0] += (float)rand() * k * c12 - c06;
    q[1] += (float)rand() * k * c12 - c06;
    q[2] += (float)rand() * k * c12 - c06;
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
    rcefObjAnimeStart(&g_RcefMainCtx, o, 1);
    rcefTaskSetSeq(t, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

void megiddo_flame_charge_aura_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 41);
    rcefObjSetMode(o, 0x100);
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[1] = o->pos[0] = 2.5f;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.04f;
    rcefMainKickPar_k(&g_RcefMainCtx, o, 0, 3);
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
    rcefObjSetupDraw(&g_RcefMainCtx, o, 2);
    ((u8 *)o)[0x3D8] = 0x48;
    rcefTaskSetSeq(t, megiddo_flame_shadow_track_seq);
}

void megiddo_flame_shadow_track_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    int c = t->frame[t->sp].count;

    c++;

    if (c >= g_orb_flight_frames) {
        t->flags |= 4;
    } else {
        VEC3_COPY(p, g_orb_obj->pos);
        t->frame[t->sp].count = c;
        o->pos[0] = p[0];
        o->pos[1] = -0.1f;
        o->pos[2] = p[2];
        o->pos[3] = 0.0f;
    }
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_init_seq);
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
