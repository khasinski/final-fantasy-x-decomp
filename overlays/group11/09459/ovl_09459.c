/* EE Battle-Effect Overlay: group 0x11, file 09459
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B011A8 (26 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

void rcefSetVibrate(int, int);

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

#define VEC3_SCALE_L(d, a, ki) \
    OVL_VEC3_SCALE_L(d, a, ki)

float rcVec3fLength(Vec4 *v);
int MsGetBattleScene(void);
void rcefGetChrPosOpt(int chr, int idx, float *out);
void rcefReverseList(void);
void rcefSetChrDirTarget2(int chr, int target, int rampFrames, int holdFrames);
void rcefSetChrDirTarget(int chr, int rampFrames, int holdFrames);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int table, int index);
extern s32 g_RcefMainCaster;

void rcef_seq_ready0_wait_motion(W3Task *t);
void fire_breath_seq_inhale_motion_wait(W3Task *t);
void fire_breath_seq_exhale_motion(W3Task *t);
void fire_breath_seq_launch_flame(W3Task *t);
void fire_breath_seq_next_target_spread(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void fire_breath_mouth_flare_par_task(W3Task *t);
void fire_breath_stream_par_task(W3Task *t);
void fire_breath_stream_trail_tick(W3Task *t);
void fire_breath_smoke_puff_anime_task(W3Task *t);
void fire_breath_fade_out_12f(W3Task *t);
void fire_breath_ember_puff_anime_task(W3Task *t);
void fire_breath_fade_out_6f(W3Task *t);
void fire_breath_target_impact_par_se1(W3Task *t);

void fire_breath_seq_init_wait_cue(W3Task *t)
{
    g_target_index = 0;
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
    rcefReverseList();
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, fire_breath_seq_inhale_motion_wait);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void fire_breath_seq_face_target(W3Task *t)
{
    rcefSetChrDirTarget2(g_RcefMainCtx.caster, g_RcefMainCtx.targets[g_target_index], 1, 2);
    rcefTaskSetSeq(t, fire_breath_seq_inhale_motion_wait);
    rcefTaskWait(t, 3);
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

    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_mouth_flare_par_task);
    r = RcefStartTask(&g_RcefMainCtx, fire_breath_stream_par_task);
    r->frame[r->sp].count = g_target_index;
    rcefTaskSetSeqCont(t, fire_breath_seq_next_target_spread);
}

void fire_breath_seq_next_target_spread(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;

    g_target_index++;
    if (g_target_index < g_RcefMainCtx.target_count) {
        int delay = 40 / (g_RcefMainCtx.target_count - 1);
        rcefTaskSetSeq(t, fire_breath_seq_launch_flame);
        rcefTaskWait(t, delay);
    } else {
        rcefSetMotion(caster, 0xC2);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(t, rcef_seq_reset_caster_motion);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = caster;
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

void fire_breath_mouth_flare_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 0xB);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0;
    o->pos[3] = 0;
    o->pos[1] = -1.0f;
    o->pos[2] = -2.5f;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.55f;
    o->scale[1] = 0.55f;
    o->scale[2] = 0.55f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void fire_breath_stream_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float a[4];
    float b[4];
    float c[4];
    int n;
    float k;
    int cn;
    int tgt;
    float len;

    cn = t->frame[t->sp].count;
    tgt = g_RcefMainCtx.targets[cn];
    rcefGetChrPos(g_RcefMainCtx.caster, 0xB, a);
    if (MsGetBattleScene() == 0x2380000) {
        rcefGetChrPosOpt(tgt, 0, b);
        VEC3_SUB(c, b, a);
        len = rcVec3fLength((Vec4 *)c) * 0.4f;
    } else {
        rcefGetChrPosOpt(tgt, 6, b);
        VEC3_SUB(c, b, a);
        len = rcVec3fLength((Vec4 *)c);
    }
    n = (int)(len / 6.0f);
    k = 1.0f / (float)n;
    VEC3_SCALE(c, c, k);
    o->pos[0] = a[0];
    o->pos[1] = a[1];
    o->pos[2] = a[2];
    o->pos[3] = 0;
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
    rcefSetVibrate(0, 0);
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
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_target_impact_par_se1);
        r->frame[r->sp].count = t->frame[t->sp].count;
        t->flags |= 4;
    }
}

void fire_breath_smoke_puff_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *s = (RcefObj *)t->frame[t->sp].count;
    float v[8];
    float ang;
    float sc;
    float u;
    float k;
    int ki;

    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    sc = (float)rand() * 4.656612873077393e-10f * 0.15f + 0.15f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(v, s->pos);
    VEC3_COPY(&v[4], s->vel);
    k = 0.06f;
    VEC3_SCALE_L(&v[4], &v[4], k);
    u = (float)rand() * 4.656612873077393e-10f * 0.1f + 0.1f;
    v[5] -= u;
    o->rot[2] = ang;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale_vel[3] = 0;
    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    o->vel[0] = v[4];
    o->vel[1] = v[5];
    o->vel[2] = v[6];
    o->scale_vel[0] = 0.008f;
    o->scale_vel[1] = 0.008f;
    o->scale_vel[2] = 0.008f;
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
    RcefObj *s = (RcefObj *)t->frame[t->sp].count;
    float v[8];
    float ang;
    float sc;
    float k;
    int ki;

    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    sc = (float)rand() * 4.656612873077393e-10f * 0.15f + 0.25f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(v, s->pos);
    VEC3_COPY(&v[4], s->vel);
    k = 0.1f;
    VEC3_SCALE(&v[4], &v[4], k);
    o->rot[2] = ang;
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    o->vel[0] = v[4];
    o->vel[1] = v[5];
    o->vel[2] = v[6];
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[3] = 0;
    o->scale[2] = sc;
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

void fire_breath_target_impact_par_se1(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int tgt;

    rcefPlaySe(1);
    tgt = g_RcefMainCtx.targets[t->frame[t->sp].count];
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
    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_seq_init_wait_cue);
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
