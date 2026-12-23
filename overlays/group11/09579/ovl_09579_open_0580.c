#include "rcef_overlay.h"
#include "target_spread.h"
#include "externs.h"

extern float D_01B01AAC;
extern float D_01B01AB0;
extern float D_01B01AD0[16][4];
extern int D_01B01BD0[16];

extern void aqua_breath_ready_seq(W3Task *);

extern float rcefTargetGetDist(int);
extern float rcefTargetGetOriginAngle(void);
extern float rcefTargetGetHeight(int);
extern void rcefGetChrElemPos(int, int, float *, float *);
extern void rcefGetChrPosOptY0(int, int, float *);

void aqua_breath_init_bone48_seq(W3Task *t)
{
    float v0[4];
    float v1[4];
    float max_ang;
    float base_ang;
    int i;

    rcefSetTargets(0x48, 0, 6, 1);
    max_ang = 0.0f;
    D_01B01AC4 = D_00313CB0.target_count;
    D_01B01AAC = max_ang;
    base_ang = rcefTargetGetOriginAngle();
    v0[0] = max_ang;
    v0[1] = max_ang;
    v0[2] = max_ang;
    v0[3] = max_ang;
    rcefGetChrElemPos(D_00313CB0.caster, 0x48, v0, v1);
    for (i = 0; i < D_01B01AC4; i++) {
        float dist;
        dist = rcefTargetGetDist(i) + 20.0f;
        if (D_01B01AAC < dist) {
            D_01B01AAC = dist;
            D_01B01AB8 = (int)(dist / 3.0f);
            D_01B01AB0 = rcefTargetGetHeight(i);
        }
        max_ang = targetSpread(i, base_ang, max_ang);
        rcefGetChrPosOptY0(D_00313CB0.targets[i], 0, D_01B01AD0[i]);
    }
    if (max_ang < 0.436332315f) {
        max_ang = 0.436332315f;
    }
    D_01B01AA0[0] = base_ang;
    D_01B01AA0[1] = base_ang + max_ang;
    D_01B01AA0[2] = base_ang - max_ang;
    D_01B01AC0 = 1.0f;
    D_01B01AB4 = 0;
    D_01B01ABC = 0;
    func_002EF0D0(D_01B01BD0, 0, 0x40);
    rcefTaskSetSeq(t, aqua_breath_ready_seq);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}
