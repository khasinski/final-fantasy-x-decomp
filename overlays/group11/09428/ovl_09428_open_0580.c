#include "rcef_overlay.h"

extern float D_01B01B00[3];
extern float D_01B01B0C;
extern float D_01B01B10;
extern int D_01B01B14;
extern int D_01B01B18;
extern int D_01B01B1C;
extern int D_01B01B20;
extern float D_01B01B24;
extern int D_01B01B28;
extern float D_01B01B30[16][4];
extern int D_01B01C30[16];

extern void aqua_breath_ready_seq(W3Task *);

extern float rcefTargetGetDist(int);
extern float rcefTargetGetOriginAngle(void);
extern float rcefTargetGetAngle(int);
extern float rcefTargetGetHeight(int);
extern void rcefGetChrElemPos(int, int, float *, float *);
extern void rcefGetChrPosOptY0(int, int, float *);
extern float rcAngleDiff(float, float);

void aqua_breath_init_bone4a_seq(W3Task *t)
{
    float v0[4];
    float v1[4];
    float max_ang;
    float base_ang;
    int i;

    rcefSetTargets(0x4A, 0, 6, 1);
    max_ang = 0.0f;
    D_01B01B28 = D_00313CB0.target_count;
    D_01B01B0C = max_ang;
    base_ang = rcefTargetGetOriginAngle();
    v0[0] = -4.0f;
    v0[1] = max_ang;
    v0[2] = max_ang;
    v0[3] = max_ang;
    rcefGetChrElemPos(D_00313CB0.caster, 0x4A, v0, v1);
    for (i = 0; i < D_01B01B28; i++) {
        float dist;
        dist = rcefTargetGetDist(i) + 20.0f;
        if (D_01B01B0C < dist) {
            D_01B01B0C = dist;
            D_01B01B1C = (int)(dist / 3.0f);
            D_01B01B10 = rcefTargetGetHeight(i);
        }
        dist = rcAngleDiff(rcefTargetGetAngle(i), base_ang);
        if (max_ang < dist) {
            max_ang = dist;
        }
        rcefGetChrPosOptY0(D_00313CB0.targets[i], 0, D_01B01B30[i]);
    }
    if (max_ang < 0.436332315f) {
        max_ang = 0.436332315f;
    }
    D_01B01B00[0] = base_ang;
    D_01B01B00[1] = base_ang + max_ang;
    D_01B01B00[2] = base_ang - max_ang;
    D_01B01B24 = 1.0f;
    D_01B01B14 = 0;
    D_01B01B18 = 0;
    D_01B01B20 = 0;
    func_002EF0D0(D_01B01C30, 0, 0x40);
    rcefTaskSetSeq(t, aqua_breath_ready_seq);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}
