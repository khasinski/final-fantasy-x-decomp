/* Effect 09579 (Aqua Breath): first step of the scene, a chain of steps run by the rcef task system. It measures the
 * distance and angle of all targets, so that the jet from joint 0x48 of the caster covers them all. The jet sweeps
 * once across and then back. During the way back, a target is hit when a sprite of the jet passes within 10 units of
 * it: it takes its damage, a sound and a hit particle. The init is in rcef_callbacks.c. */
#include "group11/09428_chimera_aqua_breath/aqua_breath.h"

void aqua_breath_init_bone48_seq(W3Task *task)
{
    float offset[4];
    float mouth_pos[4];
    float max_ang;
    float base_ang;
    int i;

    rcefSetTargets(0x48, 0, 6, 1);
    max_ang = 0.0f;
    g_target_count = g_RcefMainCtx.target_count;
    g_breath_distance = max_ang;
    base_ang = rcefTargetGetOriginAngle();
    offset[0] = max_ang;
    offset[1] = max_ang;
    offset[2] = max_ang;
    offset[3] = max_ang;
    rcefGetChrElemPos(g_RcefMainCtx.caster, 0x48, offset, mouth_pos);
    for (i = 0; i < g_target_count; i++) {
        float dist;
        dist = rcefTargetGetDist(i) + 20.0f;
        if (g_breath_distance < dist) {
            g_breath_distance = dist;
            g_breath_travel_frames = (int)(dist / 3.0f);
            g_breath_height_delta = rcefTargetGetHeight(i);
        }
        dist = rcAngleDiff(rcefTargetGetAngle(i), base_ang);
        if (max_ang < dist) {
            max_ang = dist;
        }
        rcefGetChrPosOptY0(g_RcefMainCtx.targets[i], 0, g_target_ground_pos[i]);
    }
    if (max_ang < 0.436332315f) {
        max_ang = 0.436332315f;
    }
    g_sweep_angles[0] = base_ang;
    g_sweep_angles[1] = base_ang + max_ang;
    g_sweep_angles[2] = base_ang - max_ang;
    g_breath_alpha = 1.0f;
    g_breath_frame = 0;
    g_cast_done = 0;
    memset(g_target_hit_flags, 0, 0x40);
    rcefTaskSetSeq(task, aqua_breath_ready_seq);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}
