#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B01394, D_01B01398, D_01B0139C;
extern float D_01B013A0, D_01B013A4, D_01B013F0, D_01B013F4;
extern float D_01B013B0[4], D_01B013C0[4], D_01B013D0[4], D_01B013E0[4];
extern float D_01B01400[4], D_01B01420[4];
extern void rcefGetChrPosOpt(int, int, float *);
extern void bad_breath_bone119_mouth_par_task(W3Task *);
extern void bad_breath_seq_play_se0_emit(W3Task *);

void bad_breath_seq_setup_cloud_path_bone119(W3Task *t)
{
    int caster = D_00313CB0.caster;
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

    rcefGetChrPos(caster, 0x119, D_01B013B0);
    rcefGetChrMatrixOpt(caster, 0, D_01B01400);
    D_01B013C0[0] = D_01B013C0[1] = D_01B013C0[2] = D_01B013C0[3] = 0.0f;
    targetCount = D_00313CB0.target_count;
    for (index = 0; index < targetCount; index++) {
        rcefGetChrPosOpt(D_00313CB0.targets[index], 0, delta);
        RC_VEC3_ADD(D_01B013C0, D_01B013C0, delta);
    }
    count = (float)targetCount;
    center = D_01B013C0;
    VEC3_SCALE(center, center, 1.0f / count);
    VEC3_SCALE(delta, D_01B01420, -100.0f);
    RC_VEC3_ADD(D_01B013C0, D_01B013C0, delta);
    VEC3_SUB(delta, D_01B013C0, D_01B013B0);
    frames = ((int)(rcVec3fLength((Vec4 *)delta) / 1.8f) + 5) / 6 * 6;
    halfFrames = frames >> 1;
    D_01B01398 = frames;
    D_01B0139C = halfFrames;
    D_01B01394 = halfFrames * 3;
    frameCount = (float)frames;
    D_01B013A0 = frameCount / 6.0f;
    if (D_01B013A0 < 1.0f) {
        D_01B013A0 = 1.0f;
    }
    D_01B013A4 = D_01B013A0 + D_01B013A0;
    firstStep = D_01B013D0;
    VEC3_SCALE(firstStep, delta, 1.0f / frameCount);
    secondStep = D_01B013E0;
    VEC3_SCALE(secondStep, firstStep, 1.0f / (float)(D_01B0139C - D_01B01394));
    D_01B013F0 = 400.0f / (float)((D_01B01394 * D_01B01394 + D_01B01394) / 2);
    D_01B013F4 = D_01B013F0 * -0.5f;
    rcefPlaySeIfCueIdle(2);
    rcefMainCreateTask(&D_00313CB0, bad_breath_bone119_mouth_par_task);
    rcefTaskSetSeq(t, bad_breath_seq_play_se0_emit);
    rcefTaskWait(t, 5);
}
