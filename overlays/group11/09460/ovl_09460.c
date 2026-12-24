/* EE Battle-Effect Overlay: group 0x11, file 09460
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B014B8 (27 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_emit_frame;
extern int g_cloud_life_frames;
extern int g_cloud_path_frames;
extern int g_cloud_decel_start_frame;
extern float g_cloud_small_wave_frames;
extern float g_cloud_big_wave_start_frame;
extern float g_breath_start_pos[4];
extern float g_breath_end_pos[4];
extern float g_cloud_velocity[4];
extern float g_cloud_brake_accel[4];
extern float g_cloud_side_accel_range;
extern float g_cloud_side_accel_min;
extern float g_caster_mtx[16];
extern float g_caster_mtx_z_axis[4];
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;
extern float eff_sin_t[];

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

float rcVec3fLength(Vec4 *v);
void rcefGetChrPosOpt(int chr, int idx, float *out);
void rcefPlayStream(int id, int cue);
void rcefSetVibrate(int id, int pattern);
void rcefMainKickPar(RcefMainCtx *ctx, RcefObj *o, int table, int index);
void MsEffectEndMotion(int chr, int motion);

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
    g_emit_frame = 0;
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
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_caster_motion_b8_wait);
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
    float offset[4];
    int caster;
    int count;
    int i;
    int pathFrames;
    float distance;
    float waveFrames;

    caster = g_RcefMainCtx.caster;
    rcefGetChrPos(caster, 0xB, g_breath_start_pos);
    rcefGetChrMatrixOpt(caster, 0, g_caster_mtx);
    VEC3_SCALE(offset, g_caster_mtx + 8, -50.0f);
    VEC3_ADD(g_breath_start_pos, g_breath_start_pos, offset);
    g_breath_end_pos[0] = g_breath_end_pos[1] = g_breath_end_pos[2] = g_breath_end_pos[3] = 0;
    count = g_RcefMainCtx.target_count;
    for (i = 0; i < count; i++) {
        rcefGetChrPosOpt(g_RcefMainCtx.targets[i], 0, offset);
        VEC3_ADD(g_breath_end_pos, g_breath_end_pos, offset);
    }
    VEC3_SCALE(g_breath_end_pos, g_breath_end_pos, 1.0f / (float)count);
    VEC3_SCALE(offset, g_caster_mtx_z_axis, -300.0f);
    VEC3_ADD(g_breath_end_pos, g_breath_end_pos, offset);
    VEC3_SUB(offset, g_breath_end_pos, g_breath_start_pos);
    distance = rcVec3fLength((Vec4 *)offset);
    pathFrames = (((int)(distance / 1.6f) + 5) / 6) * 6;
    g_cloud_path_frames = pathFrames;
    g_cloud_decel_start_frame = pathFrames >> 1;
    g_cloud_life_frames = (pathFrames >> 1) * 3;
    waveFrames = (float)pathFrames / 6.0f;
    g_cloud_small_wave_frames = waveFrames;
    if (waveFrames < 1.0f) {
        g_cloud_small_wave_frames = 1.0f;
    }
    g_cloud_big_wave_start_frame = g_cloud_small_wave_frames + g_cloud_small_wave_frames;
    VEC3_SCALE(g_cloud_velocity, offset, 1.0f / (float)pathFrames);
    VEC3_SCALE(g_cloud_brake_accel, g_cloud_velocity, 1.0f / (float)(g_cloud_decel_start_frame - g_cloud_life_frames));
    g_cloud_side_accel_range = 400.0f / (float)((g_cloud_life_frames * g_cloud_life_frames + g_cloud_life_frames) / 2);
    g_cloud_side_accel_min = g_cloud_side_accel_range * -0.5f;
    rcefPlaySeIfCueIdle(2);
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_mouth_par_task);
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
    if (g_emit_frame >= 0x14) {
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_caster_motion_ba_wait);
        rcefTaskSetSeq(t, bad_breath_seq_apply_all_damage_wait);
        rcefTaskWait(t, g_cloud_life_frames - 0x23);
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        g_emit_frame++;
    }
}

void bad_breath_seq_apply_all_damage_wait(W3Task *t)
{
    int i;
    W3Task *r;

    rcefPlaySe(1);
    for (i = 0; i < g_RcefMainCtx.target_count; i++) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
        r = RcefStartTask(&g_RcefMainCtx, bad_breath_target_hit_par_task);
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

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 0xB);
    rcefObjSetMode(o, 0x10);
    o->pos[0] = 0;
    o->pos[1] = 0;
    o->pos[3] = 0;
    o->scale[3] = 0;
    o->pos[2] = -10.0f;
    o->scale[0] = 0.5f;
    o->scale[1] = 0.5f;
    o->scale[2] = 0.5f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

#define SHARED_FN bad_breath_cloud_puff_spawn_task
#define SHARED_S1 g_cloud_life_frames
#define SHARED_S2 g_breath_start_pos
#define SHARED_S3 g_cloud_velocity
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
    float sideAccel[4];
    float x;
    float y;
    float d;
    float value; /* the side acceleration first, the previous wave height at the end */
    int i;
    int n;
    float *po;

    i = t->frame[t->sp].count;
    value = g_cloud_side_accel_min + g_cloud_side_accel_range * (float)t->frame[t->sp].arg1 / 255.0f;
    VEC3_SCALE(sideAccel, g_caster_mtx, value);
    if (i == 0) {
        o->acc[0] = sideAccel[0];
        o->acc[1] = sideAccel[1];
        o->acc[2] = sideAccel[2];
        o->acc[3] = 0;
    }
    if (i == g_cloud_decel_start_frame) {
        o->acc[0] = g_cloud_brake_accel[0] + sideAccel[0];
        o->acc[1] = g_cloud_brake_accel[1] + sideAccel[1];
        o->acc[2] = g_cloud_brake_accel[2] + sideAccel[2];
        o->acc[3] = 0;
    }
    if (i == g_cloud_life_frames - 10) {
        o->rgba_vel[3] = -0.09f;
    }
    if (i < g_cloud_decel_start_frame) {
        x = (float)i;
    } else {
        x = (float)(i - g_cloud_decel_start_frame) * 0.5f + (float)g_cloud_decel_start_frame;
    }
    d = g_cloud_small_wave_frames;
    if (x < d) {
        n = (int)(x * 32768.0f / d);
        y = -eff_sin_t[(n & 0xFFFF) >> 4];
        y = y + y;
    } else if (x < g_cloud_big_wave_start_frame) {
        n = (int)((x - d) * 32768.0f / d);
        y = eff_sin_t[(n & 0xFFFF) >> 4];
        y = y + y;
    } else {
        n = (int)((x - g_cloud_big_wave_start_frame) * 32768.0f / ((float)g_cloud_path_frames - g_cloud_big_wave_start_frame));
        y = -eff_sin_t[(n & 0xFFFF) >> 4] * 10.0f;
    }
    value = *(float *)&t->frame[t->sp].arg2;
    *(float *)&t->frame[t->sp].arg2 = y;
    VEC3_COPY(p, o->pos);
    p[1] += y - value;
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->pos[3] = 0;
    i++;
    if (i >= g_cloud_life_frames) {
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
    rcefMainInit(&g_RcefMainCtx, eff_id, g_effect_oef2_packet, 0x01E80000, 0x00080000, (u8 *)0x01D80000, 1, g_particle_prop_ops_tbl, (struct HeapMgr *)g_particle_heap_mgr);
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_seq_init_stream2_wait_cue);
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
