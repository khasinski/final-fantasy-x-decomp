/* EE Battle-Effect Overlay: group 0x11, file 09578
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B01200 (27 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;
extern s32 g_RcefMainTargetCount;

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

#define VEC3_SCALE_L(d, a, ki) \
    OVL_VEC3_SCALE_L(d, a, ki)

float rcVec3fLength(Vec4 *v);
void rcefGetChrElemPos(int chr, int a1, float out1[4], float out2[4]);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefSetChrDirTarget(int chr, int a1, int a2);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);

void fire_breath_enemy_seq_ready_branch(W3Task *t);
void fire_breath_seq_inhale_motion_wait(W3Task *t);
void fire_breath_seq_exhale_motion(W3Task *t);
void fire_breath_seq_launch_flame(W3Task *t);
void fire_breath_seq_next_target_15f(W3Task *t);
void fire_breath_seq_single_inhale_wait(W3Task *t);
void fire_breath_seq_single_launch_end(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void fire_breath_bone48_flare_par_task(W3Task *t);
void fire_breath_bone48_stream_par_task(W3Task *t);
void fire_breath_stream_trail_tick(W3Task *t);
void fire_breath_smoke_puff_anime_task(W3Task *t);
void fire_breath_fade_out_12f(W3Task *t);
void fire_breath_ember_puff_anime_task(W3Task *t);
void fire_breath_fade_out_6f(W3Task *t);
void fire_breath_target_impact_par_task(W3Task *t);

void fire_breath_enemy_seq_init_wait_cue(W3Task *t)
{
    g_target_index = 0;
    rcefTaskSetSeq(t, fire_breath_enemy_seq_ready_branch);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void fire_breath_enemy_seq_ready_branch(W3Task *t)
{
    rcefEffectReady(0);
    if (g_RcefMainTargetCount >= 2) {
        rcefTaskSetSeq(t, fire_breath_seq_inhale_motion_wait);
        rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
    } else {
        rcefTaskSetSeq(t, fire_breath_seq_single_inhale_wait);
        rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
    }
}

void fire_breath_seq_inhale_motion_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xC0);
    rcefTaskSetSeq(t, fire_breath_seq_exhale_motion);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void fire_breath_seq_exhale_motion(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 0xC1);
    rcefTaskSetSeqCont(t, fire_breath_seq_launch_flame);
}

void fire_breath_seq_launch_flame(W3Task *t)
{
    W3Task *r;

    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_bone48_flare_par_task);
    r = RcefStartTask(&g_RcefMainCtx, fire_breath_bone48_stream_par_task);
    r->frame[r->sp].count = g_target_index;
    rcefTaskSetSeqCont(t, fire_breath_seq_next_target_15f);
}

void fire_breath_seq_next_target_15f(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    if (++g_target_index < g_RcefMainCtx.target_count) {
        rcefTaskSetSeq(t, fire_breath_seq_launch_flame);
        rcefTaskWait(t, 15);
    } else {
        rcefSetMotion(caster, 0xC2);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
    }
}

void fire_breath_seq_single_inhale_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xC0);
    rcefTaskSetSeq(t, fire_breath_seq_single_launch_end);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void fire_breath_seq_single_launch_end(W3Task *t)
{
    W3Task *r;
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_bone48_flare_par_task);
    r = RcefStartTask(&g_RcefMainCtx, fire_breath_bone48_stream_par_task);
    r->frame[r->sp].count = g_target_index;
    rcefSetMotion(caster, 0xC2);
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

void fire_breath_bone48_flare_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 0x48);
    rcefObjSetMode(o, 0x10);
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void fire_breath_bone48_stream_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float a[4];
    float b[4];
    float c[4];
    float d[4];
    int n;
    float k;
    register int cn __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int tgt;
    float z = 0;

    d[2] = z;
    d[1] = z;
    d[0] = z;
    cn = t->frame[t->sp].count;
    tgt = g_RcefMainCtx.targets[cn];
    rcefGetChrElemPos(g_RcefMainCtx.caster, 0x48, d, a);
    rcefGetChrPosOpt(tgt, 6, b);
    VEC3_SUB(c, b, a);
    n = (int)(rcVec3fLength((Vec4 *)c) / 6.0f);
    k = 1.0f / (float)n;
    VEC3_SCALE(c, c, k);
    o->pos[0] = a[0];
    o->pos[1] = a[1];
    o->pos[2] = a[2];
    o->pos[3] = z;
    o->vel[0] = c[0];
    o->vel[1] = c[1];
    o->vel[2] = c[2];
    o->vel[3] = 0;
    o->scale[0] = 0.17f;
    o->scale[1] = 0.17f;
    o->scale[2] = 0.17f;
    o->scale[3] = 0;
    t->frame[t->sp].arg1 = n;
    rcefPlaySe(0);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, fire_breath_stream_trail_tick);
}

#define SHARED_FN fire_breath_stream_trail_tick
#define SHARED_S1 fire_breath_smoke_puff_anime_task
#define SHARED_S2 fire_breath_ember_puff_anime_task
#define SHARED_S3 fire_breath_target_impact_par_task
#include "shared/func_01B00A70_09459.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN fire_breath_smoke_puff_anime_task
#define SHARED_S1 fire_breath_fade_out_12f
#include "shared/func_01B00B90_09459.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void fire_breath_fade_out_12f(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.08f;
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 12);
}

#define SHARED_FN fire_breath_ember_puff_anime_task
#define SHARED_S1 fire_breath_fade_out_6f
#include "shared/func_01B00D98_09459.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void fire_breath_fade_out_6f(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    o->rgba_vel[0] = 0;
    o->rgba_vel[1] = 0;
    o->rgba_vel[2] = 0;
    o->rgba_vel[3] = -0.16f;
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskWait(t, 6);
}

void fire_breath_target_impact_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt = g_RcefMainCtx.targets[t->frame[t->sp].count];

    rcefSetDamage(tgt, 0);
    rcefObjAttachChrOpt(o, tgt, 6);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[2] = -4.0f;
    o->scale[0] = 0.3f;
    o->scale[1] = 0.3f;
    o->scale[2] = 0.3f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_enemy_seq_init_wait_cue);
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
