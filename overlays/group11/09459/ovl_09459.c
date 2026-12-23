/* EE Battle-Effect Overlay: group 0x11, file 09459
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B011A8 (26 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

void rcefSetVibrate(int, int);

extern int D_01B00450[];
extern u8 D_01B00458[0x38];
extern int D_01B011B0;
extern u8 D_01B011C0[];

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

#define VEC3_SCALE_L(d, a, ki) \
    OVL_VEC3_SCALE_L(d, a, ki)

float rcVec3fLength(Vec4 *v);
int MsGetBattleScene(void);
void rcefGetChrPosOpt(int chr, int idx, float *out);
void rcefReverseList(void);
void rcefSetChrDirTarget2(int a0, int a1, int a2, int a3);
void rcefSetChrDirTarget(int chr, int a1, int a2);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);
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
    D_01B011B0 = 0;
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
    rcefSetChrDirTarget2(D_00313CB0.caster, D_00313CB0.targets[D_01B011B0], 1, 2);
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

    rcefMainCreateTask(&D_00313CB0, fire_breath_mouth_flare_par_task);
    r = RcefStartTask(&D_00313CB0, fire_breath_stream_par_task);
    r->frame[r->sp].count = D_01B011B0;
    rcefTaskSetSeqCont(t, fire_breath_seq_next_target_spread);
}

void fire_breath_seq_next_target_spread(W3Task *t)
{
    int caster = D_00313CB0.caster;

    D_01B011B0++;
    if (D_01B011B0 < D_00313CB0.target_count) {
        int delay = 40 / (D_00313CB0.target_count - 1);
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

    rcefObjAttachChr(o, D_00313CB0.caster, 0xB);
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
    rcefMainKickPar(&D_00313CB0, o, 0, 0);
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
    tgt = D_00313CB0.targets[cn];
    rcefGetChrPos(D_00313CB0.caster, 0xB, a);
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
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, fire_breath_stream_trail_tick);
}

void fire_breath_stream_trail_tick(W3Task *t)
{
    W3Task *r;

    t->frame[t->sp].arg1--;
    if (t->frame[t->sp].arg1 > 0) {
        r = RcefStartTask(&D_00313CB0, fire_breath_smoke_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&D_00313CB0, fire_breath_ember_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&D_00313CB0, fire_breath_ember_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
    } else {
        r = RcefStartTask(&D_00313CB0, fire_breath_target_impact_par_se1);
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

    ang = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    sc = (float)func_002EFD78() * 4.656612873077393e-10f * 0.15f + 0.15f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(v, s->pos);
    VEC3_COPY(&v[4], s->vel);
    k = 0.06f;
    VEC3_SCALE_L(&v[4], &v[4], k);
    u = (float)func_002EFD78() * 4.656612873077393e-10f * 0.1f + 0.1f;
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
    rcefObjAnimeStart(&D_00313CB0, o, 0);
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

    ang = (float)func_002EFD78() * 4.656612873077393e-10f * 360.0f;
    sc = (float)func_002EFD78() * 4.656612873077393e-10f * 0.15f + 0.25f;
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
    rcefObjAnimeStart(&D_00313CB0, o, 1);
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
    tgt = D_00313CB0.targets[t->frame[t->sp].count];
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
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B011C0, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00450, (struct HeapMgr *)D_01B00458);
    rcefMainCreateTask(&D_00313CB0, fire_breath_seq_init_wait_cue);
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

int func_01B01188(void) { return 0; }
int func_01B01190(void) { return 0; }
int func_01B01198(void) { return 0; }
int func_01B011A0(void) { return 0; }
