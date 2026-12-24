/* Effect 09235 (Flame Ball, Salvo): The whole scene, a chain of steps run by the rcef task system. For each target in
 * turn the caster turns to it and fires a particle that flies in a straight line and leaves a trail of fading puffs.
 * On arrival the hit particle starts on the target and the damage is applied. */
/* EE Battle-Effect Overlay: group 0x11, file 09235
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B01150 (26 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

float rcVec3fLength(Vec4 *v);
#define VEC3_SCALE_L(d, a, ki) \
    OVL_VEC3_SCALE_L(d, a, ki)

struct Chr;
void rcefBindEffDrawOff(struct Chr *arg0);
void rcefSetChrDirTarget2(int a0, int a1, int a2, int a3);
void rcefSetChrDirTarget(int chr, int a1, int a2);
struct Chr;
void rcefBindEffDrawOn(struct Chr *arg0);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);

void rcef_seq_ready0_wait_motion(W3Task *t);
void flame_ball_seq_face_target(W3Task *t);
void flame_ball_seq_windup_delay22(W3Task *t);
void flame_ball_seq_fire_and_wait_motion(W3Task *t);
void flame_ball_seq_next_target_or_end(W3Task *t);
void flame_ball_seq_restore_bindeff_reset(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void flame_ball_bone15_flare_par_task(W3Task *t);
void flame_ball_stream_par_task(W3Task *t);
void fire_breath_stream_trail_tick(W3Task *t);
void fire_breath_smoke_puff_anime_task(W3Task *t);
void fire_breath_fade_out_12f(W3Task *t);
void fire_breath_ember_puff_anime_task(W3Task *t);
void fire_breath_fade_out_6f(W3Task *t);
void fire_breath_target_impact_par_task(W3Task *t);

void flame_ball_seq_init_wait_cue(W3Task *t)
{
    g_target_index = 0;
    /* The original passes the character number where the callee expects a Chr pointer. */
    rcefBindEffDrawOff((struct Chr *)(sptr)g_RcefMainCaster);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, flame_ball_seq_face_target);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void flame_ball_seq_face_target(W3Task *t)
{
    rcefSetChrDirTarget2(g_RcefMainCtx.caster, g_RcefMainCtx.targets[g_target_index], 1, 2);
    rcefTaskSetSeq(t, flame_ball_seq_windup_delay22);
    rcefTaskWait(t, 3);
}

void flame_ball_seq_windup_delay22(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 186);
    rcefTaskSetSeq(t, flame_ball_seq_fire_and_wait_motion);
    rcefTaskWait(t, 22);
}

void flame_ball_seq_pre_flare_delay1(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, flame_ball_bone15_flare_par_task);
    rcefTaskSetSeq(t, flame_ball_seq_fire_and_wait_motion);
    rcefTaskWait(t, 1);
}

void flame_ball_seq_fire_and_wait_motion(W3Task *t)
{
    W3Task *r;

    rcefMainCreateTask(&g_RcefMainCtx, flame_ball_bone15_flare_par_task);
    r = RcefStartTask(&g_RcefMainCtx, flame_ball_stream_par_task);
    r->frame[r->sp].count = g_target_index;
    rcefTaskSetSeq(t, flame_ball_seq_next_target_or_end);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = g_RcefMainCtx.caster;
}

void flame_ball_seq_next_target_or_end(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    if (++g_target_index < g_RcefMainCtx.target_count) {
        rcefSetMotion(caster, 187);
        rcefTaskSetSeqCont(t, flame_ball_seq_face_target);
    } else {
        rcefSetMotion(caster, 188);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(t, flame_ball_seq_restore_bindeff_reset);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
    }
}

void flame_ball_seq_restore_bindeff_reset(W3Task *t)
{
    rcefBindEffDrawOn((struct Chr *)(sptr)g_RcefMainCaster);
    rcefResetCasterMotion();
    rcefTaskSetSeq(t, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *t)
{
    t->flags |= 4;
}

void flame_ball_bone15_flare_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 15);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = 1.0f;
    o->pos[2] = -2.5f;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void flame_ball_stream_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float q[4];
    float n[4];
    float k;
    int steps;
    int chr;

    chr = g_RcefMainCtx.targets[t->frame[t->sp].count];
    rcefGetChrPos(g_RcefMainCtx.caster, 15, p);
    rcefGetChrPosOpt(chr, 6, q);
    VEC3_SUB(n, q, p);
    steps = (int)(rcVec3fLength((Vec4 *)n) / 6.0f);
    k = 1.0f / (float)steps;
    VEC3_SCALE(n, n, k);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = n[0];
    o->vel[1] = n[1];
    o->vel[2] = n[2];
    o->vel[3] = 0;
    o->scale[0] = 0.17f;
    o->scale[1] = 0.17f;
    o->scale[2] = 0.17f;
    o->scale[3] = 0;
    t->frame[t->sp].arg1 = steps;
    rcefPlaySe(0);
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, fire_breath_stream_trail_tick);
}

void fire_breath_stream_trail_tick(W3Task *t)
{
    W3Task *r;

    t->frame[t->sp].arg1--;
    if (t->frame[t->sp].arg1 > 0) {
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_smoke_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_ember_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_ember_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
    } else {
        int c;

        r = RcefStartTask(&g_RcefMainCtx, fire_breath_target_impact_par_task);
        c = t->frame[t->sp].count;
        r->frame[r->sp].count = c;
        t->flags |= 4;
    }
}

void fire_breath_smoke_puff_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *par = (RcefObj *)t->frame[t->sp].count;
    float p[4];
    float q[4];
    float a;
    float b;
    float c;
    float k;
    int ki;

    a = (float)rand() * 4.656612873077393e-10f * 360.0f;
    b = (float)rand() * 4.656612873077393e-10f * 0.15f + 0.15f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(p, par->pos);
    VEC3_COPY(q, par->vel);
    k = 0.06f;
    VEC3_SCALE_L(q, q, k);
    c = (float)rand() * 4.656612873077393e-10f * 0.1f + 0.1f;
    q[1] = q[1] - c;
    o->rot[2] = a;
    o->scale[0] = b;
    o->scale[1] = b;
    o->scale[2] = b;
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale_vel[0] = 0.008f;
    o->scale_vel[1] = 0.008f;
    o->scale_vel[2] = 0.008f;
    o->scale_vel[3] = 0;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, fire_breath_fade_out_12f);
    rcefTaskWait(t, 20);
}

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

void fire_breath_ember_puff_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *par = (RcefObj *)t->frame[t->sp].count;
    float p[4];
    float q[4];
    float a;
    float b;
    float k;
    int ki;

    a = (float)rand() * 4.656612873077393e-10f * 360.0f;
    b = (float)rand() * 4.656612873077393e-10f * 0.15f + 0.25f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(p, par->pos);
    VEC3_COPY(q, par->vel);
    k = 0.1f;
    VEC3_SCALE(q, q, k);
    o->rot[2] = a;
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    o->vel[0] = q[0];
    o->vel[1] = q[1];
    o->vel[2] = q[2];
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[0] = b;
    o->scale[1] = b;
    o->scale[2] = b;
    o->scale[3] = 0;
    o->rgba[0] = 1.42f;
    o->rgba[1] = 1.11f;
    o->rgba[2] = 0.8f;
    o->rgba[3] = 1.0f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 1);
    rcefTaskSetSeq(t, fire_breath_fade_out_6f);
    rcefTaskWait(t, 10);
}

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
    int chr = g_RcefMainCtx.targets[t->frame[t->sp].count];

    rcefSetDamage(chr, 0);
    rcefObjAttachChrOpt(o, chr, 6);
    rcefObjSetMode(o, 16);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[2] = -4.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.3f;
    o->scale[1] = 0.3f;
    o->scale[2] = 0.3f;
    o->scale[3] = 0;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, flame_ball_seq_init_wait_cue);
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
