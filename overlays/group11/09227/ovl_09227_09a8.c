#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B00630;
extern int D_01B00634;

struct Chr;
extern struct Chr *D_01D01410;
extern s16 D_01D01420;
extern s16 D_01D01422;
extern float D_01D01490[4][4];
extern float D_01D014D0[4][4];

extern void pppGetRotMatrixZ(float (*)[4], int);
extern void swallow_eval_pull_pos(float *, float);
extern void sceVu0InterVector(float *, float *, float *, float);
extern int MsSetChrVisible(int, int);
struct Chr;
extern s8 Ch_SetShadowMode(struct Chr *chr, int v);
extern void Ch_SetOrgMatrix(struct Chr *, float (*)[4]);

int swallow_ready_and_pull_step(void)
{
    float rotMtx[4][4];
    float vec40[4];
    float vec50[4];
    float vec60[4];
    float pad70[16];
    int t;
    float *p0;
    register float *p1 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float *p2;
    float f;

    if (D_01B00630 == 0) {
        if (op_et_cue_busy_check(D_01B012C0) != 0) {
            return 0;
        }
        D_01B00630++;
    }
    if (D_01B00634 == 0) {
        D_01B00634 = 1;
        MsEffectReady(D_01B012C0, 0);
    }
    if (D_01B00638 == 0) {
        if (MsEffectMotionLevel(D_01B012C0) <= 0) {
            goto ret; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        D_01B00638++;
    }

    if (D_01D01400 == 0x83) {
        MsEffectSetMotion(D_01D01404, 0xB2);
    }

    t = D_01D01400 - 0xBF;
    if ((u32)t >= 0x47) {
        return 0;
    }

    if (t == 0) {
        MsEffectSetMotion(D_01D01408, 0x80);
    } else if (t == 0x1E) {
        MsEffectSetMotion(D_01D01408, 0x81);
    }

    pppGetRotMatrixZ(rotMtx, D_01D01420);
    sceVu0MulMatrix(D_01D01490, D_01D014D0, rotMtx);
    vec40[0] = vec40[2] = 0.0f;
    vec40[1] = D_01D01510;
    vec40[3] = 1.0f;
    sceVu0ApplyMatrix(vec40, D_01D01490, vec40);
    vec40[1] -= D_01D01510;
    sceVu0ScaleVector(D_01D01490[0], D_01D01490[0], 0.01f);
    sceVu0ScaleVector(D_01D01490[1], D_01D01490[1], 0.01f);
    sceVu0ScaleVector(D_01D01490[2], D_01D01490[2], 0.01f);

    if (t < 0x1E) {
        f = (float)t;
        f /= 30.0f;
        swallow_eval_pull_pos(vec60, D_01D01514);
        p0 = vec50;
        p1 = vec60;
        p2 = D_01D01440;
        goto do_lerp; /* DEBT(GOTO): preserve ee-gcc CFG */
    } else if (t < 0x32) {
        swallow_eval_pull_pos(vec50, D_01D01514);
    } else if (t >= 0x46) {
        if (t == 0x46) {
            MsSetChrVisible(D_01D01408, 0);
            return 0;
        }
    } else {
        f = (float)(t - 0x32);
        f /= 20.0f;
        swallow_eval_pull_pos(vec60, D_01D01514);
        f *= f;
        p1 = D_01D01530;
        p2 = vec60;
        p0 = vec50;
    do_lerp:
        sceVu0InterVector(p0, p1, p2, f);
    }

    if (vec50[1] > D_01D01440[1]) {
        vec50[1] = D_01D01440[1];
    } else if (D_01D0141C == -1) {
        D_01D0141C = Ch_SetShadowMode(D_01D01410, 0);
    }

    D_01D01490[3][0] = vec50[0] + vec40[0];
    D_01D01490[3][1] = vec50[1] + vec40[1];
    D_01D01490[3][2] = vec50[2] + vec40[2];
    Ch_SetOrgMatrix(D_01D01410, D_01D01490);
    D_01D01422 += 0x80;
    D_01D01420 += D_01D01422;
ret:
    return 0;
}
