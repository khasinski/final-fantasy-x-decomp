/* Effect 09239 (Full-Auto, Gastric Juice Blast): The whole scene, a chain of steps run by the rcef task system. The
 * caster fires two volleys of seven shots, each shot from another joint. Every target gets one shot of the volley, in
 * random order; the other shots go to random points near a target and do no damage. Both volleys apply damage, the
 * first with flag 8 of MsSetDamage. */
/* EE Battle-Effect Overlay: group 0x11, file 09239
 * Load base: 0x01B00000, .text: 0x01B004D0..0x01B01050 (24 functions)
 *
 * Seven bolts picked in random order from the caster's lightning table, each
 * fired at a target (or a jittered random target) and finished with a flash.
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern int g_shot_muzzle_bones[];
extern int g_shot_delay_frames[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_shot_index;
extern int g_salvo_index;
extern float g_shot_impact_positions[7][4];
extern int g_shot_impact_kinds[7];
extern int g_shot_target_ids[7];
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

void *memset(void *dst, int val, int size);
int rand(void);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcRandomDirXZ(float *out);

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

void rcef_seq_ready0_wait_motion(W3Task *t);
void full_auto_seq_start_salvo_wave(W3Task *t);
void full_auto_seq_shot_delay(W3Task *t);
void full_auto_seq_fire_shot(W3Task *t);
void full_auto_seq_next_shot_or_wave(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void full_auto_muzzle_par_task(W3Task *t);
void full_auto_bolt_par_task(W3Task *t);
void full_auto_spawn_impact_and_finish(W3Task *t);
void full_auto_impact_par_task(W3Task *t);
void full_auto_impact_apply_damage(W3Task *t);
void full_auto_se0_delay_32f(W3Task *t);
void rcef_seq_play_se0_finish(W3Task *t);

void full_auto_seq_init_targets_wait_cue(W3Task *t)
{
    float d[4];
    int i;
    int idx;
    float k;

    g_shot_index = 0;
    g_salvo_index = 0;
    memset(g_shot_impact_kinds, 0, 28);
    memset(g_shot_target_ids, 0, sizeof(g_shot_target_ids));
    for (i = 0; i < 7; i++) {
        do {
            idx = rand() % 7;
        } while (g_shot_impact_kinds[idx] != 0);
        if (i < g_RcefMainCtx.target_count) {
            rcefGetChrPosOpt(g_RcefMainCtx.targets[i], 6, g_shot_impact_positions[idx]);
            g_shot_impact_kinds[idx] = 1;
            g_shot_target_ids[idx] = g_RcefMainCtx.targets[i];
        } else {
            rcefGetChrPosOpt(g_RcefMainCtx.targets[rand() % g_RcefMainCtx.target_count], 0, g_shot_impact_positions[idx]);
            rcRandomDirXZ(d);
            k = RCEF_RANDOM() * 10.0f + 10.0f;
            VEC3_SCALE(d, d, k);
            VEC3_ADD(g_shot_impact_positions[idx], g_shot_impact_positions[idx], d);
            g_shot_impact_kinds[idx] = 2;
            g_shot_target_ids[idx] = -1;
        }
    }
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, full_auto_seq_start_salvo_wave);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void full_auto_seq_start_salvo_wave(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, full_auto_se0_delay_32f);
    rcefSetMotion(g_RcefMainCtx.caster, 114);
    rcefTaskSetSeqCont(t, full_auto_seq_shot_delay);
}

void full_auto_seq_shot_delay(W3Task *t)
{
    rcefTaskSetSeq(t, full_auto_seq_fire_shot);
    rcefTaskWait(t, g_shot_delay_frames[g_shot_index]);
}

void full_auto_seq_fire_shot(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, full_auto_muzzle_par_task);
    rcefMainCreateTask(&g_RcefMainCtx, full_auto_bolt_par_task);
    rcefTaskSetSeq(t, full_auto_seq_next_shot_or_wave);
}

void full_auto_seq_next_shot_or_wave(W3Task *t)
{
    int caster = g_RcefMainCaster;

    if (++g_shot_index < 7) {
        rcefTaskSetSeqCont(t, full_auto_seq_shot_delay);
    } else {
        if (++g_salvo_index < 2) {
            g_shot_index = 0;
            rcefTaskSetSeq(t, full_auto_seq_start_salvo_wave);
            rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
            t->frame[t->sp].count = caster;
        } else {
            rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
            rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
            t->frame[t->sp].count = caster;
        }
    }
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

void full_auto_muzzle_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, g_shot_muzzle_bones[g_shot_index]);
    o->pos[0] = -1.9f;
    o->pos[1] = 0;
    o->pos[2] = 0;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = 90.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.1f;
    o->scale[1] = 0.1f;
    o->scale[2] = 0.1f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void full_auto_bolt_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float q[4];
    float r[4];
    float n[4];
    float m[4];
    float k;

    t->frame[t->sp].count = g_shot_index;
    t->frame[t->sp].arg1 = g_salvo_index;
    o->flagsBC |= 0x2000;
    rcefGetChrPos(g_RcefMainCtx.caster, g_shot_muzzle_bones[g_shot_index], p);
    VEC3_COPY(q, g_shot_impact_positions[g_shot_index]);
    VEC3_SUB(n, q, p);
    rcVec3fNormalize((Vec4 *)n);
    k = 14.0f;
    VEC3_SCALE(m, n, k);
    VEC3_SUB(p, p, m);
    k = 18.0f;
    VEC3_SCALE(m, n, k);
    VEC3_SUB(q, q, m);
    VEC3_SUB(r, q, p);
    k = 0.1f;
    VEC3_SCALE(r, r, k);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = r[0];
    o->vel[1] = r[1];
    o->vel[2] = r[2];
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
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 3);
    rcefTaskSetSeq(t, full_auto_spawn_impact_and_finish);
    rcefTaskWait(t, 10);
}

void full_auto_spawn_impact_and_finish(W3Task *t)
{
    W3Task *r = RcefStartTask(&g_RcefMainCtx, full_auto_impact_par_task);

    r->frame[r->sp].count = t->frame[t->sp].count;
    r->frame[r->sp].arg1 = t->frame[t->sp].arg1;
    t->flags |= 4;
}

void full_auto_impact_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int idx = t->frame[t->sp].count;
    float *v = g_shot_impact_positions[idx];
    int st = g_shot_impact_kinds[idx];

    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    o->pos[3] = 0;
    o->scale[0] = 0.2f;
    o->scale[3] = 0;
    o->scale[1] = 0.2f;
    o->scale[2] = 0.2f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, st);
    if (st == 1) {
        rcefTaskSetSeq(t, full_auto_impact_apply_damage);
        rcefTaskWait(t, 2);
    } else {
        rcefTaskSetSeq(t, rcef_seq_task_finish);
        rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
    }
}

void full_auto_impact_apply_damage(W3Task *t)
{
    int b = t->frame[t->sp].count;
    int a = t->frame[t->sp].arg1;

    rcefPlaySe(1);
    if (a == 0) {
        rcefSetDamage(g_shot_target_ids[b], 8);
    } else {
        rcefSetDamage(g_shot_target_ids[b], 0);
    }
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void full_auto_se0_delay_32f(W3Task *t)
{
    rcefTaskSetSeq(t, rcef_seq_play_se0_finish);
    rcefTaskWait(t, 32);
}

void rcef_seq_play_se0_finish(W3Task *t)
{
    rcefPlaySe(0);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D00000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, full_auto_seq_init_targets_wait_cue);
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
