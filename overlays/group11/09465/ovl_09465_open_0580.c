#include "rcef_overlay.h"
#include "target_spread.h"

extern float D_01B01AD0[3];
extern float D_01B01ADC;
extern float D_01B01AE0;
extern int D_01B01AE4;
extern int D_01B01AE8;
extern int D_01B01AEC;
extern float D_01B01AF0;
extern int D_01B01AF4;
extern float D_01B01B00[16][4];
extern int D_01B01C00[16];

extern void aqua_breath_ready_seq(W3Task *);

extern float rcefTargetGetDist(int);
extern float rcefTargetGetOriginAngle(void);
extern float rcefTargetGetHeight(int);
extern void rcefGetChrElemPos(int, int, float *, float *);
extern void rcefGetChrPosOptY0(int, int, float *);

void aqua_breath_init_bone0b_seq(W3Task *t)
{
    float v0[4];
    float v1[4];
    float max_ang;
    float base_ang;
    int i;

    if (MsGetBattleScene() == 0x02380000) {
        rcefSetTargets(0xB, 0, 0, 1);
    } else {
        rcefSetTargets(0xB, 0, 6, 1);
    }
    max_ang = 0.0f;
    D_01B01AF4 = D_00313CB0.target_count;
    D_01B01ADC = max_ang;
    base_ang = rcefTargetGetOriginAngle();
    v0[0] = max_ang;
    v0[1] = max_ang;
    v0[2] = max_ang;
    v0[3] = max_ang;
    rcefGetChrElemPos(D_00313CB0.caster, 0xB, v0, v1);
    for (i = 0; i < D_01B01AF4; i++) {
        float dist;
        dist = rcefTargetGetDist(i) + 20.0f;
        if (D_01B01ADC < dist) {
            D_01B01ADC = dist;
            D_01B01AE8 = (int)(dist / 3.0f);
            D_01B01AE0 = rcefTargetGetHeight(i);
        }
        max_ang = targetSpread(i, base_ang, max_ang);
        rcefGetChrPosOptY0(D_00313CB0.targets[i], 0, D_01B01B00[i]);
    }
    if (max_ang < 0.436332315f) {
        max_ang = 0.436332315f;
    }
    D_01B01AD0[0] = base_ang;
    D_01B01AD0[1] = base_ang - max_ang;
    D_01B01AD0[2] = base_ang + max_ang;
    D_01B01AF0 = 1.0f;
    D_01B01AE4 = 0;
    D_01B01AEC = 0;
    func_002EF0D0(D_01B01C00, 0, 0x40);
    rcefTaskSetSeq(t, aqua_breath_ready_seq);
    rcefTaskCallSeq(t, rcefTaskWaitCueIdleSeq);
}
