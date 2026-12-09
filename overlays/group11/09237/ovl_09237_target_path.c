#include "rcef_overlay.h"
#include "vu0.h"

extern int D_01B01394, D_01B01398, D_01B0139C;
extern float D_01B013A0, D_01B013A4, D_01B013F0, D_01B013F4;
extern float D_01B013B0[4], D_01B013C0[4], D_01B013D0[4], D_01B013E0[4];
extern float D_01B01400[4], D_01B01420[4];
extern float rcVec3fLength(Vec4 *);
extern void func_001A3000(int, int, float *);
extern void func_01B00B10(W3Task *);
extern void func_01B008E8(W3Task *);

void func_01B005A0(W3Task *t)
{
    int caster = D_00313CB0.caster;
    /* DEBT(REG): retain the EE allocation across resident calls and inline VU operations. */
    /* DEBT(REG): Keep targetCount in $16 for the assignment from D_00313CB0.target_count. */
    register int targetCount __asm__("$16");
    /* DEBT(REG): Keep index in $18 for the test (index = 0; index < targetCount; index++). */
    register int index __asm__("$18");
    /* DEBT(REG): Keep secondStep in $4 for the assignment from D_01B013E0. */
    register float *secondStep __asm__("$4");
    float step;
    float inverseFrames;
    /* DEBT(REG): Keep center in $3 for the assignment from D_01B013C0. */
    register float *center __asm__("$3");
    float distance;
    /* DEBT(REG): Keep frames in $2 for the assignment from (int)(rcVec3fLength((Vec4 *)delta) / 1.8f). */
    register int frames __asm__("$2");
    /* DEBT(REG): Keep firstStep in $5 for the assignment from D_01B013D0. */
    register float *firstStep __asm__("$5");
    /* DEBT(REG): Keep halfFrames in $3 for the assignment from frames >> 1. */
    register int halfFrames __asm__("$3");
    /* DEBT(REG): Keep scaleBits in $4 for the MIPS_MFC1 operands. */
    register int scaleBits __asm__("$4");
    float count;
    /* DEBT(REG): Keep secondScaleBits in $2 for the MIPS_MFC1 operands. */
    register int secondScaleBits __asm__("$2");
    float delta[4];
    float frameCount;
    /* DEBT(REG): Keep direction in $2 for the assignment from D_01B01420. */
    register float *direction __asm__("$2");

    func_001A2F00(caster, 0x119, D_01B013B0);
    func_001A2E80(caster, 0, D_01B01400);
    D_01B013C0[0] = D_01B013C0[1] = D_01B013C0[2] = D_01B013C0[3] = 0.0f;
    targetCount = D_00313CB0.target_count;
    for (index = 0; index < targetCount; index++) {
        func_001A3000(D_00313CB0.targets[index], 0, delta);
        RC_VEC3_ADD(D_01B013C0, D_01B013C0, delta);
    }
    count = (float)targetCount;
    center = D_01B013C0;
    /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for scaleBits, 1.0f / count. */
    MIPS_MFC1(scaleBits, 1.0f / count);
    VEC3_SCALE(center, center, scaleBits);
    distance = -100.0f;
    /* DEBT(ORDER): Require distance at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "f"(distance));
    direction = D_01B01420;
    /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for scaleBits, distance. */
    MIPS_MFC1(scaleBits, distance);
    VEC3_SCALE(delta, direction, scaleBits);
    RC_VEC3_ADD(D_01B013C0, D_01B013C0, delta);
    VEC3_SUB(delta, D_01B013C0, D_01B013B0);
    frames = (int)(rcVec3fLength((Vec4 *)delta) / 1.8f);
    frames = (frames + 5) / 6 * 6;
    halfFrames = frames >> 1;
    D_01B01398 = frames;
    D_01B0139C = halfFrames;
    D_01B01394 = halfFrames * 3;
    frameCount = (float)frames;
    D_01B013A0 = frameCount / 6.0f;
    if (D_01B013A0 < 1.0f) {
        D_01B013A0 = 1.0f;
    }
    inverseFrames = 1.0f / frameCount;
    /* Preserve load and divide scheduling before doubling the clamped step. */
    /* DEBT(ORDER): Keep D_01B013A0 live across this point. */
    __asm__ volatile("" : "+m"(D_01B013A0));
    /* DEBT(ORDER): Keep inverseFrames live across this point. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : "+f"(inverseFrames) : : "memory");
    step = D_01B013A0;
    /* DEBT(ORDER): Keep step live across this point. */
    __asm__("" : "+f"(step));
    step += step;
    D_01B013A4 = step;
    firstStep = D_01B013D0;
    /* DEBT(ORDER): Require frameCount at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "f"(frameCount));
    /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for scaleBits, inverseFrames. */
    MIPS_MFC1(scaleBits, inverseFrames);
    VEC3_SCALE(firstStep, delta, scaleBits);
    secondStep = D_01B013E0;
    /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for secondScaleBits, 1.0f / (float)(D_01B0139C - D_01B01394). */
    MIPS_MFC1(secondScaleBits, 1.0f / (float)(D_01B0139C - D_01B01394));
    VEC3_SCALE(secondStep, firstStep, secondScaleBits);
    D_01B013F0 = 400.0f / (float)((D_01B01394 * D_01B01394 + D_01B01394) / 2);
    D_01B013F4 = D_01B013F0 * -0.5f;
    func_001A4310(2);
    /* DEBT(ORDER): Keep D_01B0139C live across this point. */
    __asm__ volatile("" : "+m"(D_01B0139C));
    func_0019FF90(&D_00313CB0, func_01B00B10);
    func_001A1D08(t, func_01B008E8);
    func_001A1DF0(t, 5);
}
