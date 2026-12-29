/* Effect 09460 (Bad Breath): the whole scene, a chain of tasks on the rcef system of the main program. The caster
 * blows 60 cloud puffs in 20 frames from bone 11 towards the middle of all targets; the puffs move up and down in
 * waves, grow and fade. After the breath all targets get their damage at once, each with a hit particle. The tasks
 * that start a puff and a hit particle are shared with 09237 (Bad Breath, Putrid Breath). */
/* EE Battle-Effect Overlay: group 0x11, file 09460
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B014B8 (27 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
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
extern float g_caster_mtx[4][4];
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;
extern float eff_sin_t[];

/* Motions of the caster (names by role) */
enum { MOTION_INHALE = 184, MOTION_EXHALE = 185, MOTION_RECOVER = 186 };

/* The mouth of the caster */
#define MOUTH_ELEMENT 11

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

float rcVec3fLength(Vec4 *v);
void rcefGetChrPosOpt(int chr, int idx, float *out);
void rcefPlayStream(int id, int cue);
void rcefSetVibrate(int id, int pattern);
void MsEffectEndMotion(int chr, int motion);

void rcef_seq_ready0_wait_motion(W3Task *task);
void bad_breath_seq_start_inhale_delay25(W3Task *task);
void bad_breath_seq_set_exhale_motion(W3Task *task);
void bad_breath_seq_setup_cloud_path(W3Task *task);
void bad_breath_seq_start_breath_se(W3Task *task);
void bad_breath_seq_emit_clouds_loop(W3Task *task);
void bad_breath_seq_apply_all_damage_wait(W3Task *task);
void rcef_seq_reset_caster_wait_sound(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void bad_breath_mouth_par_task(W3Task *task);
void bad_breath_cloud_puff_spawn_task(W3Task *task);
void bad_breath_cloud_puff_wave_tick(W3Task *task);
void bad_breath_target_hit_par_task(W3Task *task);
void bad_breath_caster_motion_b8_wait(W3Task *task);
void bad_breath_caster_motion_b9_finish(W3Task *task);
void bad_breath_caster_motion_ba_wait(W3Task *task);
void rcef_seq_end_caster_motion0_finish(W3Task *task);

void bad_breath_seq_init_stream2_wait_cue(W3Task *task)
{
    g_emit_frame = 0;
    rcefPlayStream(2, 0);
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, bad_breath_seq_start_inhale_delay25);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void bad_breath_seq_start_inhale_delay25(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_caster_motion_b8_wait);
    rcefTaskSetSeq(task, bad_breath_seq_setup_cloud_path);
    rcefTaskWait(task, 25);
}

void bad_breath_seq_set_exhale_motion(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, MOTION_EXHALE);
    rcefTaskSetSeq(task, bad_breath_seq_setup_cloud_path);
}

void bad_breath_seq_setup_cloud_path(W3Task *task)
{
    float offset[4];
    int caster;
    int count;
    int i;
    int pathFrames;
    float distance;
    float waveFrames;

    caster = g_RcefMainCtx.caster;
    rcefGetChrPos(caster, MOUTH_ELEMENT, g_breath_start_pos);
    rcefGetChrMatrixOpt(caster, 0, g_caster_mtx[0]);
    VEC3_SCALE(offset, g_caster_mtx[2], -50.0f);
    VEC3_ADD(g_breath_start_pos, g_breath_start_pos, offset);
    g_breath_end_pos[0] = g_breath_end_pos[1] = g_breath_end_pos[2] = g_breath_end_pos[3] = 0;
    count = g_RcefMainCtx.target_count;
    for (i = 0; i < count; i++) {
        rcefGetChrPosOpt(g_RcefMainCtx.targets[i], 0, offset);
        VEC3_ADD(g_breath_end_pos, g_breath_end_pos, offset);
    }
    VEC3_SCALE(g_breath_end_pos, g_breath_end_pos, 1.0f / (float)count);
    VEC3_SCALE(offset, g_caster_mtx[2], -300.0f);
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
    rcefTaskSetSeq(task, bad_breath_seq_start_breath_se);
    rcefTaskWait(task, 5);
}

void bad_breath_seq_start_breath_se(W3Task *task)
{
    rcefPlaySe(0);
    rcefSetVibrate(0, 0);
    rcefTaskSetSeqCont(task, bad_breath_seq_emit_clouds_loop);
}

void bad_breath_seq_emit_clouds_loop(W3Task *task)
{
    if (g_emit_frame >= 20) {
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_caster_motion_ba_wait);
        rcefTaskSetSeq(task, bad_breath_seq_apply_all_damage_wait);
        rcefTaskWait(task, g_cloud_life_frames - 35);
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        rcefMainCreateTask(&g_RcefMainCtx, bad_breath_cloud_puff_spawn_task);
        g_emit_frame++;
    }
}

void bad_breath_seq_apply_all_damage_wait(W3Task *task)
{
    int i;
    W3Task *hit;

    rcefPlaySe(1);
    for (i = 0; i < g_RcefMainCtx.target_count; i++) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
        hit = RcefStartTask(&g_RcefMainCtx, bad_breath_target_hit_par_task);
        hit->frame[hit->sp].count = i;
    }
    rcefTaskSetSeq(task, rcef_seq_reset_caster_wait_sound);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void rcef_seq_reset_caster_wait_sound(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitSoundCueSeq);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void bad_breath_mouth_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0, 0, -10.0f);
    rcef_obj_set_scale(obj, 0.5f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define SHARED_FN bad_breath_cloud_puff_spawn_task
#define SHARED_S1 g_cloud_life_frames
#define SHARED_S2 g_breath_start_pos
#define SHARED_S3 g_cloud_velocity
#define SHARED_S4 bad_breath_cloud_puff_wave_tick
#include "group11/09237_malboro_bad_breath/bad_breath_spawn_cloud_puff.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void bad_breath_cloud_puff_wave_tick(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float pos[4];
    float sideAccel[4];
    float waveFrame;
    float waveHeight;
    float smallWaveFrames;
    float value; /* the side acceleration first, the previous wave height at the end */
    int frame;
    int angle;

    frame = task->frame[task->sp].count;
    value = g_cloud_side_accel_min + g_cloud_side_accel_range * (float)task->frame[task->sp].arg1 / 255.0f;
    VEC3_SCALE(sideAccel, g_caster_mtx[0], value);
    if (frame == 0) {
        obj->acc[0] = sideAccel[0];
        obj->acc[1] = sideAccel[1];
        obj->acc[2] = sideAccel[2];
        obj->acc[3] = 0;
    }
    if (frame == g_cloud_decel_start_frame) {
        obj->acc[0] = g_cloud_brake_accel[0] + sideAccel[0];
        obj->acc[1] = g_cloud_brake_accel[1] + sideAccel[1];
        obj->acc[2] = g_cloud_brake_accel[2] + sideAccel[2];
        obj->acc[3] = 0;
    }
    if (frame == g_cloud_life_frames - 10) {
        obj->rgba_vel[3] = -0.09f;
    }
    if (frame < g_cloud_decel_start_frame) {
        waveFrame = (float)frame;
    } else {
        waveFrame = (float)(frame - g_cloud_decel_start_frame) * 0.5f + (float)g_cloud_decel_start_frame;
    }
    smallWaveFrames = g_cloud_small_wave_frames;
    if (waveFrame < smallWaveFrames) {
        angle = (int)(waveFrame * 32768.0f / smallWaveFrames);
        waveHeight = -eff_sin_t[(angle & 0xFFFF) >> 4];
        waveHeight = waveHeight + waveHeight;
    } else if (waveFrame < g_cloud_big_wave_start_frame) {
        angle = (int)((waveFrame - smallWaveFrames) * 32768.0f / smallWaveFrames);
        waveHeight = eff_sin_t[(angle & 0xFFFF) >> 4];
        waveHeight = waveHeight + waveHeight;
    } else {
        angle = (int)((waveFrame - g_cloud_big_wave_start_frame) * 32768.0f / ((float)g_cloud_path_frames - g_cloud_big_wave_start_frame));
        waveHeight = -eff_sin_t[(angle & 0xFFFF) >> 4] * 10.0f;
    }
    value = *(float *)&task->frame[task->sp].arg2;
    *(float *)&task->frame[task->sp].arg2 = waveHeight;
    VEC3_COPY(pos, obj->pos);
    pos[1] += waveHeight - value;
    rcef_obj_set_pos(obj, pos[0], pos[1], pos[2]);
    frame++;
    if (frame >= g_cloud_life_frames) {
        task->flags |= RCEF_TASK_END;
    } else {
        task->frame[task->sp].count = frame;
    }
}

#define SHARED_FN bad_breath_target_hit_par_task
#define SHARED_S1 rcef_seq_task_finish
#include "group11/09237_malboro_bad_breath/bad_breath_target_hit.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void bad_breath_caster_motion_b8_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, MOTION_INHALE);
    rcefTaskSetSeq(task, bad_breath_caster_motion_b9_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void bad_breath_caster_motion_b9_finish(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, MOTION_EXHALE);
    task->flags |= RCEF_TASK_END;
}

void bad_breath_caster_motion_ba_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, MOTION_RECOVER);
    rcefTaskSetSeq(task, rcef_seq_end_caster_motion0_finish);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_end_caster_motion0_finish(W3Task *task)
{
    MsEffectEndMotion(g_RcefMainCaster, 0);
    task->flags |= RCEF_TASK_END;
}

#define RCEF_FIRST_SEQ bad_breath_seq_init_stream2_wait_cue
#include "shared/script/rcef/rcef_callbacks.inc.c"
