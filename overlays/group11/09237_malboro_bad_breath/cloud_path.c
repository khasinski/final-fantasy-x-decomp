#include "shared/script/rcef/rcef_overlay.h"
#include "vu0.h"
#include "mouth_particle.h"

extern int g_cloud_life_frames, g_cloud_path_frames, g_cloud_decel_start_frame;
extern float g_cloud_small_half_wave_frames __asm__("D_01B013A0"); /* the compiler hashes the name: with another one it assigns other registers */
extern float g_cloud_big_wave_start_frame, g_cloud_side_accel_range, g_cloud_side_accel_min;
extern float g_breath_start_pos[4], g_breath_end_pos[4], g_cloud_velocity[4], g_cloud_brake_accel[4];
extern float g_caster_mtx[4], g_caster_mtx_z_axis[4];
extern void rcefGetChrPosOpt(int, int, float *);
extern void bad_breath_seq_play_se0_emit(W3Task *);

void bad_breath_seq_setup_cloud_path_bone119(W3Task *t)
{
    int caster = g_RcefMainCtx.caster;
    int targetCount;
    int index;
    float *secondStep;
    float *center;
    int frames;
    float *firstStep;
    int halfFrames;
    float count;
    float delta[4];
    float frameCount;

    rcefGetChrPos(caster, 0x119, g_breath_start_pos);
    rcefGetChrMatrixOpt(caster, 0, g_caster_mtx);
    g_breath_end_pos[0] = g_breath_end_pos[1] = g_breath_end_pos[2] = g_breath_end_pos[3] = 0.0f;
    targetCount = g_RcefMainCtx.target_count;
    for (index = 0; index < targetCount; index++) {
        rcefGetChrPosOpt(g_RcefMainCtx.targets[index], 0, delta);
        RC_VEC3_ADD(g_breath_end_pos, g_breath_end_pos, delta);
    }
    count = (float)targetCount;
    center = g_breath_end_pos;
    VEC3_SCALE(center, center, 1.0f / count);
    VEC3_SCALE(delta, g_caster_mtx_z_axis, -100.0f);
    RC_VEC3_ADD(g_breath_end_pos, g_breath_end_pos, delta);
    VEC3_SUB(delta, g_breath_end_pos, g_breath_start_pos);
    frames = ((int)(rcVec3fLength((Vec4 *)delta) / 1.8f) + 5) / 6 * 6;
    halfFrames = frames >> 1;
    g_cloud_path_frames = frames;
    g_cloud_decel_start_frame = halfFrames;
    g_cloud_life_frames = halfFrames * 3;
    frameCount = (float)frames;
    g_cloud_small_half_wave_frames = frameCount / 6.0f;
    if (g_cloud_small_half_wave_frames < 1.0f) {
        g_cloud_small_half_wave_frames = 1.0f;
    }
    g_cloud_big_wave_start_frame = g_cloud_small_half_wave_frames + g_cloud_small_half_wave_frames;
    firstStep = g_cloud_velocity;
    VEC3_SCALE(firstStep, delta, 1.0f / frameCount);
    secondStep = g_cloud_brake_accel;
    VEC3_SCALE(secondStep, firstStep, 1.0f / (float)(g_cloud_decel_start_frame - g_cloud_life_frames));
    g_cloud_side_accel_range = 400.0f / (float)((g_cloud_life_frames * g_cloud_life_frames + g_cloud_life_frames) / 2);
    g_cloud_side_accel_min = g_cloud_side_accel_range * -0.5f;
    rcefPlaySeIfCueIdle(2);
    rcefMainCreateTask(&g_RcefMainCtx, bad_breath_bone119_mouth_par_task);
    rcefTaskSetSeq(t, bad_breath_seq_play_se0_emit);
    rcefTaskWait(t, 5);
}
