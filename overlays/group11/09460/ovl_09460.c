/* EE Battle-Effect Overlay: group 0x11, file 09460
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B014B8 (27 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B00478[];
extern u8 D_01B00480[0x38];
extern int D_01B014C0;
extern int D_01B014C4;
extern int D_01B014C8;
extern int D_01B014CC;
extern float D_01B014D0;
extern float D_01B014D4;
extern float D_01B014E0[4];
extern float D_01B014F0[4];
extern float D_01B01500[4];
extern float D_01B01510[4];
extern float D_01B01520;
extern float D_01B01524;
extern float D_01B01530[16];
extern float D_01B01550[4];
extern u8 D_01B01570[];
extern s32 g_RcefMainCaster;
extern float eff_sin_t[];

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

float rcVec3fLength(Vec4 *v);
void rcefGetChrPosOpt(int chr, int idx, float *out);
void rcefPlayStream(int a0, int a1);
void rcefSetVibrate(int a0, int a1);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);
void MsEffectEndMotion(int chr, int a1);

void rcef_seq_ready0_wait_motion(W3Task *t);
void bad_breath_seq_start_inhale_delay25(W3Task *t);
void bad_breath_seq_set_exhale_motion(W3Task *t);
void bad_breath_seq_setup_cloud_path(W3Task *t);
void bad_breath_seq_start_breath_se(W3Task *t);
void bad_breath_seq_emit_clouds_loop(W3Task *t);
void bad_breath_seq_apply_all_damage_wait(W3Task *t);
void rcef_seq_reset_caster_wait_sound(W3Task *t);
void rcef_seq_task_finish(W3Task *t);
void bad_breath_mouth_par_task(W3Task *t);
void bad_breath_cloud_puff_spawn_task(W3Task *t);
void bad_breath_cloud_puff_wave_tick(W3Task *t);
void bad_breath_target_hit_par_task(W3Task *t);
void bad_breath_caster_motion_b8_wait(W3Task *t);
void bad_breath_caster_motion_b9_finish(W3Task *t);
void bad_breath_caster_motion_ba_wait(W3Task *t);
void rcef_seq_end_caster_motion0_finish(W3Task *t);

void bad_breath_seq_init_stream2_wait_cue(W3Task *t)
{
    D_01B014C0 = 0;
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(t, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *t)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(t, bad_breath_seq_start_inhale_delay25);
    rcefTaskCallSeq(t, rcefTaskWaitMotionLevelSeq);
}

void bad_breath_seq_start_inhale_delay25(W3Task *t)
{
    rcefMainCreateTask(&D_00313CB0, bad_breath_caster_motion_b8_wait);
    rcefTaskSetSeq(t, bad_breath_seq_setup_cloud_path);
    rcefTaskWait(t, 0x19);
}

void bad_breath_seq_set_exhale_motion(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 0xB9);
    rcefTaskSetSeq(t, bad_breath_seq_setup_cloud_path);
}

void bad_breath_seq_setup_cloud_path(W3Task *t)
{
    float tmp[4];
    int caster;
    int cnt;
    int i;
    int m;
    float len;
    float f;

    caster = D_00313CB0.caster;
    rcefGetChrPos(caster, 0xB, D_01B014E0);
    rcefGetChrMatrixOpt(caster, 0, D_01B01530);
    VEC3_SCALE(tmp, D_01B01530 + 8, -50.0f);
    VEC3_ADD(D_01B014E0, D_01B014E0, tmp);
    D_01B014F0[0] = D_01B014F0[1] = D_01B014F0[2] = D_01B014F0[3] = 0;
    cnt = D_00313CB0.target_count;
    for (i = 0; i < cnt; i++) {
        rcefGetChrPosOpt(D_00313CB0.targets[i], 0, tmp);
        VEC3_ADD(D_01B014F0, D_01B014F0, tmp);
    }
    VEC3_SCALE(D_01B014F0, D_01B014F0, 1.0f / (float)cnt);
    VEC3_SCALE(tmp, D_01B01550, -300.0f);
    VEC3_ADD(D_01B014F0, D_01B014F0, tmp);
    VEC3_SUB(tmp, D_01B014F0, D_01B014E0);
    len = rcVec3fLength((Vec4 *)tmp);
    m = (((int)(len / 1.6f) + 5) / 6) * 6;
    D_01B014C8 = m;
    D_01B014CC = m >> 1;
    D_01B014C4 = (m >> 1) * 3;
    f = (float)m / 6.0f;
    D_01B014D0 = f;
    if (f < 1.0f) {
        D_01B014D0 = 1.0f;
    }
    D_01B014D4 = D_01B014D0 + D_01B014D0;
    VEC3_SCALE(D_01B01500, tmp, 1.0f / (float)m);
    VEC3_SCALE(D_01B01510, D_01B01500, 1.0f / (float)(D_01B014CC - D_01B014C4));
    D_01B01520 = 400.0f / (float)((D_01B014C4 * D_01B014C4 + D_01B014C4) / 2);
    D_01B01524 = D_01B01520 * -0.5f;
    rcefPlaySeIfCueIdle(2);
    rcefMainCreateTask(&D_00313CB0, bad_breath_mouth_par_task);
    rcefTaskSetSeq(t, bad_breath_seq_start_breath_se);
    rcefTaskWait(t, 5);
}

void bad_breath_seq_start_breath_se(W3Task *t)
{
    rcefPlaySe(0);
    rcefSetVibrate(0, 0);
    rcefTaskSetSeqCont(t, bad_breath_seq_emit_clouds_loop);
}

void bad_breath_seq_emit_clouds_loop(W3Task *t)
{
    if (D_01B014C0 >= 0x14) {
        rcefMainCreateTask(&D_00313CB0, bad_breath_caster_motion_ba_wait);
        rcefTaskSetSeq(t, bad_breath_seq_apply_all_damage_wait);
        rcefTaskWait(t, D_01B014C4 - 0x23);
    } else {
        rcefMainCreateTask(&D_00313CB0, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&D_00313CB0, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&D_00313CB0, bad_breath_cloud_puff_spawn_task);
        D_01B014C0++;
    }
}

void bad_breath_seq_apply_all_damage_wait(W3Task *t)
{
    int i;
    W3Task *r;

    rcefPlaySe(1);
    for (i = 0; i < D_00313CB0.target_count; i++) {
        rcefSetDamage(D_00313CB0.targets[i], 0);
        r = RcefStartTask(&D_00313CB0, bad_breath_target_hit_par_task);
        r->frame[r->sp].count = i;
    }
    rcefTaskSetSeq(t, rcef_seq_reset_caster_wait_sound);
    rcefTaskCallSeq(t, rcefTaskWaitOnlyTaskSeq);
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

void bad_breath_mouth_par_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, D_00313CB0.caster, 0xB);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[2] = -10.0f;
    o->scale[0] = 0.5f;
    o->scale[1] = 0.5f;
    o->scale[2] = 0.5f;
    rcefMainKickPar(&D_00313CB0, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define SHARED_FN bad_breath_cloud_puff_spawn_task
#define SHARED_S1 D_01B014C4
#define SHARED_S2 D_01B014E0
#define SHARED_S3 D_01B01500
#define SHARED_S4 bad_breath_cloud_puff_wave_tick
#include "shared/func_01B00BB8_09237.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void bad_breath_cloud_puff_wave_tick(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float tmp[4];
    float x;
    float h;
    float r;
    float y;
    float d;
    float e;
    /* DEBT(REG): Keep k in $f1 to avoid a register copy during setup. */
    register float k __asm__("$f1");
    /* DEBT(REG): Keep g in $f2 to avoid a register copy during setup. */
    register float g __asm__("$f2");
    float dy;
    float old;
    int i;
    int n;
    float *po;

    k = (float)t->frame[t->sp].arg1;
    e = D_01B01520 * k / 255.0f;
    g = D_01B01524;
    i = t->frame[t->sp].count;
    k = g + e;
    VEC3_SCALE(tmp, D_01B01530, k);
    if (i == 0) {
        o->acc[0] = tmp[0];
        o->acc[1] = tmp[1];
        o->acc[2] = tmp[2];
        o->acc[3] = 0;
    }
    if (i == D_01B014CC) {
        o->acc[0] = D_01B01510[0] + tmp[0];
        o->acc[1] = D_01B01510[1] + tmp[1];
        o->acc[2] = D_01B01510[2] + tmp[2];
        o->acc[3] = 0;
    }
    if (i == D_01B014C4 - 10) {
        o->rgba_vel[3] = -0.09f;
    }
    if (i < D_01B014CC) {
        x = (float)i;
    } else {
        x = (float)(i - D_01B014CC) * 0.5f + (float)D_01B014CC;
    }
    d = D_01B014D0;
    if (x < d) {
        n = (int)(x * 32768.0f / d);
        y = -eff_sin_t[(n & 0xFFFF) >> 4];
        y = y + y;
    } else if (x < D_01B014D4) {
        n = (int)((x - d) * 32768.0f / d);
        y = eff_sin_t[(n & 0xFFFF) >> 4];
        y = y + y;
    } else {
        n = (int)((x - D_01B014D4) * 32768.0f / ((float)D_01B014C8 - D_01B014D4));
        y = -eff_sin_t[(n & 0xFFFF) >> 4] * 10.0f;
    }
    old = *(float *)&t->frame[t->sp].arg2;
    *(float *)&t->frame[t->sp].arg2 = y;
    VEC3_COPY(p, o->pos);
    dy = y - old;
    g = p[2];
    /* DEBT(FAKE): scheduler barrier to preserve p[2] load before p[1]/p[0] */
    __asm__("" :  : "f"(old));
    h = p[1];
    r = p[0];
    h = h + dy;
    p[1] = h;
    o->pos[0] = r;
    /* DEBT(FAKE): order o->pos[2] store after o->pos[0] */
    __asm__("" : "+f"(g) : "f"(h));
    o->pos[2] = g;
    o->pos[1] = h;
    o->pos[3] = 0;
    i++;
    if (i >= D_01B014C4) {
        t->flags |= 4;
    } else {
        t->frame[t->sp].count = i;
    }
}

#define SHARED_FN bad_breath_target_hit_par_task
#define SHARED_S1 rcef_seq_task_finish
#include "shared/func_01B010F0_09237.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void bad_breath_caster_motion_b8_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xB8);
    rcefTaskSetSeq(t, bad_breath_caster_motion_b9_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void bad_breath_caster_motion_b9_finish(W3Task *t)
{
    rcefSetMotion(g_RcefMainCaster, 0xB9);
    t->flags |= 4;
}

void bad_breath_caster_motion_ba_wait(W3Task *t)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xBA);
    rcefTaskSetSeq(t, rcef_seq_end_caster_motion0_finish);
    rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
    t->frame[t->sp].count = caster;
}

void rcef_seq_end_caster_motion0_finish(W3Task *t)
{
    MsEffectEndMotion(g_RcefMainCaster, 0);
    t->flags |= 4;
}

int rcef_ovl_init(int eff_id)
{
    rcefMainInit(&D_00313CB0, eff_id, D_01B01570, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, D_01B00478, (struct HeapMgr *)D_01B00480);
    rcefMainCreateTask(&D_00313CB0, bad_breath_seq_init_stream2_wait_cue);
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

int func_01B01498(void) { return 0; }
int func_01B014A0(void) { return 0; }
int func_01B014A8(void) { return 0; }
int func_01B014B0(void) { return 0; }
