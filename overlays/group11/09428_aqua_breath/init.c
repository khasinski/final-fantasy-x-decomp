/* Effect 09428 (Aqua Breath): start of the scene, created as the first task by rcef_ovl_init. It takes the directions
 * of all targets, seen from the caster, and sets the angles between which the spray turns. The later steps play the
 * caster's motions and send the spray three times from side to side; on the last pass every target that it touches
 * gets its damage and a splash. The version of the other Aqua Breath command is 09579. */
#include "shared/aqua_breath.h"

extern int D_01B01B18;

void aqua_breath_init_bone4a_seq(W3Task *task)
{
    float offset[4];
    float mouth_pos[4];
    float max_ang;
    float base_ang;
    int i;

    rcefSetTargets(0x4A, 0, 6, 1);
    max_ang = 0.0f;
    g_target_count = g_RcefMainCtx.target_count;
    g_breath_distance = max_ang;
    base_ang = rcefTargetGetOriginAngle();
    offset[0] = -4.0f;
    offset[1] = max_ang;
    offset[2] = max_ang;
    offset[3] = max_ang;
    rcefGetChrElemPos(g_RcefMainCtx.caster, 0x4A, offset, mouth_pos);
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
    D_01B01B18 = 0;
    g_cast_done = 0;
    memset(g_target_hit_flags, 0, 0x40);
    rcefTaskSetSeq(task, aqua_breath_ready_seq);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}
