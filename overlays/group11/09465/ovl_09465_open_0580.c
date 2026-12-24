#include "rcef_overlay.h"

extern float g_sweep_angles[3];
extern float g_breath_distance;
extern float g_breath_height_delta;
extern int g_breath_frame;
extern int g_breath_travel_frames;
extern int g_cast_done;
extern float g_breath_alpha;
extern int g_target_count;
extern float g_target_ground_pos[16][4];
extern int g_target_hit_flags[16];

extern void aqua_breath_ready_seq(W3Task *);

extern float rcAngleDiff(float, float);
extern float rcefTargetGetAngle(int);
extern float rcefTargetGetDist(int);
extern float rcefTargetGetOriginAngle(void);
extern float rcefTargetGetHeight(int);
extern void rcefGetChrElemPos(int, int, float *, float *);
extern void rcefGetChrPosOptY0(int, int, float *);

void aqua_breath_init_bone0b_seq(W3Task *task)
{
    float offset[4];
    float bone_pos[4];
    float max_ang;
    float base_ang;
    int i;

    if (MsGetBattleScene() == 0x02380000) {
        rcefSetTargets(0xB, 0, 0, 1);
    } else {
        rcefSetTargets(0xB, 0, 6, 1);
    }
    max_ang = 0.0f;
    g_target_count = g_RcefMainCtx.target_count;
    g_breath_distance = max_ang;
    base_ang = rcefTargetGetOriginAngle();
    offset[0] = max_ang;
    offset[1] = max_ang;
    offset[2] = max_ang;
    offset[3] = max_ang;
    rcefGetChrElemPos(g_RcefMainCtx.caster, 0xB, offset, bone_pos);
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
    g_sweep_angles[1] = base_ang - max_ang;
    g_sweep_angles[2] = base_ang + max_ang;
    g_breath_alpha = 1.0f;
    g_breath_frame = 0;
    g_cast_done = 0;
    memset(g_target_hit_flags, 0, 0x40);
    rcefTaskSetSeq(task, aqua_breath_ready_seq);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}
